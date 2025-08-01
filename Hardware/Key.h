#ifndef __KEY_H
#define __KEY_H
#define RX_BUFFER_SIZE  10

// 外部变量声明（在 dma.c 中定义）
extern uint8_t rx_buffer[RX_BUFFER_SIZE];
extern uint8_t rx_index;

// 函数声明
void DMA_Configuration(void);
void DMA_StartReceive(void);
#endif
