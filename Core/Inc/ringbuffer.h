
#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#include "stm32f1xx_hal.h"

#define RING_BUF_SIZE 1000

typedef struct
{
    uint8_t buffer[RING_BUF_SIZE];
    volatile uint16_t head;
    volatile uint16_t tail;
} RingBuffer_t;

/* Инициализация кольцевого буфера */
void RingBuffer_Init(RingBuffer_t *rb);

/* Запись и чтение одного байта */
uint8_t RingBuffer_Write(RingBuffer_t *rb, uint8_t data);
uint8_t RingBuffer_Read(RingBuffer_t *rb, uint8_t *data);

/* Проверка состояния буфера */
uint8_t RingBuffer_IsEmpty(RingBuffer_t *rb);
uint8_t RingBuffer_IsFull(RingBuffer_t *rb);

#endif
