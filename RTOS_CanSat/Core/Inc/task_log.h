#ifndef TASK_LOG_H
#define TASK_LOG_H

#include <stdint.h>

void     TaskLog_Init(void);
void     Log_Printf(const char *format, ...);
uint32_t Log_LignesPerdues(void);

#endif /* TASK_LOG_H */
