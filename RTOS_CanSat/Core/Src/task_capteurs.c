#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "app_config.h"
#include "bno055.h"
#include "task_log.h"
#include "task_sd.h"
#include "task_capteurs.h"

static void T_Capteurs(void *argument)
{
    (void)argument;
    uint8_t id = 0;

    // On laisse le BNO055 démarrer
    vTaskDelay(pdMS_TO_TICKS(BNO055_DELAI_BOOT_MS));

    // On vérifie qu'il répond, puis on le passe en mode AMG
    if (BNO055_LireChipId(&id) == HAL_OK && id == BNO055_CHIP_ID_ATTENDU)
    {
        if (BNO055_PasserEnAMG() == HAL_OK)
        {
            vTaskDelay(pdMS_TO_TICKS(BNO055_DELAI_MODE_MS));
            Log_Printf("[CAPT] BNO055 OK, mode AMG\r\n");
        }
        else
        {
            Log_Printf("[CAPT] BNO055 : echec du passage en AMG\r\n");
        }
    }
    else
    {
        Log_Printf("[CAPT] BNO055 ne repond pas (id 0x%02X)\r\n", (unsigned)id);
    }

    // Boucle périodique (100 Hz)
    TickType_t xLastWake = xTaskGetTickCount();
    uint32_t tour = 0;
    uint32_t erreurs_i2c = 0;
    uint32_t mesures_perdues = 0;

    for (;;)
    {
        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(PERIODE_CAPTEURS_MS));

        Message_t m = {0};
        m.type = MSG_MESURE;
        m.t_ms = xLastWake * portTICK_PERIOD_MS;

        if (BNO055_LireAccGyr(m.mesure.acc, m.mesure.gyr) != HAL_OK)
        {
            erreurs_i2c++;
        }
        else if (TaskSD_Envoyer(&m, 0) != pdPASS)
        {
            mesures_perdues++;
        }

        // Une ligne de contrôle par seconde
        tour++;
        if (tour % 100 == 0)
        {
            Log_Printf("[CAPT] acc=%d,%d,%d err=%lu perdu=%lu\r\n",
                       m.mesure.acc[0], m.mesure.acc[1], m.mesure.acc[2],
                       (unsigned long)erreurs_i2c, (unsigned long)mesures_perdues);
        }
    }
}

void TaskCapteurs_Init(void)
{
    BaseType_t ok = xTaskCreate(T_Capteurs, "capteurs", PILE_CAPTEURS, NULL, PRIO_CAPTEURS, NULL);
    configASSERT(ok == pdPASS);
}
