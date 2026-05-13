/*
 * Photocube.c
 *
 *  Created on: 2026年5月13日
 *      Author: Shawn
 */
#include "hal_data.h"
#include "ADC/ADC.h"

#define PHOTO_A_PIN BSP_IO_PORT_00_PIN_03
#define PHOTO_B_PIN BSP_IO_PORT_00_PIN_04
#define PHOTO_C_PIN BSP_IO_PORT_00_PIN_05

#define GRAY_ADC_CHANNEL  ADC_CHANNEL_2      // 模拟输出接 AN002


uint16_t white[8] = {0};
uint16_t black[8] = {0};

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

uint8_t GRAY_IsLineDetected(uint8_t *binary_data)
{
    for (int i = 0; i < 8; i++)
    {
        if (binary_data[i] == 0)
            return 1;
    }
    return 0;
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




