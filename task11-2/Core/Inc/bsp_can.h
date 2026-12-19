#ifndef BSP_CAN_H
#define BSP_CAN_H

#include "main.h"

#define BSP_CAN_ID        0x114U
#define BSP_CAN_RX_FIFO   CAN_RX_FIFO0

extern volatile uint8_t LED_cmd;
void can_filter_init(void);
void CAN_send_CMD(uint32_t MOTOR_ID, CAN_TxHeaderTypeDef *TX,uint8_t *tx_buf, uint8_t order);
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);

#endif