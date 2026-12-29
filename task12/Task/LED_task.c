#include "LED_task.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

extern osThreadId_t LEDTaskHandle;
extern volatile uint32_t mode;
static uint32_t now = 0;
static uint32_t led_last_ms = 0;
static uint32_t mode_last =  0xFF;  //初始化避免直接和mode一致没法进行记录状态进而进行闪烁计时

void StartLEDTask(void *argument)
{
	while(1)
	{
		now = osKernelGetTickCount();
		if(mode != mode_last)
		{
			mode_last = mode;
			led_last_ms = now;
		}
		
		if(mode == 0)
		{
			if((uint32_t)(now - led_last_ms)>=500)
			{
				led_last_ms+=500;
				HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
			}
			vTaskDelay(10);
		}
		if(mode == 1)
		{
			HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
			vTaskDelay(10);
		}
		if(mode == 2)
		{
			if((uint32_t)(now - led_last_ms)>=100)
			{
				led_last_ms+=100;
				HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
			}
			vTaskDelay(10);
		}
	}
}