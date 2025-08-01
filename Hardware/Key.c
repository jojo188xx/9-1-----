#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "Key.h"
#include "serial.h"
uint8_t rx_buffer[RX_BUFFER_SIZE];
uint8_t rx_index = 0;

/**
  * @brief  DMA 初始化配置（USART1 接收模式）
  * @param  无
  * @retval 无
  */
void DMA_Configuration(void) {
	 RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
    
    DMA_InitTypeDef DMA_InitStructure;

    // 复位 DMA1 Channel 5 (USART1_RX)
    DMA_DeInit(DMA1_Channel5);

    // 配置 DMA 参数
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&USART1->DR;  // 外设地址: USART1 数据寄存器
    DMA_InitStructure.DMA_MemoryBaseAddr = (uint32_t)rx_buffer;        // 内存地址: 接收缓冲区
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;                 // 数据方向: 外设 -> 内存
    DMA_InitStructure.DMA_BufferSize = RX_BUFFER_SIZE;                 // 传输数据量: 缓冲区大小
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;   // 外设地址不递增
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;            // 内存地址递增
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte; // 外设数据宽度: 8-bit
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;     // 内存数据宽度: 8-bit
    DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;                      // 模式: 正常模式（非循环）
    DMA_InitStructure.DMA_Priority = DMA_Priority_Medium;              // 优先级: 中等
    DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;                       // 非内存到内存模式

	    NVIC_InitTypeDef NVIC_InitStructure;

    // 配置DMA1 Channel5中断优先级
    NVIC_InitStructure.NVIC_IRQChannel = DMA1_Channel5_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
		
    // 初始化 DMA1 Channel 5
    DMA_Init(DMA1_Channel5, &DMA_InitStructure);

    // 使能 DMA1 Channel 5 传输完成中断
    DMA_ITConfig(DMA1_Channel5, DMA_IT_TC, ENABLE);  // 传输完成中断 (TC)
    DMA_ITConfig(DMA1_Channel5, DMA_IT_HT, ENABLE);  // 半传输中断 (HT)

    // 使能 DMA1 Channel 5
    DMA_Cmd(DMA1_Channel5, ENABLE);

    // 使能 USART1 的 DMA 接收请求
    USART_DMACmd(USART1, USART_DMAReq_Rx, ENABLE);
}

/**
  * @brief  启动 DMA 接收数据
  * @param  无
  * @retval 无
  */
void DMA_StartReceive(void) {
    // 设置 DMA 传输数据量（必须与 rx_buffer 大小一致）
	memset(rx_buffer, 0, RX_BUFFER_SIZE);
    DMA_SetCurrDataCounter(DMA1_Channel5, RX_BUFFER_SIZE);
}

/**
  * @brief  DMA1 Channel 5 中断服务函数 (USART1_RX)
  * @param  无
  * @retval 无
  */
void DMA1_Channel5_IRQHandler(void) {
    // 检查传输完成中断标志 (TCIF5)
    if (DMA_GetITStatus(DMA1_IT_TC5)) {
        DMA_ClearITPendingBit(DMA1_IT_TC5);  // 清除中断标志

        // 此处处理接收完成逻辑
        // 例如: 处理 rx_buffer 中的数据, 或重新启动 DMA 接收
        // 注意: 需要手动重置 DMA 缓冲区或调整索引
        // 示例: 简单打印接收完成信息（需实现串口打印函数）
			
			Serial_SendString((char*)rx_buffer); 
			printf("\r\n");
       printf("DMA Receive Complete!\r\n");
			
			 DMA_StartReceive();
			
    }

    // 检查半传输中断标志 (HTIF5)
    if (DMA_GetITStatus(DMA1_IT_HT5)) {
        DMA_ClearITPendingBit(DMA1_IT_HT5);  // 清除中断标志

        // 此处可处理半缓冲区数据（实时性要求高的场景）
        // 示例: 处理 rx_buffer 前半部分数据
        // printf("DMA Half Receive!\r\n");
    }
}
