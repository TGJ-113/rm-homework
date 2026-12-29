#include "input_task.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"

#define IS_KEY_PRESSED() (HAL_GPIO_ReadPin(KEY_GPIO_Port, KEY_Pin) == GPIO_PIN_RESET)
#define KEY_CHECK_INTERVAL 10      // 按键检测间隔
#define KEY_DEBOUNCE_TIME 30       // 消抖时间
#define KEY_DEBOUNCE_COUNT (KEY_DEBOUNCE_TIME / KEY_CHECK_INTERVAL)  // 30/10=3 次

uint8_t isKey1Clicked()
{
    static uint8_t count = 0;    // 消抖计数
    static uint8_t pressed = 0;  // 每次按键只返回一次点击事件
    if (IS_KEY_PRESSED() && !pressed)
    {
        count++;
        if (count >= KEY_DEBOUNCE_COUNT && IS_KEY_PRESSED())
        {
            pressed = 1;
            return 1;  // 按键被点击
        }
    }
    if (!IS_KEY_PRESSED())
    {
        pressed = 0;
        count = 0;
    }
    return 0;
}
uint16_t raw = 0;
float volt = 0;
volatile float angle_ADC = 0;
extern osThreadId_t input_taskHandle;
volatile uint32_t mode = 0U;

void Startinput_task(void *argument)
{
	while(1)
	{
		HAL_ADC_Start(&hadc1);
		HAL_ADC_PollForConversion(&hadc1, 2);
		raw = HAL_ADC_GetValue(&hadc1);
		volt = raw * 3.3f/4095.f;
		angle_ADC = volt * 180.f/3.3f;
    HAL_ADC_Stop(&hadc1);
		vTaskDelay(10);
		if(isKey1Clicked())
		{
			switch(mode)
			{
				case 0:
					mode = 1;
				  break;
        case 1:
          mode = 2;
          break;
        case 2:
          mode = 0;
          break;
        default:
          break;					
			}
		}
	}
}