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

QC_DataStructure QC_Data[NUMBER_OF_CH];

QC_ControlStructure QC_Control;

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
void QC_Init(QC_ControlStructure *control, QC_Channel_t ch)
{
    QC_Data[ch].QC_ADC_Start = control->QC_ADC_Start;
    QC_Data[ch].PulseWidth = control->PulseWidth;
    *(control->SetPower) = &QC_Data[ch].SetPower;
    *(control->ActivePower) = &QC_Data[ch].ActivePower;
    QC_Data[ch].RmsCalcTimer = (uint16_t)(RMS_CALC_PERIOD / TICK_PERIOD);

    QC_Data[ch].PI_Isense.Kp = 2;
    QC_Data[ch].PI_Isense.Ki = 512;
    QC_Data[ch].PI_Isense.limMin = PWM_WIDTH_MIN * PI_MULT;
    QC_Data[ch].PI_Isense.limMax = PWM_WIDTH_MAX * PI_MULT;

    QC_Data[ch].PI_NTC_Cooler.Kp = 2;
    QC_Data[ch].PI_NTC_Cooler.Ki = 256;
    QC_Data[ch].PI_NTC_Cooler.limMin = 0;
    QC_Data[ch].PI_NTC_Cooler.limMax = POWER_SET_MAX * PI_MULT;

    QC_Data[ch].PI_NTC_Plate.Kp = 2;
    QC_Data[ch].PI_NTC_Plate.Ki = 256;
    QC_Data[ch].PI_NTC_Plate.limMin = 0;
    QC_Data[ch].PI_NTC_Plate.limMax = POWER_SET_MAX * PI_MULT;
}
/******************************************************************/
void QC_RunTime_Procces(void)
{
    return;
}
/******************************************************************/
void QC_SystemTickISR(QC_Channel_t ch)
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
    if(QC_Data[ch].RmsCalcTimer == 0)
    {
        QC_Data[ch].RmsCalcTimer = (uint16_t)(RMS_CALC_PERIOD / TICK_PERIOD);
        //---------------------------------------------
        if(QC_Data[ch].RmsCurrent == 0)
        {
            QC_Data[ch].RmsCurrent = 1;
        }
        QC_Data[ch].RmsCurrent = (QC_Data[ch].RmsCurrent + ((QC_Data[ch].RmsCurrentSum / ISENSE_RMS_SAMPLE_NUM) / QC_Data[ch].RmsCurrent)) / 2;
        //---------------------------------------------
        if(QC_Data[ch].RmsVac == 0)
        {
            QC_Data[ch].RmsVac = 1;
        }
        QC_Data[ch].RmsVac = (QC_Data[ch].RmsVac + ((QC_Data[ch].RmsVacSum / VAC_RMS_SAMPLE_NUM) / QC_Data[ch].RmsVac)) / 2;
        //---------------------------------------------
        if(QC_Data[ch].RmsVce == 0)
        {
            QC_Data[ch].RmsVce = 1;
        }
        QC_Data[ch].RmsVce = (QC_Data[ch].RmsVce + ((QC_Data[ch].RmsVceSum / VCE_RMS_SAMPLE_NUM) / QC_Data[ch].RmsVce)) / 2;
        //---------------------------------------------
        if(QC_Data[ch].RmsNtcCooler == 0)
        {
            QC_Data[ch].RmsNtcCooler = 1;
        }
        QC_Data[ch].RmsNtcCooler = (QC_Data[ch].RmsNtcCooler + ((QC_Data[ch].RmsNtcCoolerSum / COOLER_NTC_RMS_SAMPLE_NUM) / QC_Data[ch].RmsNtcCooler)) / 2;
        //---------------------------------------------
        if(QC_Data[ch].RmsNtcPlate == 0)
        {
            QC_Data[ch].RmsNtcPlate = 1;
        }
        QC_Data[ch].RmsNtcPlate = (QC_Data[ch].RmsNtcPlate + ((QC_Data[ch].RmsNtcPlateSum / PLATE_NTC_RMS_SAMPLE_NUM) / QC_Data[ch].RmsNtcPlate)) / 2;
        //---------------------------------------------
        QC_Data[ch].RmsPower = CONVERT_POWER(QC_Data[ch].RmsVac, QC_Data[ch].RmsCurrent);
    }
    else
    {
        QC_Data[ch].RmsCalcTimer--;
    }
    //=================================================
    if(QC_Data[ch].SetPower > QC_Data[ch].ActivePower)
    {
        QC_Data[ch].ActivePower++;
    }
    else if(QC_Data[ch].SetPower < QC_Data[ch].ActivePower)
    {
        QC_Data[ch].ActivePower--;
    }
    //=================================================
    if(QC_Data[ch].RmsNtcCooler < COOLER_NTC_SHUTOFF_LIMIT)
    {
        QC_Data[ch].RmsNtcCooler = 0;
    }
    QC_Data[ch].PI_NTC_Cooler.limMax = QC_Data[ch].ActivePower * (PI_MULT * 20 / 19);
    AvailablePowerCooler = QC_PI_Interger_Update(&QC_Data[ch].PI_NTC_Cooler, CONVERT_COOLER_NTC_POWER(QC_Data[ch].RmsNtcCooler), QC_Data[ch].RmsPower);
    if(QC_Data[ch].ActivePower > AvailablePowerCooler)
    {
        QC_Data[ch].ActivePower = AvailablePowerCooler;
    }
    //-----------------------------
    if(QC_Data[ch].RmsNtcPlate < PLATE_NTC_SHUTOFF_LIMIT)
    {
        QC_Data[ch].RmsNtcPlate = 0;
    }
    QC_Data[ch].PI_NTC_Plate.limMax = QC_Data[ch].PI_NTC_Cooler.limMax;
    AvailablePowerPlate = QC_PI_Interger_Update(&QC_Data[ch].PI_NTC_Plate, CONVERT_PLATE_NTC_POWER(QC_Data[ch].RmsNtcPlate), QC_Data[ch].RmsPower);
    if(QC_Data[ch].ActivePower > AvailablePowerPlate)
    {
        QC_Data[ch].ActivePower = AvailablePowerPlate;
    }
    //-----------------------------
    *QC_Data[ch].PulseWidth = QC_PI_Interger_Update(&QC_Data[ch].PI_Isense, QC_Data[ch].ActivePower, QC_Data[ch].RmsPower);
    //=================================================
    QC_Data[ch].Adc_Index = ADC_ISENS;
    QC_Data[ch].QC_ADC_Start(QC_Data[ch].Adc_Index);
    //=================================================
    QC_Data[ch].ActivePower += (ch * 100) + 1;// Coskun TEST
    QC_Data[ch].SetPower += (ch * 100) + 1; // Coskun TEST
}
/******************************************************************/
void QC_PulseFeedbackISR(void)
{

}
/******************************************************************/
void QC_ADC_Result(uint16_t *adc, QC_Channel_t ch)
{
    switch(QC_Data[ch].Adc_Index)
    {
        case ADC_ISENS:
            QC_Data[ch].RmsCurrentSum -= QC_Data[ch].RmsCurrentSum / ISENSE_RMS_SAMPLE_NUM;
            QC_Data[ch].RmsCurrentSum += (*adc) * (*adc);
            QC_Data[ch].Adc_Index = ADC_VAC;
            QC_ADC_Start[ch](QC_Data[ch].Adc_Index);
            break;
        case ADC_VAC:
            QC_Data[ch].RmsVacSum -=  QC_Data[ch].RmsVacSum / VAC_RMS_SAMPLE_NUM;
            QC_Data[ch].RmsVacSum += (*adc) * (*adc);
            QC_Data[ch].Adc_Index = ADC_VCE;
            QC_ADC_Start[ch](QC_Data[ch].Adc_Index);
            break;
        case ADC_VCE:
            QC_Data[ch].RmsVceSum -= QC_Data[ch].RmsVceSum / VCE_RMS_SAMPLE_NUM;
            QC_Data[ch].RmsVceSum += (*adc) * (*adc);
            QC_Data[ch].Adc_Index = ADC_NTC_COOLER;
            QC_ADC_Start[ch](QC_Data[ch].Adc_Index);
            break;
        case ADC_NTC_COOLER:
            QC_Data[ch].RmsNtcCoolerSum -= QC_Data[ch].RmsNtcCoolerSum / COOLER_NTC_RMS_SAMPLE_NUM;
            QC_Data[ch].RmsNtcCoolerSum += (*adc) * (*adc);
            QC_Data[ch].Adc_Index = ADC_NTC_PLATE;
            QC_ADC_Start[ch](QC_Data[ch].Adc_Index);
            break;
        case ADC_NTC_PLATE:
            QC_Data[ch].RmsNtcPlateSum -= QC_Data[ch].RmsNtcPlateSum / PLATE_NTC_RMS_SAMPLE_NUM;
            QC_Data[ch].RmsNtcPlateSum += (*adc) * (*adc);
            break;
    }
}
/******************************************************************/
