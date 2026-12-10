#ifndef APP_CONFIG_H
#define APP_CONFIG_H

//Servo d'éjection (TIM2_CH1, PA0)
// TIM2 (PSC = 15 -> tick de 1 µs à 16 MHz , ARR = 19999 -> période 20 ms)
// Si l'horloge système change, recalculer PSC.
#define SERVO_VERROU_US      1000U    // position verrouillée
#define SERVO_LIBERE_US      2000U    // position libérée
#define DELAI_EJECTION_MS    30000U   // délai entre la mise sous tension et l'éjection

// Mesure batterie (ADC1_IN2, PA1)
// Pont diviseur (R13/(R13+R12))
// LiPo 2S : 8,4 V chargée -> 2,69 V sur PA1 (brut ≈ 3333).
#define BAT_R_HAUT_KOHM      100U     // R12
#define BAT_R_BAS_KOHM       47U      // R13
#define VREF_MV              3300U    // tension de référence de l'ADC
#define ADC_MAX              4095U    // ADC sur 12 bits
#define PERIODE_BATTERIE_MS  1000U

// Capteurs (I2C2, BNO055)
#define PERIODE_CAPTEURS_MS  10U      // 100 Hz
#define DIVISEUR_BARO        5U       // baro lu 1 tour sur 5 (20 Hz)

// Log (tâche gardienne de l'UART)
#define LOG_TAILLE_LIGNE     64U      // caractères par ligne
#define LOG_NB_LIGNES        10U      // capacité de la queue

// Carte SD
#define SD_NB_MESSAGES       50U      // 500 ms de mesures à 100 Hz

// Priorités des tâches
#define PRIO_CAPTEURS        32U
#define PRIO_BATTERIE        24U
#define PRIO_SD              16U
#define PRIO_LOG             12U

// Piles des tâches (en mots de 32 bits)
#define PILE_CAPTEURS        512U
#define PILE_BATTERIE        512U
#define PILE_SD              512U
#define PILE_LOG             256U

#endif
