extern "C" void SystemInit() {}
extern "C" void _init(void) {}
#define STM32F103xx
#include "stm32f1xx.h"


volatile uint32_t* GPIO_B = (volatile uint32_t*) (0x40010C00 + 0x0C); 
volatile uint32_t* RCC_APB2ENR = (volatile uint32_t*) (0x40021000 + 0x18);
volatile uint32_t* GPIOB_CRH  = (volatile uint32_t*) (0x40010C00 + 0x04);
//TODO:

//1. Hardware PWM output

//2. Non-blocking debouncing

//3. Hardware-Interrupt Event Timestamping



int main(){
    int x = 0;

    //we want pin B13, and to toggle it

    //this means that we first need to enable the APB2 Bus with the RCC, and enabling the GPIO correlating to GPIO B13


    //to specifically enable IO Port B, we need to operate on bit 3
    *RCC_APB2ENR |= (1 << 3); // set bit 3 to be 1

    //now we need to set the mode and CRH pins of PB13 to be set to output mode w/max speed 2 MHz, and then general purpose push-pull

    //clear the pin initially
    *GPIOB_CRH &= ~(*GPIOB_CRH);


    //set mode and cnf pins properly
    *GPIOB_CRH |= ((0b0010) << 20);
    
    //now we can turn on the led 

    

    while(1){
        x++;

        //turn on led


        if(x > 100000){
            *GPIO_B ^= (1 << 13);
            x = 0;
        }
    }
}