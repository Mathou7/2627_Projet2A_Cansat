#ifndef APP_MESSAGES_H
#define APP_MESSAGES_H

#include <stdint.h>

typedef enum { MSG_MESURE, MSG_BATTERIE, MSG_FERMER } TypeMsg_t;

typedef struct {
    TypeMsg_t type;
    uint32_t  t_ms;
    union {
        struct {
            int16_t acc[3];
            int16_t gyr[3];
            int32_t pression; // Pa
            int16_t temp_centi; // Centième de degré
        } mesure;
        struct {
            uint32_t tension_mV;
            uint32_t lignes_log_perdues;
        } batterie;
    };
} Message_t;

#endif /* APP_MESSAGES_H */
