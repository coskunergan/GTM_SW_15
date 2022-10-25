/*
 *  GTM Quasi Controller
 *
*  Created on: Feb 17, 2022
 *
 *  Author: Coskun ERGAN
 */

#include <math.h>
#include <stdint.h>
#include <stdbool.h>
#include "quasi_controller.h"

ADC_t Adc_Index;

static uint16_t RmsCalcTimer;
static uint32_t RmsCurrentSum;
static uint32_t RmsVacSum;
static uint32_t RmsVceSum;
static uint32_t RmsNtcCoolerSum;
static uint32_t RmsNtcPlateSum;
static uint16_t RmsPower;
static uint16_t RmsCurrent;
static uint16_t RmsVac;
static uint16_t RmsVce;
static uint16_t RmsNtcCooler;
static uint16_t RmsNtcPlate;
 
static uint16_t DebugPort1;
static uint16_t DebugPort2;
static uint16_t DebugPort3;
static uint16_t DebugPort4;
 
static uint16_t *PulseWidth;
static uint16_t SetPower;
static uint16_t ActivePower;
static uint8_t *PulseTrigger;
static uint8_t MagneticLevel;
static uint8_t FanLevel;

PI_Controller PI_Isense =
{
    .Kp = 2, // 2
    .Ki = 512, // 512 Value = 1/x
    .limMin = PWM_WIDTH_MIN * PI_MULT,
    .limMax = PWM_WIDTH_MAX * PI_MULT
};

PI_Controller PI_NTC_Cooler =
{
    .Kp = 2,
    .Ki = 256,
    .limMin = 0,
    .limMax = POWER_SET_MAX * PI_MULT
};

PI_Controller PI_NTC_Plate =
{
    .Kp = 2,
    .Ki = 256,
    .limMin = 0,
    .limMax = POWER_SET_MAX * PI_MULT
};

void (* QC_ADC_Start)(ADC_t adc);

/******************************************************************/
/******************************************************************/
/******************************************************************/
int32_t QC_PI_Interger_Update(PI_Controller *pi, int32_t setpoint, int32_t measurement)
{
    int32_t limMaxInt;
    int32_t limMinInt;
    int32_t error = setpoint - measurement;
    int32_t proportional;

    error *= PI_MULT;
    proportional = error * pi->Kp;
    pi->integrator += (error + pi->prevError) / pi->Ki;
    //---------------
    if(pi->limMax > proportional)
    {
        limMaxInt = pi->limMax - proportional;
    }
    else
    {
        limMaxInt = 0;
    }
    //---------------
    if(pi->limMin < proportional)
    {
        limMinInt = pi->limMin - proportional;
    }
    else
    {
        limMinInt = 0;
    }
    //---------------
    if(pi->integrator > limMaxInt)
    {
        pi->integrator = limMaxInt;
    }
    else if(pi->integrator < limMinInt)
    {
        pi->integrator = limMinInt;
    }
    //---------------
    pi->out = proportional + pi->integrator;
    //---------------
    if(pi->out > pi->limMax)
    {
        pi->out = pi->limMax;
    }
    else if(pi->out < pi->limMin)
    {
        pi->out = pi->limMin;
    }
    //---------------
    pi->prevError = error;
    return pi->out / PI_MULT;
}
/******************************************************************/
void QC_Init()
{
    RmsCalcTimer = (uint16_t)(RMS_CALC_PERIOD / TICK_PERIOD);
}
/******************************************************************/
void QC_RunTime_Procces(void)
{
    return;
}
/******************************************************************/
void QC_SystemTickISR()
{
    uint16_t AvailablePowerCooler;
    uint16_t AvailablePowerPlate;

    //----- TEST ------
    // static bool start = false;
    // static int latency = 200;
    // if(--latency == 0 &&  start == false)
    // {
    //     start = true;
    //     //*PulseWidth = 25;
    //     *PulseTrigger = 1;
    //     ActivePower = 0;
    // }
    //------TEST-------
    //=================================================
    if(RmsCalcTimer == 0)
    {
        RmsCalcTimer = (uint16_t)(RMS_CALC_PERIOD / TICK_PERIOD);
        //---------------------------------------------
        if(RmsCurrent == 0)
        {
            RmsCurrent = 1;
        }
        RmsCurrent = (RmsCurrent + ((RmsCurrentSum / ISENSE_RMS_SAMPLE_NUM) / RmsCurrent)) / 2;
        //---------------------------------------------
        if(RmsVac == 0)
        {
            RmsVac = 1;
        }
        RmsVac = (RmsVac + ((RmsVacSum / VAC_RMS_SAMPLE_NUM) / RmsVac)) / 2;
        //---------------------------------------------
        if(RmsVce == 0)
        {
            RmsVce = 1;
        }
        RmsVce = (RmsVce + ((RmsVceSum / VCE_RMS_SAMPLE_NUM) / RmsVce)) / 2;
        //---------------------------------------------
        if(RmsNtcCooler == 0)
        {
            RmsNtcCooler = 1;
        }
        RmsNtcCooler = (RmsNtcCooler + ((RmsNtcCoolerSum / COOLER_NTC_RMS_SAMPLE_NUM) / RmsNtcCooler)) / 2;
        //---------------------------------------------
        if(RmsNtcPlate == 0)
        {
            RmsNtcPlate = 1;
        }
        RmsNtcPlate = (RmsNtcPlate + ((RmsNtcPlateSum / PLATE_NTC_RMS_SAMPLE_NUM) / RmsNtcPlate)) / 2;
        //---------------------------------------------
        RmsPower = CONVERT_POWER(RmsVac, RmsCurrent);
    }
    else
    {
        RmsCalcTimer--;
    }
    //=================================================
    if(SetPower > ActivePower)
    {
        ActivePower++;
    }
    else if(SetPower < ActivePower)
    {
        ActivePower--;
    }
    //=================================================
    if(RmsNtcCooler < COOLER_NTC_SHUTOFF_LIMIT)
    {
        RmsNtcCooler = 0;
    }
    PI_NTC_Cooler.limMax = ActivePower * (PI_MULT * 20 / 19);
    AvailablePowerCooler = QC_PI_Interger_Update(&PI_NTC_Cooler, CONVERT_COOLER_NTC_POWER(RmsNtcCooler), RmsPower);
    if(ActivePower > AvailablePowerCooler)
    {
        ActivePower = AvailablePowerCooler;
    }
    //-----------------------------
    if(RmsNtcPlate < PLATE_NTC_SHUTOFF_LIMIT)
    {
        RmsNtcPlate = 0;
    }
    PI_NTC_Plate.limMax = PI_NTC_Cooler.limMax;
    AvailablePowerPlate = QC_PI_Interger_Update(&PI_NTC_Plate, CONVERT_PLATE_NTC_POWER(RmsNtcPlate), RmsPower);
    if(ActivePower > AvailablePowerPlate)
    {
        ActivePower = AvailablePowerPlate;
    }
    //-----------------------------
    *PulseWidth = QC_PI_Interger_Update(&PI_Isense, ActivePower, RmsPower);
    //=================================================
    Adc_Index = ADC_ISENS;
    //QC_ADC_Start(Adc_Index);
    //=================================================
}
/******************************************************************/
void QC_PulseFeedbackISR()
{

}
/******************************************************************/
void QC_ADC_Result(uint16_t *adc)
{
    switch(Adc_Index)
    {
        case ADC_ISENS:
            RmsCurrentSum -= RmsCurrentSum / ISENSE_RMS_SAMPLE_NUM;
            RmsCurrentSum += (*adc) * (*adc);
            Adc_Index = ADC_VAC;
            QC_ADC_Start(Adc_Index);
            break;
        case ADC_VAC:
            RmsVacSum -= RmsVacSum / VAC_RMS_SAMPLE_NUM;
            RmsVacSum += (*adc) * (*adc);
            Adc_Index = ADC_VCE;
            QC_ADC_Start(Adc_Index);
            break;
        case ADC_VCE:
            RmsVceSum -= RmsVceSum / VCE_RMS_SAMPLE_NUM;
            RmsVceSum += (*adc) * (*adc);
            Adc_Index = ADC_NTC_COOLER;
            QC_ADC_Start(Adc_Index);
            break;
        case ADC_NTC_COOLER:
            RmsNtcCoolerSum -= RmsNtcCoolerSum / COOLER_NTC_RMS_SAMPLE_NUM;
            RmsNtcCoolerSum += (*adc) * (*adc);
            Adc_Index = ADC_NTC_PLATE;
            QC_ADC_Start(Adc_Index);
            break;
        case ADC_NTC_PLATE:
            RmsNtcPlateSum -= RmsNtcPlateSum / PLATE_NTC_RMS_SAMPLE_NUM;
            RmsNtcPlateSum += (*adc) * (*adc);
            break;
    }
}
/******************************************************************/
