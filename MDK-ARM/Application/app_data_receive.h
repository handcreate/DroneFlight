#ifndef __APP_DATA_RECEIVE_H__
#define __APP_DATA_RECEIVE_H__

#include "main.h"

// 定义三位帧头校验码
#define FRAME_HEAD_CODE_1 'X'
#define FRAME_HEAD_CODE_2 'I'
#define FRAME_HEAD_CODE_3 'S'

/**********************************************************************
 * @brief    接收数据处理函数
 * @return uint8_t       0:接收成功 1:接收失败 或 没有接收到数据
 * 
 * @note     <特别提醒>
**********************************************************************/
uint8_t app_receive_data(void);

#endif /* __APP_DATA_RECEIVE_H__ */

