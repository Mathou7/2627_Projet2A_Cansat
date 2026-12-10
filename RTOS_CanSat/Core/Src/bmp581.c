#include "bmp581.h"

extern I2C_HandleTypeDef hi2c2;

#define REG_CHIP_ID          0x01U
#define REG_TEMP_DATA_XLSB   0x1DU    // début des données
#define REG_OSR_CONFIG       0x36U
#define REG_ODR_CONFIG       0x37U
#define REG_OSR_EFF          0x38U
#define OSR_CONFIG_VAL       0x60U    // pression activée, OSR pression x16, OSR température x1
#define ODR_CONFIG_VAL       0xD5U    // deep standby désactivé, 20 Hz, mode normal
#define ODR_EST_VALIDE       0x80U    // bit 7 de OSR_EFF
#define I2C_TIMEOUT_MS       10U

// Lit n octets dans le BMP581, à partir du registre reg, et les range dans buf
static HAL_StatusTypeDef LireRegistres(uint8_t reg, uint8_t *buf, uint16_t n)
{
    return HAL_I2C_Mem_Read(&hi2c2, (uint16_t)(BMP581_ADR << 1), reg, I2C_MEMADD_SIZE_8BIT, buf, n, I2C_TIMEOUT_MS);
}

// Écrit l'octet valeur dans le registre reg
static HAL_StatusTypeDef EcrireRegistre(uint8_t reg, uint8_t valeur)
{
    return HAL_I2C_Mem_Write(&hi2c2, (uint16_t)(BMP581_ADR << 1), reg, I2C_MEMADD_SIZE_8BIT, &valeur, 1, I2C_TIMEOUT_MS);
}

// Lit le ChipID
HAL_StatusTypeDef BMP581_LireChipId(uint8_t *chip_id)
{
    return LireRegistres(REG_CHIP_ID, chip_id, 1);
}

// Configure le suréchantillonnage, puis passe en mode normal à 20 Hz
HAL_StatusTypeDef BMP581_Configurer(void)
{
    HAL_StatusTypeDef st = EcrireRegistre(REG_OSR_CONFIG, OSR_CONFIG_VAL);

    if (st != HAL_OK)
    {
        return st;
    }
    return EcrireRegistre(REG_ODR_CONFIG, ODR_CONFIG_VAL);
}

// Vérifie que le capteur accepte la combinaison suréchantillonnage / fréquence
HAL_StatusTypeDef BMP581_VerifierConfig(void)
{
    uint8_t eff = 0;
    HAL_StatusTypeDef st = LireRegistres(REG_OSR_EFF, &eff, 1);

    if (st != HAL_OK)
    {
        return st;
    }
    return (eff & ODR_EST_VALIDE) ? HAL_OK : HAL_ERROR;
}

// Lit la dernière mesure (6 octets avec température puis pression)
HAL_StatusTypeDef BMP581_LirePressionTemp(uint32_t *pression_pa, int16_t *temp_centi)
{
    uint8_t buf[6];
    HAL_StatusTypeDef st = LireRegistres(REG_TEMP_DATA_XLSB, buf, sizeof(buf));

    if (st != HAL_OK)
    {
        return st;
    }

    // Température avec 24 bits signés, en 1/65536 °C
    int32_t t = (int32_t)(((uint32_t)buf[2] << 16) | ((uint32_t)buf[1] << 8) | buf[0]);
    if (t & 0x800000)
    {
        t -= 0x1000000;                       // valeur négative sur 24 bits
    }
    *temp_centi = (int16_t)((t * 100) / 65536);

    // Pression avec 24 bits non signés, en 1/64 Pa
    uint32_t p = ((uint32_t)buf[5] << 16) | ((uint32_t)buf[4] << 8) | buf[3];
    *pression_pa = p >> 6;                    // division par 64

    return HAL_OK;
}
