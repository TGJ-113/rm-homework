#include "bsp_can.h"

extern CAN_HandleTypeDef hcan;
volatile uint8_t LED_cmd = 0U;

void can_filter_init(void)
{
 CAN_FilterTypeDef can_filter_st ={0};
 can_filter_st.FilterActivation = ENABLE;
 can_filter_st.FilterMode = CAN_FILTERMODE_IDMASK;
 can_filter_st.FilterScale = CAN_FILTERSCALE_32BIT;
 can_filter_st.FilterIdHigh = (0x114 << 5);
 can_filter_st.FilterIdLow = 0x0000;
 can_filter_st.FilterMaskIdHigh = (0x7FF << 5);
 can_filter_st.FilterMaskIdLow = 0x0006;
 can_filter_st.FilterBank = 0;
 can_filter_st.FilterFIFOAssignment = CAN_RX_FIFO0;
 HAL_CAN_ConfigFilter(&hcan, &can_filter_st);
 HAL_CAN_Start(&hcan);
 HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING);
}
void CAN_send_CMD(uint32_t MOTOR_ID, CAN_TxHeaderTypeDef *TX,uint8_t *tx_buf, uint8_t order)
{
 uint32_t can_mailbox;
 TX->StdId = MOTOR_ID;
 TX->IDE = CAN_ID_STD;      // 标准帧
 TX->RTR = CAN_RTR_DATA;   // 数据帧
 TX->DLC = 1;             // 只发 1 个数据字节
 *tx_buf = order;        // 要发的那个字节
 HAL_CAN_AddTxMessage(&hcan, TX, tx_buf, &can_mailbox);
}
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
 CAN_RxHeaderTypeDef rx_header;
 uint8_t rx_data[8];
 HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header, rx_data);
 switch (rx_header.StdId)
 {
 case 0x114:
 LED_cmd = 1;
 break;
 default:
 break;
 }
}