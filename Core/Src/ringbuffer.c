#include "ringbuffer.h"

/* Инициализация кольцевого буфера */
void RingBuffer_Init(RingBuffer_t *rb)
{
    rb->head = 0;
    rb->tail = 0;
}


/* Запись одного байта */
uint8_t RingBuffer_Write(RingBuffer_t *rb, uint8_t data)
{
    uint16_t next_head = (rb->head + 1) % RING_BUF_SIZE;

    /* Проверяем, заполнен ли буфер */
    if (next_head == rb->tail)
    {
        return 0;
    }

    /* Записываем байт */
    rb->buffer[rb->head] = data;

    /* Перемещаем указатель записи */
    rb->head = next_head;

    return 1;
}


/* Чтение одного байта */
uint8_t RingBuffer_Read(RingBuffer_t *rb, uint8_t *data)
{
    /* Проверяем, пустой ли буфер */
    if (rb->head == rb->tail)
    {
        return 0;
    }

    /* Читаем байт */
    *data = rb->buffer[rb->tail];

    /* Перемещаем указатель чтения */
    rb->tail = (rb->tail + 1) % RING_BUF_SIZE;

    return 1;
}


/* Проверка на пустоту */
uint8_t RingBuffer_IsEmpty(RingBuffer_t *rb)
{
    return (rb->head == rb->tail);
}


/* Проверка на заполненность */
uint8_t RingBuffer_IsFull(RingBuffer_t *rb)
{
    uint16_t next_head = (rb->head + 1) % RING_BUF_SIZE;

    return (next_head == rb->tail);
}
