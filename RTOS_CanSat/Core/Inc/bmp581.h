#ifndef BMP581_H
#define BMP581_H

#include <stdint.h>
#include "main.h"

#define BMP581_ADR                0x46U   // SDO relié à GND
#define BMP581_CHIP_ID_ATTENDU    0x50U   // registre CHIP_ID (0x01)
#define BMP581_DELAI_PREMIERE_MS  60U     // démarrage 3 ms + une période à 20 Hz (50 ms)

// Pression en Pa, température en centièmes de °C
HAL_StatusTypeDef BMP581_LireChipId(uint8_t *chip_id);
HAL_StatusTypeDef BMP581_Configurer(void);
HAL_StatusTypeDef BMP581_VerifierConfig(void);
HAL_StatusTypeDef BMP581_LirePressionTemp(uint32_t *pression_pa, int16_t *temp_centi);

#endif /* BMP581_H */
