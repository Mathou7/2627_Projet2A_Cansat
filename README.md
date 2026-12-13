# 2627_Projet2A_Cansat

Projet Cansat de 2A

## Partie Hardware

### Vue 3D PCB

<img width="1404" height="750" alt="Kicad Cansat" src="https://github.com/user-attachments/assets/86d3e084-7562-488a-bf45-d13ab9730cde" />
<img width="1404" height="750" alt="Kicad Cansat Back" src="https://github.com/user-attachments/assets/2f273063-0bc7-4840-af53-d6fc44783677" />


## Partie Info

### Tableau Récapitulatif des connexions entre composants

| Broche STM32 | Signal | Élément / Périphérique | Protocole / Rôle | Adresse I2C |
| --- | --- | --- | --- | --- |
| **PA0** | `PWM` | Connecteur Moteur | Sortie PWM (+5V) | — |
| **PA1** | `MesBat` | Mesure Batterie (Pont diviseur) | Entrée analogique (ADC) | — |
| **PA2** / **PA3** | `VCP_RX` / `VCP_TX` | ST-LINK / Liaison série (Virtual COM) | UART | — |
| **PA4** | `INT_IMU` | Centrale Inertielle **BNO055** | Interruption matérielle | **`0x29`** (ou `0x28`) |
| **PA5** | `INT_BARO` | Capteur de pression **BMP581** | Interruption matérielle | **`0x46`** (ou `0x47`) |
| **PB0** | `CS_SD` | Port MicroSD (Chip Select) | GPIO / SPI | — |
| **PB3** | `SPI_SCK` | Port MicroSD (Horloge SPI) | SPI (Horloge) | — |
| **PB4** | `MISO` | Port MicroSD (Master In Slave Out) | SPI | — |
| **PB5** | `MOSI` | Port MicroSD (Master Out Slave In) | SPI | — |
| **PA9** | `SCL` | Bus I2C Commun (**BNO055** & **BMP581**) | I2C (Horloge avec pull-up) | Partagé |
| **PA8** | `SDA` | Bus I2C Commun (**BNO055** & **BMP581**) | I2C (Données avec pull-up) | Partagé |
| **PG10** | `NRST` | Bouton de Reset / Réinitialisation | Reset matériel | — |
| **PA13** / **PA14** | `SWDIO` / `SWCLK` | Connecteur ST-LINK (Debug / Programmation) | SWD | — |

## Tableau Récapitulatif du RTOS

| Tâche FreeRTOS | Rôle | Périodicité / Déclenchement | Priorité | Taille de Pile |
| --- | --- | --- | --- | --- |
| **`SensorTask`** | Acquisition I2C de la centrale BNO055 et du baromètre BMP581 | Périodique rigoureuse (ex: **20 ms / 50 Hz**) | **Haute** (ou *Normal* haute) | 512 mots (*words*) |
| **`LoggingTask`** | Enregistrement des données sur la carte MicroSD via le bus SPI | Sur événement (bloquée en attente via une Queue) | **Basse** (*Below Normal*) | 512 mots (*words*) |
| **`ControlTask`** | Surveillance de la tension batterie (ADC) et gestion de la PWM moteur | Périodique (ex: **100 ms / 10 Hz**) | **Normale** (*Normal*) | 512 mots (*words*) |

## Pinout STM32G431KBT6

<img width="471" height="438" alt="image" src="https://github.com/user-attachments/assets/b827d19e-fbf3-4b9a-b1de-5d058783cfbd" />

## Partie mécanique
 
### 1. Objectif et contraintes
 
Concevoir l'ossature interne imprimable en 3D du CanSat, au gabarit d'une canette de 33 cl.

Les pièces sont générées sur Onshape

### 2. Historique de conception
 
| Étape | Travail réalisé | Décision |
|---|---|---|
| 1 | Tube cylindrique de Ø66 mm, paroi de 1,5 mm, deux bouchons, trois plateaux sur quatre tiges M3 | |
| 2 | Nid d'abeille découpé dans la paroi du tube cylindrique (144 hexagones, 8 rangées) | Validé comme principe : côtés verticaux pour créer des piliers |
| 3 | **Passage à une section hexagonale** (Ø64 mm sommet à sommet), faces planes, bouchons et plateaux hexagonaux | Faces droites : plus simple à imprimer et à modifier |
| 4 | Respect de la fiche de conception : hexagones de 10,2 mm (plat à plat), nervures de 1,8 mm, anneaux pleins de 10 mm en haut et en bas, rails intérieurs | Motif calculé pour remplir exactement la hauteur utile (9 rangées) |
| 5 | Plateforme unique à z = 40 mm avec trou central de Ø5 mm, bouchon haut sans fentes | Sépare le système de largage (en bas) du reste |
| 6 | Suppression du nid d'abeille (grandes ouvertures rectangulaires entre les arêtes), des tiges M3 et de tous les petits trous de vis | Structure simplifiée ; bouchons et plateforme collés |
| 7 | Triangles de coin à 120° épousant exactement les faces, avec empreintes correspondantes sur les bouchons et la plateforme | Mise en place sans rotation possible |
| 8 | **Reprise du modèle `assemblage_hexagone_v3.stl`** (relevé des cotes dans le maillage) : correction des 4 triangles de coin, dont l'angle était de 139° au lieu de 120° | v4 |
| 9 | Triangles ramenés à 4 mm de côté (largeur du pilier, ils ne dépassent plus sur les faces ouvertes), deux triangles opposés raccourcis de 36 mm en partant du bas | v5 |
| 10 | Abandon de la forme hexagonale pour une **Structure interne cylindrique** de Ø55 mm (version en cours) | v1 cylindre |

### 4. Version cylindrique (v1 Prototype, en cours)
 
| Élément | Valeur |
|---|---|
| Diamètre extérieur / intérieur | 55 mm / 49 mm (paroi de 3 mm) |
| Hauteur | 138 mm |
| Fond | plein, 4 mm (z = 0 → 4) |
| Dessus | ouvert |
| Fente | 1/3 du périmètre (120°) retiré sur toute la hauteur, au-dessus du fond |
| Cales | 3 cales courbes de 40 mm de haut (z = 4 → 44), 1,5 mm d'épaisseur, 10 mm de large, collées contre la paroi intérieure et épousant sa courbure : une contre chaque bord de la fente, une à l'opposé |
| Volume | environ 33 cl |

<img width="389" height="767" alt="screen_cansat1" src="https://github.com/user-attachments/assets/2f08320c-c157-41e9-b2bf-45535806b9e2" />
