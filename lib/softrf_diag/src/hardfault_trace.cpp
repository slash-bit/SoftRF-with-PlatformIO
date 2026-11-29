/*
 * Hard fault trace for nRF52 diagnostic builds (envs nrf52-s140v[67]-diag).
 *
 * The core's HardFault_Handler resets without a trace, which shows up as
 * "Reset reason: SOFT_RESTART" in a reboot loop. This handler replaces it
 * (link flag --allow-multiple-definition, this object comes first), saves
 * the faulting PC/LR, fault status registers and the running task's name
 * in RAM that survives a soft reset, then resets. On the next boot the
 * record is printed on USB serial several times.
 *
 * Resolve the addresses with:
 *   arm-none-eabi-addr2line -f -C -e .pio/build/<env>/firmware.elf <PC> <LR>
 */

#include <Arduino.h>

/* Upper heap: not cleared at startup, away from the stack at the top of
 * RAM and from the bootloader's data at the bottom. */
#define TRACE_ADDR   0x20030000UL
#define TRACE_MAGIC  0xFA17DEADUL

struct fault_trace_t {
  uint32_t magic;
  uint32_t pc, lr, psr, sp;
  uint32_t cfsr, hfsr, mmfar, bfar;
  char     task[16];
};

static fault_trace_t * const trace = (fault_trace_t *) TRACE_ADDR;
static fault_trace_t last;
static bool          have_last = false;

extern "C" void softrf_hardfault_capture(uint32_t *frame, uint32_t exc_lr)
{
  trace->pc    = frame[6];
  trace->lr    = frame[5];
  trace->psr   = frame[7];
  trace->sp    = (uint32_t) frame;
  trace->cfsr  = SCB->CFSR;
  trace->hfsr  = SCB->HFSR;
  trace->mmfar = SCB->MMFAR;
  trace->bfar  = SCB->BFAR;

  const char *name = (exc_lr & 4) && xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED
                     ? pcTaskGetName(NULL) : "(msp)";
  size_t i = 0;
  for (; name && name[i] && i < sizeof(trace->task) - 1; i++) trace->task[i] = name[i];
  trace->task[i] = 0;

  trace->magic = TRACE_MAGIC;
  NVIC_SystemReset();
}

extern "C" __attribute__((naked)) void HardFault_Handler(void)
{
  __asm volatile(
    "tst   lr, #4                       \n"
    "ite   eq                           \n"
    "mrseq r0, msp                      \n"
    "mrsne r0, psp                      \n"
    "mov   r1, lr                       \n"
    "b     softrf_hardfault_capture     \n");
}

static void report_task(void *)
{
  /* Print as soon as the host opens the port: a board that faults again
   * within a fraction of a second never gets to a fixed delay. */
  for (int t = 0; !Serial && t < 600; t++) vTaskDelay(pdMS_TO_TICKS(10));
  for (int n = 0; n < 10; n++) {
    if (have_last) {
      Serial.printf("\r\n[DIAG] last HARD FAULT: PC=0x%08lX LR=0x%08lX PSR=0x%08lX SP=0x%08lX task=%s\r\n",
                    last.pc, last.lr, last.psr, last.sp, last.task);
      Serial.printf("[DIAG] CFSR=0x%08lX HFSR=0x%08lX MMFAR=0x%08lX BFAR=0x%08lX\r\n",
                    last.cfsr, last.hfsr, last.mmfar, last.bfar);
    } else if (n == 0) {
      Serial.println("\r\n[DIAG] no hard fault recorded before this boot");
    }
    vTaskDelay(pdMS_TO_TICKS(3000));
  }
  vTaskDelete(NULL);
}

/* Runs before main(): copy and clear the record before anything else
 * can reuse that RAM. */
__attribute__((constructor)) static void hardfault_trace_init(void)
{
  if (trace->magic == TRACE_MAGIC) {
    last = *trace;
    last.task[sizeof(last.task) - 1] = 0;
    have_last = true;
  }
  trace->magic = 0;
  xTaskCreate(report_task, "diag", 512, NULL, TASK_PRIO_HIGH, NULL);
}
