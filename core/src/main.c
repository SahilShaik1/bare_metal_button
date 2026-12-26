extern "C" void SystemInit() {}
extern "C" void _init(void) {}
#define STM32F103xx
#include "stm32f1xx.h"

int main(){
    int x = 0;
    while(1){
        x++;
        if(x > 100000){
            x = 0;
        }
    }
}