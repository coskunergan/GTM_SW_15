/*
 *  GTM Quasi Controller
 *
 *  Created on: Feb 17, 2022
 *
 *  Author: Coskun ERGAN
 */

#ifndef QUASI_CONTROLLER
#define QUASI_CONTROLLER

#include <stdint.h>
//---------------
#define TICK_PERIOD             1e-3 /*1mS*/
//---------------
#define POWER_START_LATENCY     5e-3    /*5mS for PSIM*/
#define PWM_WIDTH_MIN           500    /* ~10.8uS */
#define PWM_WIDTH_MAX           900    /*222V 1600W*/
#define POWER_SET_MAX           3600
#define COOLER_NTC_SHUTOFF_LIMIT 40
#define PLATE_NTC_SHUTOFF_LIMIT  65
//---------------
#define RMS_CALC_PERIOD             20e-3   /*20mS*/
#define ISENSE_RMS_SAMPLE_NUM       256
#define VAC_RMS_SAMPLE_NUM          256
#define COOLER_NTC_RMS_SAMPLE_NUM   256
#define PLATE_NTC_RMS_SAMPLE_NUM    256
#define VCE_RMS_SAMPLE_NUM          256
//---------------
#define PI_MULT   4096
//---------------
#define CONVERT_POWER(u,i)    ((uint32_t)((uint32_t)u * (uint32_t)i) / 3360) // 210(10bit adc) 
#define CONVERT_COOLER_NTC_POWER(x) (x * 1)
#define CONVERT_PLATE_NTC_POWER(x) (x * 1)
//---------------
typedef enum
{
    ADC_ISENS,
    ADC_VAC,
    ADC_VCE,
    ADC_NTC_COOLER,
    ADC_NTC_PLATE
} ADC_t;

typedef struct
{
    int32_t Kp;
    int32_t Ki;
    int32_t limMin;
    int32_t limMax;
    int32_t integrator;
    int32_t prevError;
    int32_t out;
} PI_Controller;

int32_t QC_PI_Interger_Update(PI_Controller *pi, int32_t setpoint, int32_t measurement);
void QC_PulseFeedbackISR(void);
void QC_SystemTickISR(void);
extern void (* QC_ADC_Start)(ADC_t adc);
void QC_ADC_Result(uint16_t *adc);
void QC_Init(void);
void QC_RunTime_Procces(void);

#endif  //QUASI_CONTROLLER
