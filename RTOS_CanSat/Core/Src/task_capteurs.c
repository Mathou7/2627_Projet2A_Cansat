#include <stdbool.h>
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "app_config.h"
#include "bno055.h"
#include "bmp581.h"
#include "task_log.h"
#include "task_sd.h"
#include "task_capteurs.h"

// Prépare le BNO055, renvoie true s'il est prêt
static bool Init_IMU(void)
{
    uint8_t id = 0;

    if (BNO055_LireChipId(&id) != HAL_OK || id != BNO055_CHIP_ID_ATTENDU)
    {
        Log_Printf("[IMU] ne repond pas (id 0x%02X)\r\n", (unsigned)id);
        return false;
    }
    if (BNO055_PasserEnAMG() != HAL_OK)
    {
        Log_Printf("[IMU] echec du passage en AMG\r\n");
        return false;
    }
    vTaskDelay(pdMS_TO_TICKS(BNO055_DELAI_MODE_MS));
    Log_Printf("[IMU] OK, mode AMG\r\n");
    return true;
}

// Prépare le BMP581, renvoie true s'il est prêt
static bool Init_Baro(void)
{
    uint8_t id = 0;

    if (BMP581_LireChipId(&id) != HAL_OK || id != BMP581_CHIP_ID_ATTENDU)
    {
        Log_Printf("[BARO] ne repond pas (id 0x%02X)\r\n", (unsigned)id);
        return false;
    }
    if (BMP581_Configurer() != HAL_OK)
    {
        Log_Printf("[BARO] echec de la configuration\r\n");
        return false;
    }
    vTaskDelay(pdMS_TO_TICKS(BMP581_DELAI_PREMIERE_MS));
    if (BMP581_VerifierConfig() != HAL_OK)
    {
        Log_Printf("[BARO] reglages refuses, valeurs par defaut\r\n");
    }
    Log_Printf("[BARO] OK, mode normal 20 Hz\r\n");
    return true;
}

static void T_Capteurs(void *argument)
{
    (void)argument;

    // On laisse les capteurs démarrer
    vTaskDelay(pdMS_TO_TICKS(BNO055_DELAI_BOOT_MS));

    bool imu_ok  = Init_IMU();
    bool baro_ok = Init_Baro();

    // Boucle périodique (100 Hz)
    TickType_t xLastWake = xTaskGetTickCount();
    uint32_t tour = 0;
    uint32_t err_imu = 0;
    uint32_t err_baro = 0;
    uint32_t perdues = 0;
    uint32_t derniere_p = 0;      // dernière pression lue (Pa)
    int16_t  derniere_t = 0;      // dernière température lue (centièmes de °C)

    for (;;)
    {
        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(PERIODE_CAPTEURS_MS));

        Message_t m = {0};
        m.type = MSG_MESURE;
        m.t_ms = xLastWake * portTICK_PERIOD_MS;
        bool donnees = false;

        // IMU à chaque tour
        if (imu_ok)
        {
            if (BNO055_LireAccGyr(m.mesure.acc, m.mesure.gyr) == HAL_OK)
            {
                donnees = true;
            }
            else
            {
                err_imu++;
            }
        }

        // Baromètre un tour sur DIVISEUR_BARO
        if (baro_ok && (tour % DIVISEUR_BARO == 0))
        {
            uint32_t p;
            int16_t t;

            if (BMP581_LirePressionTemp(&p, &t) == HAL_OK)
            {
                m.mesure.pression = (int32_t)p;
                m.mesure.temp_centi = t;
                derniere_p = p;
                derniere_t = t;
                donnees = true;
            }
            else
            {
                err_baro++;
            }
        }

        // Envoi à T_SD
        if (donnees && TaskSD_Envoyer(&m, 0) != pdPASS)
        {
            perdues++;
        }

        // Affichage, une fois par seconde
        tour++;
        if (tour % 100 == 0)
        {
            const char *signe = (derniere_t < 0) ? "-" : "";
            unsigned t_abs = (unsigned)((derniere_t < 0) ? -derniere_t : derniere_t);

            Log_Printf("[IMU] acc=%d,%d,%d gyr=%d,%d,%d\r\n",
                       m.mesure.acc[0], m.mesure.acc[1], m.mesure.acc[2],
                       m.mesure.gyr[0], m.mesure.gyr[1], m.mesure.gyr[2]);
            Log_Printf("[BARO] P=%lu.%02lu hPa T=%s%u.%02u C\r\n",
                       (unsigned long)(derniere_p / 100), (unsigned long)(derniere_p % 100),
                       signe, t_abs / 100, t_abs % 100);
            Log_Printf("[CAPT] err imu=%lu baro=%lu perdu=%lu\r\n",
                       (unsigned long)err_imu, (unsigned long)err_baro, (unsigned long)perdues);
        }
    }
}

void TaskCapteurs_Init(void)
{
    BaseType_t ok = xTaskCreate(T_Capteurs, "capteurs", PILE_CAPTEURS, NULL, PRIO_CAPTEURS, NULL);
    configASSERT(ok == pdPASS);
}
