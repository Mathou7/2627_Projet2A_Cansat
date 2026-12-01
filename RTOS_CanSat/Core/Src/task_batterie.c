#include "main.h"
#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "app_config.h"
#include "task_batterie.h"
#include "task_log.h"
#include "task_sd.h"

extern ADC_HandleTypeDef hadc1;

// Convertit la valeur brute de l'ADC en millivolts batterie
static uint32_t Batterie_BrutVersMv(uint32_t brut)
{
    uint32_t v_adc_mV = brut * VREF_MV / ADC_MAX;
    return v_adc_mV * (BAT_R_HAUT_KOHM + BAT_R_BAS_KOHM) / BAT_R_BAS_KOHM;
}

// Fait une conversion ADC et renvoie la valeur brute (0 à 4095)
static uint32_t Batterie_LireBrut(void)
{
    uint32_t brut;

    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1,10);
    brut = HAL_ADC_GetValue(&hadc1);
    HAL_ADC_Stop(&hadc1);

    return brut;
}

// Task Batterie
static void T_Batterie(void *argument)
{
    (void)argument;

    HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);

    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(PERIODE_BATTERIE_MS));

        uint32_t mV = Batterie_BrutVersMv(Batterie_LireBrut());

        // Prépare et envoie les données à T_SD
        Message_t m = {0};
        m.type = MSG_BATTERIE;
        m.t_ms = xLastWake * portTICK_PERIOD_MS;
        m.batterie.tension_mV = mV;
        m.batterie.lignes_log_perdues = Log_LignesPerdues();
        (void)TaskSD_Envoyer(&m, 0);
    }
}

// Task Batterie Init
void TaskBatterie_Init(void)
{
    BaseType_t ok = xTaskCreate(T_Batterie, "batterie", PILE_BATTERIE, NULL, PRIO_BATTERIE,NULL);
    configASSERT(ok == pdPASS);
}
