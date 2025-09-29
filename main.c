#include <stdint.h>
#include "tm4c123gh6pm.h"

#define RED_LED   (1U << 1)   // PF1
#define BLUE_LED  (1U << 2)   // PF2
#define SW2       (1U << 0)   // PF0 (active-low)


static void PortF_Init(void);
static void Interrupts_Init(void);
static void SysTick_Init(void);


void SysTick_Handler(void) {
    GPIO_PORTF_DATA_R ^= RED_LED;
}

void GPIOF_Handler(void) {
    uint32_t mis = GPIO_PORTF_MIS_R;

    if (mis & SW2) {

        GPIO_PORTF_ICR_R = SW2;
        volatile int i = 0;

        for (i = 0; i < 3000; ++i)


        if ((GPIO_PORTF_DATA_R & SW2) == 0) {
            GPIO_PORTF_DATA_R ^= BLUE_LED;
        }
    }
}
static void PortF_Init(void) {

    SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R5;
    while ((SYSCTL_PRGPIO_R & SYSCTL_PRGPIO_R5) == 0) { /* wait */ }

    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R  |= (RED_LED | BLUE_LED | SW2);

    // Digital GPIO, no alt functions
    GPIO_PORTF_AMSEL_R &= ~(RED_LED | BLUE_LED | SW2);
    GPIO_PORTF_AFSEL_R &= ~(RED_LED | BLUE_LED | SW2);
    GPIO_PORTF_PCTL_R  &= ~0x00000FFF; // clear PCTL for PF0..PF2

    // Directions
    GPIO_PORTF_DIR_R  |= (RED_LED | BLUE_LED); // outputs
    GPIO_PORTF_DIR_R  &= ~SW2;                 // input


    GPIO_PORTF_DEN_R  |= (RED_LED | BLUE_LED | SW2);
    GPIO_PORTF_PUR_R  |= SW2;                  // active-low switch

    // Start with LEDs off
    GPIO_PORTF_DATA_R &= ~(RED_LED | BLUE_LED);
}

static void Interrupts_Init(void) {

    GPIO_PORTF_IM_R  &= ~SW2;
    GPIO_PORTF_IS_R  &= ~SW2;
    GPIO_PORTF_IBE_R &= ~SW2;   // single-edge
    GPIO_PORTF_IEV_R &= ~SW2;   // falling-edge
    GPIO_PORTF_ICR_R  =  SW2;
    GPIO_PORTF_IM_R  |=  SW2;

    NVIC_PRI7_R = (NVIC_PRI7_R & 0xFF00FFFF) | (3 << 21);
    NVIC_EN0_R |= (1U << 30);
}

static void SysTick_Init(void) {

    NVIC_ST_CTRL_R   = 0;
    NVIC_ST_RELOAD_R = 1600000 - 1;
    NVIC_ST_CURRENT_R = 0;
    NVIC_ST_CTRL_R   = (NVIC_ST_CTRL_CLK_SRC | NVIC_ST_CTRL_INTEN | NVIC_ST_CTRL_ENABLE);
}


int main(void) {
    PortF_Init();
    Interrupts_Init();
    SysTick_Init();

    while (1) {
        __asm__("wfi"); // sleep until next interrupt
    }
}



