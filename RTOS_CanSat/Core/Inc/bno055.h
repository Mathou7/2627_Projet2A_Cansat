#ifndef BNO055_H
#define BNO055_H

#include <stdint.h>
#include "main.h"

#define BNO055_ADR               0x28U   // COM3 relié à GND
#define BNO055_CHIP_ID_ATTENDU   0xA0U   // registre CHIP_ID (0x00)
#define BNO055_DELAI_BOOT_MS     650U    // délai après mise sous tension
#define BNO055_DELAI_MODE_MS     7U      // délai CONFIGMODE -> autre mode

// Accéléro 1 m/s² = 100 LSB, gyro 1 °/s = 16 LSB
HAL_StatusTypeDef BNO055_LireChipId(uint8_t *chip_id);
HAL_StatusTypeDef BNO055_PasserEnAMG(void);
HAL_StatusTypeDef BNO055_LireAccGyr(int16_t acc[3], int16_t gyr[3]);

#endif /* BNO055_H */
