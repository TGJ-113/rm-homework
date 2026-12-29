#include "control_task.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "tim.h"
#include "math.h"
#include "CRCs.h"
#include "usart.h"

extern osThreadId_t control_taskHandle;
extern volatile float angle_ADC;
extern volatile uint32_t mode;
extern volatile uint32_t Serial_angle;
volatile float current_angle = 90.0f;
float target_angle;
float max_step = 2.0f;  //此处固定限速角度避免跳变



void Startcontrol_task(void *argument)
{
	TickType_t xLastWakeTime = xTaskGetTickCount();
	while(1)
	{
		switch(mode)
			{
				case 0:
					target_angle = 90.0f;
				  break;
        case 1:
          target_angle = angle_ADC;
          break;
        case 2:
          target_angle = Serial_angle;
          break;
        default:
          break;					
			}    //确定各个模式下的角度设置
		
			//进行限速避免跳变抽搐
			if((target_angle - current_angle)>max_step)
			{
				current_angle += max_step;
			}
			else if((current_angle - target_angle)>max_step)
			{
				current_angle -= max_step;
			}
			else
			{
				current_angle = target_angle;
			}
			
			uint16_t ccr = (current_angle * 2000 / 180) + 500; 		//角度 = (CCR − 500) × 180 / 2000
		  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, ccr);
			vTaskDelayUntil(&xLastWakeTime, 20);
	}
}
