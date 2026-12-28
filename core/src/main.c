extern "C" void SystemInit() {}
extern "C" void _init(void) {}
#define STM32F103xx
#include "stm32f1xx.h"


typedef struct {
    volatile uint32_t CRL; //0x00
    volatile uint32_t CRH; //0x04
    volatile uint32_t IDR; //0x08
    volatile uint32_t ODR; //0x0C
    volatile uint32_t BSRR;//0x10
    volatile uint32_t BRR; //0x14
    volatile uint32_t LCKR;//0x18    
} GPIO_Type;


//TODO:

//1. Hardware PWM output

//2. Non-blocking debouncing

//3. Hardware-Interrupt Event Timestamping

//Final Game: Whoever hits the most button presses within a time interval wins.



//using PIN PA0 for PWM output

#define GPIO_A ((GPIO_Type *) 0x40010800)


volatile uint32_t* RCC_APB2ENR = (volatile uint32_t*) (0x40021000 + 0x18); //GPIO port A
volatile uint32_t* RCC_APB1ENR = (volatile uint32_t*) (0x40021000 + 0x1C); //GPIO TIM2
volatile uint32_t* TIM2_PSC = (volatile uint32_t*) (0x40000000 + 0x28);
volatile uint32_t* TIM2_ARR = (volatile uint32_t*) (0x40000000 + 0x2C);
volatile uint32_t* TIM2_CCR1 = (volatile uint32_t*) (0x40000000 + 0x34);
volatile uint32_t* TIM2_CR1 = (volatile uint32_t*) (0x40000000 + 0x00);
volatile uint32_t* TIM2_EGR = (volatile uint32_t*) (0x40000000 + 0x14);
volatile uint32_t* TIM2_CCMR = (volatile uint32_t*) (0x40000000 + 0x18);
volatile uint32_t* TIM2_CCER = (volatile uint32_t*) (0x40000000 + 0x20);


int main(){
    int x = 0;


    //enable gpio, afio rcc, and tim
    *RCC_APB2ENR |= (1 << 2);
    *RCC_APB1ENR |= (1 << 0);

    //clear and set gpio modes to alternate push pull w/ 10 Mhz
    GPIO_A->CRL &= ~(GPIO_A->CRL);
    GPIO_A->CRL |= ((0b1001) << 0);
    
    //arpe, prescaler, and auto-reload reg
    *TIM2_CR1 |= (1 << 7);
    *TIM2_PSC = 7;
    *TIM2_ARR = 999;
    
    //set threshold as 50 (5    % PWM freq )
    *TIM2_CCR1 = 50;

    //set pwm output
    *TIM2_CCMR |= (0b110 << 4); // bits [6:4]
    *TIM2_CCMR |= (1 << 3); 
    *TIM2_CCER |= (1 << 0);
    
    //event gen for instant arpe
    *TIM2_EGR |= (1 << 0);

    //enable pwm
    *TIM2_CR1 |= (1 << 0);



    while(1){
        x++;

        if(x > 100000){
            x = 0;
        }
    }
}