#ifndef TASK_SD_H
#define TASK_SD_H

#include "FreeRTOS.h"
#include "app_messages.h"

void       TaskSD_Init(void);
BaseType_t TaskSD_Envoyer(const Message_t *m, TickType_t attente);

#endif /* TASK_SD_H */
