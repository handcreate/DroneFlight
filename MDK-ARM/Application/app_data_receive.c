#include "app_data_receive.h"
#include "per_SI24R1.h"
#include "com_config.h"
#include "com_debug.h"

extern RemoteData remote_data;
uint8_t comm_buffer[TX_PLOAD_WIDTH] = {0};
extern RemoteState remote_state;
// 失联次数
uint8_t lost_count = 0;

uint8_t app_receive_data(void)
{
    memset(comm_buffer, 0, sizeof(comm_buffer));
    uint8_t res = per_SI24R1_RxPacket(comm_buffer);
    if(res != 0)
    {
        return 1;
    }

    if(strlen((char *)comm_buffer) == 0)
    {
        return 1;
    }

    // 帧头校验
    if(comm_buffer[0] != FRAME_HEAD_CODE_1 
        || comm_buffer[1] != FRAME_HEAD_CODE_2 
        || comm_buffer[2] != FRAME_HEAD_CODE_3) 
    {
        return 1;
    }

    // 数据校验和检查
    uint32_t sum = 0;
    for(uint8_t i = 0; i < 13; i++)
    {
        sum += comm_buffer[i];
    }
    uint32_t sum_rx = (comm_buffer[13] << 24) | (comm_buffer[14] << 16) | (comm_buffer[15] << 8) | comm_buffer[16];
    if(sum != sum_rx)
    {
        return 1;
    }

    // 数据解析
    remote_data.thr = (comm_buffer[3] << 8) | comm_buffer[4];
    remote_data.yaw = (comm_buffer[5] << 8) | comm_buffer[6];
    remote_data.pit = (comm_buffer[7] << 8) | comm_buffer[8];
    remote_data.rol = (comm_buffer[9] << 8) | comm_buffer[10];
    remote_data.shutdown = comm_buffer[11];
    remote_data.fix_height = comm_buffer[12];

    DEBUG_PRINTF("thr: %d, yaw: %d, pit: %d, rol: %d, shutdown: %d, fix_height: %d\n", 
        remote_data.thr, remote_data.yaw, remote_data.pit, 
        remote_data.rol, remote_data.shutdown, remote_data.fix_height);
    
    return 0;
}

void app_process_connect_state(uint8_t res)
{
    if(res == 0)
    {
        // 连接成功
        remote_state = CONNECTED;
        lost_count = 0;
    }
    else
    {
        lost_count++;
        if(lost_count >= MAX_RETRY_TIMES)
        {
            remote_state = DISCONNECTED;
            lost_count = 0;
        }
    }
}
