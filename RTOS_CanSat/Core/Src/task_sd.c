#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "app_config.h"
#include "app_messages.h"
#include "task_log.h"
#include "task_sd.h"

static QueueHandle_t qMessages;

// Point d'entrée unique pour ceux qui envoient
BaseType_t TaskSD_Envoyer(const Message_t *m, TickType_t attente)
{
    return xQueueSend(qMessages, m, attente);
}

// Version pas encore aboutie (print ou lieu d'enregistrer sur la carte SD)
static void T_SD(void *argument)
{
    (void)argument;
    Message_t m;
    uint32_t nb_mesures = 0;
    uint32_t nb_batterie = 0;

    for (;;)
    {
        xQueueReceive(qMessages, &m, portMAX_DELAY);

        switch (m.type)
        {
        case MSG_MESURE:
            nb_mesures++;
            break;

        case MSG_BATTERIE:
            nb_batterie++;
            Log_Printf("[SD] t=%lu ms, bat=%lu mV (mes=%lu, bat=%lu)\r\n", (unsigned long)m.t_ms, (unsigned long)m.batterie.tension_mV, (unsigned long)nb_mesures, (unsigned long)nb_batterie);
            break;

        case MSG_FERMER:
            Log_Printf("[SD] ordre de fermeture recu\r\n");
            break;
        }
    }
}

void TaskSD_Init(void)
{
    qMessages = xQueueCreate(SD_NB_MESSAGES, sizeof(Message_t));
    configASSERT(qMessages != NULL);

    BaseType_t ok = xTaskCreate(T_SD, "sd", PILE_SD, NULL, PRIO_SD, NULL);
    configASSERT(ok == pdPASS);
}
