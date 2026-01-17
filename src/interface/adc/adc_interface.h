#ifndef ADC_INTERFACE_H_
#define ADC_INTERFACE_H_

#define ADC_CH_NUM (8)

#define VIN_ADC        (adc_out[0])
#define VCC_ADC         (adc_out[1])
#define V4V_ADC         (adc_out[2])
#define V3V3_ADC        (adc_out[3])
#define BAT_VOL         (adc_out[4])
#define BAT_TEMP           (adc_out[5])
#define GPS_ADC           (adc_out[6])
#define TT_ANT_ADC        (adc_out[7])

#define VIN_ADC_CH        (1U)
#define VCC_ADC_CH         (34U)
#define V4V_ADC_CH         (2U)
#define V3V3_ADC_CH        (6U)
#define BAT_VOL_CH         (3U)
#define BAT_TEMP_CH         (0U)
#define GPS_ADC_CH          (40U)
#define TT_ANT_ADC_CH        (42U)


extern void adc_init_interface(void);
extern void adc_run_interface(uint32_t* adc_out);

#endif /* ADC_INTERFACE_H_ */
