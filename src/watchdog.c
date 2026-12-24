#include "watchdog.h"
#include "tm4c123gh6pm.h"
#include <stdint.h>

void Watchdog_Init(void) {
    SYSCTL_RCGCWD_R |= (1 << 0);
    while((SYSCTL_PRWD_R & (1U << 0)) == 0U) { }
    WATCHDOG0_LOAD_R = 16000000U;
    WATCHDOG0_CTL_R |= (1 << 1) | (1 << 0);
}

void Watchdog_Feed(void) {
    WATCHDOG0_LOAD_R = 16000000U;
}

