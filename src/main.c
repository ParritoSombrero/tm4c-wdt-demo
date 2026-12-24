#include "pwm.h"
#include "tm4c123gh6pm.h"
#include <stdint.h>
#include "watchdog.h"

int main(void) {
    PWM_Init();
    Watchdog_Init();
    
    static uint8_t duty = 100;
    static int8_t direction = -1;
    static uint32_t countythingy = 0;

    while(1) {
        Watchdog_Feed();
        
        duty += direction;
        if (duty >= 100) {
            direction = -1;
        }
        if (duty <= 1) {
            direction = 1;
        }
    
        PWM1_3_CMPA_R = 400U - (duty*4U);

        if (++countythingy >= 300) {
            while(1) { }
        }
        for (volatile uint32_t i = 0; i < 40000; i++) { }
    }
}
