/* generated vector source file - do not edit */
#include "bsp_api.h"
/* Do not build these data structures if no interrupts are currently allocated because IAR will have build errors. */
#if VECTOR_DATA_IRQ_COUNT > 0
        BSP_DONT_REMOVE const fsp_vector_t g_vector_table[BSP_ICU_VECTOR_NUM_ENTRIES] BSP_PLACE_IN_SECTION(BSP_SECTION_APPLICATION_VECTORS) =
        {
                        [0] = r_icu_isr, /* ICU IRQ6 (External pin interrupt 6) */
            [1] = r_icu_isr, /* ICU IRQ7 (External pin interrupt 7) */
            [2] = sci_uart_rxi_isr, /* SCI0 RXI (Receive data full) */
            [3] = sci_uart_txi_isr, /* SCI0 TXI (Transmit data empty) */
            [4] = sci_uart_tei_isr, /* SCI0 TEI (Transmit end) */
            [5] = sci_uart_eri_isr, /* SCI0 ERI (Receive error) */
            [6] = sci_uart_rxi_isr, /* SCI3 RXI (Receive data full) */
            [7] = sci_uart_txi_isr, /* SCI3 TXI (Transmit data empty) */
            [8] = sci_uart_tei_isr, /* SCI3 TEI (Transmit end) */
            [9] = sci_uart_eri_isr, /* SCI3 ERI (Receive error) */
            [10] = gpt_counter_overflow_isr, /* GPT1 COUNTER OVERFLOW (Overflow) */
            [11] = gpt_counter_overflow_isr, /* GPT0 COUNTER OVERFLOW (Overflow) */
            [12] = gpt_counter_overflow_isr, /* GPT2 COUNTER OVERFLOW (Overflow) */
            [13] = iic_master_rxi_isr, /* IIC0 RXI (Receive data full) */
            [14] = iic_master_txi_isr, /* IIC0 TXI (Transmit data empty) */
            [15] = iic_master_tei_isr, /* IIC0 TEI (Transmit end) */
            [16] = iic_master_eri_isr, /* IIC0 ERI (Transfer error) */
            [17] = adc_scan_end_isr, /* ADC0 SCAN END (End of A/D scanning operation) */
            [18] = r_icu_isr, /* ICU IRQ10 (External pin interrupt 10) */
            [19] = r_icu_isr, /* ICU IRQ11 (External pin interrupt 11) */
        };
        #if BSP_FEATURE_ICU_HAS_IELSR
        const bsp_interrupt_event_t g_interrupt_event_link_select[BSP_ICU_VECTOR_NUM_ENTRIES] =
        {
            [0] = BSP_PRV_VECT_ENUM(EVENT_ICU_IRQ6,GROUP0), /* ICU IRQ6 (External pin interrupt 6) */
            [1] = BSP_PRV_VECT_ENUM(EVENT_ICU_IRQ7,GROUP1), /* ICU IRQ7 (External pin interrupt 7) */
            [2] = BSP_PRV_VECT_ENUM(EVENT_SCI0_RXI,GROUP2), /* SCI0 RXI (Receive data full) */
            [3] = BSP_PRV_VECT_ENUM(EVENT_SCI0_TXI,GROUP3), /* SCI0 TXI (Transmit data empty) */
            [4] = BSP_PRV_VECT_ENUM(EVENT_SCI0_TEI,GROUP4), /* SCI0 TEI (Transmit end) */
            [5] = BSP_PRV_VECT_ENUM(EVENT_SCI0_ERI,GROUP5), /* SCI0 ERI (Receive error) */
            [6] = BSP_PRV_VECT_ENUM(EVENT_SCI3_RXI,GROUP6), /* SCI3 RXI (Receive data full) */
            [7] = BSP_PRV_VECT_ENUM(EVENT_SCI3_TXI,GROUP7), /* SCI3 TXI (Transmit data empty) */
            [8] = BSP_PRV_VECT_ENUM(EVENT_SCI3_TEI,GROUP0), /* SCI3 TEI (Transmit end) */
            [9] = BSP_PRV_VECT_ENUM(EVENT_SCI3_ERI,GROUP1), /* SCI3 ERI (Receive error) */
            [10] = BSP_PRV_VECT_ENUM(EVENT_GPT1_COUNTER_OVERFLOW,GROUP2), /* GPT1 COUNTER OVERFLOW (Overflow) */
            [11] = BSP_PRV_VECT_ENUM(EVENT_GPT0_COUNTER_OVERFLOW,GROUP3), /* GPT0 COUNTER OVERFLOW (Overflow) */
            [12] = BSP_PRV_VECT_ENUM(EVENT_GPT2_COUNTER_OVERFLOW,GROUP4), /* GPT2 COUNTER OVERFLOW (Overflow) */
            [13] = BSP_PRV_VECT_ENUM(EVENT_IIC0_RXI,GROUP5), /* IIC0 RXI (Receive data full) */
            [14] = BSP_PRV_VECT_ENUM(EVENT_IIC0_TXI,GROUP6), /* IIC0 TXI (Transmit data empty) */
            [15] = BSP_PRV_VECT_ENUM(EVENT_IIC0_TEI,GROUP7), /* IIC0 TEI (Transmit end) */
            [16] = BSP_PRV_VECT_ENUM(EVENT_IIC0_ERI,GROUP0), /* IIC0 ERI (Transfer error) */
            [17] = BSP_PRV_VECT_ENUM(EVENT_ADC0_SCAN_END,GROUP1), /* ADC0 SCAN END (End of A/D scanning operation) */
            [18] = BSP_PRV_VECT_ENUM(EVENT_ICU_IRQ10,GROUP2), /* ICU IRQ10 (External pin interrupt 10) */
            [19] = BSP_PRV_VECT_ENUM(EVENT_ICU_IRQ11,GROUP3), /* ICU IRQ11 (External pin interrupt 11) */
        };
        #endif
        #endif
