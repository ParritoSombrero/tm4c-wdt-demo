#include "pwm.h"
#include <stdint.h>
#include "tm4c123gh6pm.h"

void PWM_Init(void) {
    SYSCTL_RCGCGPIO_R |= (1 << 5);

    volatile int delay;
    for (delay = 0; delay < 1000; delay++) {}

    GPIO_PORTF_DEN_R |= (1 << 2);

    SYSCTL_RCGCPWM_R |= (1U << 1);
    while ((SYSCTL_PRPWM_R & (1U << 1)) == 0U) {}
    SYSCTL_RCGC2_R |= (1U << 5);
    GPIO_PORTF_AFSEL_R |= (1U << 2);
    GPIO_PORTF_PCTL_R |= (5U << 8);

    PWM1_3_CTL_R = 0x00000000;
    PWM1_3_GENA_R = 0x0000008C;
    PWM1_3_LOAD_R = 400U - 1U;
    PWM1_3_CMPA_R = 1U - 1U;
    PWM1_3_CTL_R = 0x00000001;
    PWM1_ENABLE_R |= (1U << 6);
}
