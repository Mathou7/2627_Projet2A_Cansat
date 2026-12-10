#include "bno055.h"

extern I2C_HandleTypeDef hi2c2;

#define REG_CHIP_ID         0x00U
#define REG_ACC_DATA_X_LSB  0x08U    // début des données (accéléro, puis magnéto, puis gyro)
#define REG_OPR_MODE        0x3DU
#define MODE_AMG            0x07U
#define I2C_TIMEOUT_MS      10U

// Lit n octets dans le BNO055, à partir du registre reg, et les range dans buf
static HAL_StatusTypeDef LireRegistres(uint8_t reg, uint8_t *buf, uint16_t n)
{
    return HAL_I2C_Mem_Read(&hi2c2, (uint16_t)(BNO055_ADR << 1), reg, I2C_MEMADD_SIZE_8BIT, buf, n, I2C_TIMEOUT_MS);
}

// Écrit l'octet valeur dans le registre reg
static HAL_StatusTypeDef EcrireRegistre(uint8_t reg, uint8_t valeur)
{
    return HAL_I2C_Mem_Write(&hi2c2, (uint16_t)(BNO055_ADR << 1), reg, I2C_MEMADD_SIZE_8BIT, &valeur, 1, I2C_TIMEOUT_MS);
}

// Lit le ChipID
HAL_StatusTypeDef BNO055_LireChipId(uint8_t *chip_id)
{
    return LireRegistres(REG_CHIP_ID, chip_id, 1);
}

// Passe en mode AMG (attendre BNO055_DELAI_MODE_MS avant la première lecture)
HAL_StatusTypeDef BNO055_PasserEnAMG(void)
{
    return EcrireRegistre(REG_OPR_MODE, MODE_AMG);
}

// Lit accéléro + gyro en une seule transaction (18 octets, magnéto ignoré)
HAL_StatusTypeDef BNO055_LireAccGyr(int16_t acc[3], int16_t gyr[3])
{
    uint8_t buf[18];
    HAL_StatusTypeDef st = LireRegistres(REG_ACC_DATA_X_LSB, buf, sizeof(buf));

    if (st != HAL_OK)
    {
        return st;
    }

    for (int i = 0; i < 3; i++)
    {
        acc[i] = (int16_t)((buf[2 * i + 1] << 8) | buf[2 * i]);              // octets 0 à 5
        gyr[i] = (int16_t)((buf[12 + 2 * i + 1] << 8) | buf[12 + 2 * i]);    // octets 12 à 17
    }
    return HAL_OK;
}
