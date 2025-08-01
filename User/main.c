#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "Key.h"
#include "Serial.h"
uint8_t RxData;

int main(void)
{
    /*模块初始化*/
    Serial_Init();
    
    DMA_Configuration();
    DMA_StartReceive();
	printf("init sucess\n");
    while (1) {
Delay_ms(1);
		}
}
