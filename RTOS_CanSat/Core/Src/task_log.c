#include "main.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "app_config.h"
#include "task_log.h"

extern UART_HandleTypeDef huart2;

static QueueHandle_t qLog;
static volatile uint32_t lignes_perdues = 0;

// Appelée par n'importe quelle tâche pour Print
void Log_Printf(const char *format, ...)
{
    char ligne[LOG_TAILLE_LIGNE];
    va_list args;

    va_start(args, format);
    vsnprintf(ligne, sizeof(ligne), format, args);
    va_end(args);

    if (xQueueSend(qLog, ligne, 0) != pdPASS)
    {
        taskENTER_CRITICAL();
        lignes_perdues++;
        taskEXIT_CRITICAL();
    }
}

uint32_t Log_LignesPerdues(void)
{
    return lignes_perdues;
}

// Seule tâche autorisée à toucher l'UART
static void T_Log(void *argument)
{
    (void)argument;
    char ligne[LOG_TAILLE_LIGNE];

    for (;;)
    {
        xQueueReceive(qLog, ligne, portMAX_DELAY);
        HAL_UART_Transmit(&huart2, (uint8_t *)ligne, strlen(ligne), HAL_MAX_DELAY);
    }
}

void TaskLog_Init(void)
{
    qLog = xQueueCreate(LOG_NB_LIGNES, LOG_TAILLE_LIGNE);
    configASSERT(qLog != NULL);

    BaseType_t ok = xTaskCreate(T_Log, "log", PILE_LOG, NULL, PRIO_LOG, NULL);
    configASSERT(ok == pdPASS);
}
