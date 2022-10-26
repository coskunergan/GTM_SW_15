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
    CHA = 0,
    CHB,
    NUMBER_OF_CH
} QC_Channel_t;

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

typedef struct
{
    void (*QC_ADC_Start)(ADC_t adc);
    uint16_t *PulseWidth;
    uint16_t **SetPower;
    uint16_t **ActivePower;
} QC_ControlStructure;

typedef struct
{
    void (*QC_ADC_Start)(ADC_t adc);
    ADC_t Adc_Index;
    PI_Controller PI_Isense;
    PI_Controller PI_NTC_Cooler;
    PI_Controller PI_NTC_Plate;
    uint16_t RmsCalcTimer;
    uint32_t RmsCurrentSum;
    uint32_t RmsVacSum;
    uint32_t RmsVceSum;
    uint32_t RmsNtcCoolerSum;
    uint32_t RmsNtcPlateSum;
    uint16_t RmsPower;
    uint16_t RmsCurrent;
    uint16_t RmsVac;
    uint16_t RmsVce;
    uint16_t RmsNtcCooler;
    uint16_t RmsNtcPlate;
    uint16_t *PulseWidth;
    uint16_t SetPower;
    uint16_t ActivePower;
} QC_DataStructure;

int32_t QC_PI_Interger_Update(PI_Controller *pi, int32_t setpoint, int32_t measurement);
void QC_PulseFeedbackISR(void);
void QC_SystemTickISR(uint8_t ch);
extern void (*QC_ADC_Start[NUMBER_OF_CH])(ADC_t adc);
void QC_ADC_Result(uint16_t *adc, uint8_t ch);
void QC_Init(QC_ControlStructure *control, QC_Channel_t ch);
void QC_RunTime_Procces(void);

#endif  //QUASI_CONTROLLER
