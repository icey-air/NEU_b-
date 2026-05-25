/*
 * Photocube.c
 *
 *  Created on: 2026年5月13日
 *      Author: Shawn
 */
#include "hal_data.h"
#include "ADC/ADC.h"

#define PHOTO_A_PIN BSP_IO_PORT_01_PIN_03
#define PHOTO_B_PIN BSP_IO_PORT_01_PIN_04
#define PHOTO_C_PIN BSP_IO_PORT_01_PIN_05

#define GRAY_ADC_CHANNEL  ADC_CHANNEL_2      // 模拟输出接 AN002

extern uint16_t white[8];
extern uint16_t black[8];

static void GRAY_SelectChannel(uint8_t channel)
{
    R_IOPORT_PinWrite(&g_ioport_ctrl, PHOTO_A_PIN, (channel & 0x01) ? BSP_IO_LEVEL_HIGH : BSP_IO_LEVEL_LOW);
    R_IOPORT_PinWrite(&g_ioport_ctrl, PHOTO_B_PIN, (channel & 0x02) ? BSP_IO_LEVEL_HIGH : BSP_IO_LEVEL_LOW);
    R_IOPORT_PinWrite(&g_ioport_ctrl, PHOTO_C_PIN, (channel & 0x04) ? BSP_IO_LEVEL_HIGH : BSP_IO_LEVEL_LOW);
    R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MICROSECONDS);
}


void Photocube_Init(void)
{
    ADC_Init();
    GRAY_SelectChannel(0);
}

uint16_t GRAY_ReadSingleChannel(uint8_t channel)
{
    if (channel > 7) return 0;
    GRAY_SelectChannel(channel);
    return ADC_Read(GRAY_ADC_CHANNEL);
}

void GRAY_ReadAll(uint16_t *buffer)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        GRAY_SelectChannel(i);
        R_BSP_SoftwareDelay(20, BSP_DELAY_UNITS_MICROSECONDS);

        uint32_t sum = 0;
        for (uint8_t j = 0; j < 4; j++)
        {
            sum += ADC_Read(GRAY_ADC_CHANNEL);
        }
        buffer[i] = (uint16_t)(sum / 4);
    }
}

void GRAY_ReadAll_Binary(uint8_t *binary_out)
{
    uint16_t raw[8];
    GRAY_ReadAll(raw);

    for (int i = 0; i < 8; i++)
    {
        if (raw[i] < black[i] + 150)
            binary_out[i] = 0;
        else if (raw[i] > white[i] - 150)
            binary_out[i] = 1;
        else
            binary_out[i] = 1;
    }
}

void GRAY_ReadAll_Decimal(float *decimal_out)
{
    uint16_t raw[8];
    GRAY_ReadAll(raw);

    for(int i = 0; i < 8; i++)
    {
        decimal_out[i]=(((float)raw[i]-(float)black[i])/((float)white[i]-(float)black[i]+100.0))*100.0;
    if(decimal_out[i]>=100.0)
    {
    decimal_out[i]=100.0;
    }
    }


}




uint8_t GRAY_IsLineDetected(uint8_t *binary_data)
{
    for (int i = 0; i < 8; i++)
    {
        if (binary_data[i] == 0)
            return 1;
    }
    return 0;
}

float TrackSensor_GetPosition_1(float sensor_state[8])
{
    float weighted_sum = 0.0f;
    float weight_sum = 0.0f;

    const float weight[8] = {-3.5f, -2.5f, -1.5f, -0.5f, 0.5f, 1.5f, 2.5f, 0.0f};

    for(int i = 0; i < 7; i++)  // 只处理前7路，第8路直接跳过
    {
        // sensor_state[i] 是 0-100，值越小越黑
        // 黑线强度：值越小强度越大
        float black_intensity = (100.0f - sensor_state[i]) / 100.0f;

        weighted_sum += weight[i] * black_intensity;
        weight_sum += black_intensity;
    }

    // 丢线保护
    if(weight_sum < 0.01f)
        return 0.0f;
    float final=weighted_sum / weight_sum;
    if((final<0.15f)&&(final>-0.15f))
    {
    final=0.0f;
    }

    return final;
}


float TrackSensor_GetPosition(uint8_t sensor_state[8])
{
    float weighted_sum = 0.0f;
    int active_count = 0;

    const float weight[8] = {-4.0f, -3.0f, -2.0f, -1.0f, 1.0f, 2.0f, 3.0f, 4.0f};

    for (int i = 0; i < 8; i++)
    {
        if (sensor_state[i] == 0)
        {
            weighted_sum += weight[i];
            active_count++;
        }
    }

    if (active_count == 0)
        return 999.0f;

    return weighted_sum / (float)active_count;
}

/**
 * @brief 根据传感器二值化状态检测是否检测到横着的黑心
 * @param binary_state 8位传感器状态（0=黑线，1=白线）
* @return 是否检测到横着的线，8为检测到 未检测到持续返回24
 */
uint16_t TASK3_Check_Line(uint8_t binary_data[8])
{
    uint16_t count=0;
for(uint8_t i=0;i<8;i++)
{
   if(binary_data[i]==0)
  {
    count++;
  }
}

if(count>=8)
{
return 8;

}
else
{
return 24;
}
}



