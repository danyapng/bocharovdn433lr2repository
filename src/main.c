#include "mik32_hal_pcc.h"
#include "mik32_hal_gpio.h"

// Простая функция задержки
void delay(volatile uint32_t count) {
    while (count--) {
        __asm__("nop");
    }
}

int main() {
    // Тактирование порта GPIO_0 (без этого обращения к регистрам порта не работают)
    __HAL_PCC_GPIO_0_CLK_ENABLE();

    // Настраиваем PORT0_3 (на start-mik32-v1 к нему подключён светодиод) как выход
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_3;
    GPIO_InitStruct.Mode = HAL_GPIO_MODE_GPIO_OUTPUT;
    GPIO_InitStruct.Pull = HAL_GPIO_PULL_NONE;
    GPIO_InitStruct.DS = HAL_GPIO_DS_2MA;

    HAL_GPIO_Init(GPIO_0, &GPIO_InitStruct);

    while (1) {
        // Установка высокого уровня на пине
        HAL_GPIO_WritePin(GPIO_0, GPIO_PIN_3, GPIO_PIN_HIGH);
        delay(500000);

        // Установка низкого уровня на пине
        HAL_GPIO_WritePin(GPIO_0, GPIO_PIN_3, GPIO_PIN_LOW);
        delay(500000);
    }
}
