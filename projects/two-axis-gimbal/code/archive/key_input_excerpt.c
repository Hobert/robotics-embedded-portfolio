/* Original board I/O excerpt from the archived competition firmware. */
#include <stdint.h>
#include "stm32f4xx_hal.h"

uint8_t key_read(void)
{
	uint8_t temp = 0;
	if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_4) == GPIO_PIN_RESET)
	{
		temp = 1;
	}
	if(HAL_GPIO_ReadPin(GPIOD,GPIO_PIN_7) == GPIO_PIN_SET)
	{
		temp = 2;
	}
	if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6) == GPIO_PIN_RESET)
	{
		temp = 3;
	}
	if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7) == GPIO_PIN_RESET)
	{
		temp = 4;
	}
	return temp;

}
