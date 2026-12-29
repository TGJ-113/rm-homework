#include "message_task.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "usart.h"
#include "CRCs.h"

extern osThreadId_t message_taskHandle;
extern osMessageQueueId_t SerialQueueHandle;
extern volatile uint32_t mode;
volatile uint32_t Serial_angle = 90;
uint8_t receive;
uint8_t command[30];
uint8_t commandIndex = 0;
uint8_t commandLength;


void Startmessage_task(void *argument)
{
	UART1_Receive_Start();
	while(1)
	{
		
		
			osMessageQueueGet(SerialQueueHandle, &receive, 0, osWaitForever);
			if(commandIndex == 0)
			{
				if(receive == 0xA5)
				{
					command[0] = receive;
					commandIndex++;
				}
			}
			else if(commandIndex == 1)
			{
				command[1] = receive;
				commandIndex++;
			}
			else
			{
				command[2] = receive;
				commandIndex++;
				if(commandIndex == 3)
		    {
				if(CRC08_Verify(command, 3))
				{
					Serial_angle = command[1];
					HAL_UART_Transmit(&huart1, command, 3, 10);
				}
				commandIndex = 0;
			 }
		}
	}
}