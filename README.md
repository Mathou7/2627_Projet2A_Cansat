# 2627_Projet2A_Cansat

Projet Cansat de 2A

## Partie électronique
 
### Vue d'ensemble
 
Carte unique de **39,8 × 48,3 mm**, **6 couches**, épaisseur 1,6 mm, conçue sous KiCad (version V1.1). Elle regroupe l'alimentation, le microcontrôleur, les capteurs de la mission, l'enregistrement des données et la commande de l'actionneur de largage.

<img width="628" height="527" alt="Capture d&#39;écran 2026-12-14 195332" src="https://github.com/user-attachments/assets/60f5506f-b162-4a88-8fa8-e85fd58b7b35" />

<img width="1404" height="750" alt="700071980-86d3e084-7562-488a-bf45-d13ab9730cde" src="https://github.com/user-attachments/assets/d33c0e80-db69-4488-83c8-333b4ca20ad5" />

<img width="1404" height="750" alt="700072088-2f273063-0bc7-4840-af53-d6fc44783677" src="https://github.com/user-attachments/assets/43a513ff-f67d-4381-a0c7-e417eb3c5946" />
 
### Composants principaux
 
| Repère | Composant | Rôle |
| --- | --- | --- |
| U6 | STM32G431KBT6 (LQFP32) | Microcontrôleur : 170 MHz max, 128 Ko de Flash, 32 Ko de RAM |
| U2 | BNO055 | Centrale inertielle 9 axes (accéléromètre, gyroscope, magnétomètre) |
| U4 | BMP581 | Baromètre haute précision (pression et température) |
| J6 | Hirose DM3AT | Lecteur microSD avec détection de carte |
| U5 | TPS54233 + D1 (B230A) + L2 (10 µH) | Régulateur à découpage alimenté par la batterie |
| U3 | AZ1117-3.3 | Régulateur linéaire 3,3 V (prévu en option, non monté) |
| Y3 | Quartz | Horloge externe du STM32 (non utilisée : le STM32 tourne sur l'oscillateur interne) |
| D2 à D4 | LED | Témoins (alimentation, signe de vie) |
| Y2 | Quartz 32,768 kHz | Horloge du BNO055 (pour le mode fusion) |
| J3 | STDC14 | Programmation (SWD) et liaison série de debug |
| TP1 à TP8 | Points de test | Mesure des bus I2C et SPI à l'oscilloscope ou à l'analyseur logique |
 
### Mesure de la batterie
 
La tension batterie est mesurée par l'ADC du STM32 à travers un pont diviseur **R12 = 100 kΩ / R13 = 47 kΩ**, filtré par **C23 = 100 nF**.
 
```
V_PA1 = V_BAT × R13 / (R12 + R13) = V_BAT × 47 / 147
```
 
Batterie pleine : 8,4 × 47 / 147 ≈ **2,69 V** sur PA1, sous la limite de 3,3 V de l'ADC.
 
Côté firmware, la tension est reconstruite à partir de la valeur brute **N** de l'ADC (12 bits, référence 3,3 V) :
 
```
V_BAT (mV) = N × 3300 / 4095 × 147 / 47
```
 
### Brochage du STM32G431KBT6
 
| Broche | Label | Élément | Rôle | Adresse I2C |
| --- | --- | --- | --- | --- |
| **PA0** | `PWM` | Servo de largage | TIM2_CH1, PWM 50 Hz | - |
| **PA1** | `MesBat` | Pont diviseur batterie | ADC1_IN2 | - |
| **PA2** / **PA3** | `VCP_RX` / `VCP_TX` | ST-LINK (port COM virtuel) | USART2, 115 200 bauds | - |
| **PA4** | `INT_IMU` | BNO055 | Interruption (non utilisée) | **`0x28`** |
| **PA5** | `INT_BARO` | BMP581 | Interruption (non utilisée) | **`0x46`** |
| **PA6** | `LED` | LED | Signe de vie | - |
| **PA8** / **PA9** | `SDA` / `SCL` | Bus I2C2 commun (BNO055, BMP581) | I2C, pull-up 4,7 kΩ | - |
| **PB0** | `CS_SD` | microSD | Chip select | - |
| **PB3** / **PB4** / **PB5** | `SPI_SCK` / `MISO` / `MOSI` | microSD | SPI3 | - |
| **PB6** | `BTN` | Bouton (non monté) | Entrée | - |
| **PB7** | `SD_DET` | microSD | Détection de carte | - |
| **PB8** | `BOOT0` | - | Sélection du mode de démarrage | - |
| **PG10** | `NRST` | ST-LINK, bouton (non monté) | Reset | - |
| **PA13** / **PA14** | `SWDIO` / `SWCLK` | ST-LINK | Programmation et debug (SWD) | - |
 
Adresses I2C vérifiées sur la carte (BNO055 en `0x28` (COM3 à la masse), BMP581 en `0x46` (SDO à la masse))

<img width="471" height="438" alt="Synoptique de la carte" src="https://github.com/user-attachments/assets/b827d19e-fbf3-4b9a-b1de-5d058783cfbd" />
 
### Fabrication et état de la carte
 
| Date | Étape |
| --- | --- |
| 22/09 → 28/09 | Choix des composants |
| 29/09 → 19/10 | Schéma électrique |
| 20/10 → 28/10 | Routage (6 couches) |
| 29/10 → 08/12 | Commande, fabrication et assemblage chez JLCPCB (composants CMS posés par le fabricant) |
| 08/12 → 11/12 | Soudure des connecteurs, correction de 2-3 petits défauts |
| 11/12 | Premier test complet réussi (alimentation, microcontrôleur, capteurs, liaison série) |
 
### Points connus de la V1.1
 
| Point | Conséquence | Solution |
| --- | --- | --- |
| VCP_TX / VCP_RX croisés vers le connecteur ST-LINK | Pas de liaison série telle quelle | Contourné par logiciel (« TX/RX swap » de l'USART2) ; à corriger sur la V2 |
 
---
 
## Partie informatique
 
### Environnement
 
- **IDE** : STM32CubeIDE (projet `RTOS_CanSat/`, configuration dans `RTOS_CanSat.ioc`)
- **Système temps réel** : FreeRTOS (interface CMSIS-RTOS v2 générée par CubeMX, tâches écrites avec l'API native)
- **Bibliothèque matérielle** : HAL STM32G4
- **Horloge** : 16 MHz (oscillateur interne), tick FreeRTOS à 1 ms
- **Outil PC** : script Python de tracé des données en temps réel (`courbes_cansat.py`)
 
### Architecture logicielle
 
Chaque tâche passe l'essentiel de son temps en attente, et ne se réveille que pour un délai ou un message. Chaque ressource (bus I2C, liaison série, carte SD) est gérée par **une seule tâche**, et les tâches communiquent par des **files de messages** : aucun mutex n'est nécessaire.
 
<img width="3200" height="1800" alt="schema_taches_rtos_sans_fond" src="https://github.com/user-attachments/assets/6a490fbc-803e-496a-9153-5e46470c8d7d" />
 
### Tâches FreeRTOS
 
| Tâche | Rôle | Déclenchement | Priorité | Pile |
| --- | --- | --- | --- | --- |
| Timer service (FreeRTOS) | Exécute le callback de largage | Échéance du minuteur | 40 | statique |
| **T_Capteurs** | Lit le BNO055 (chaque tour) et le BMP581 (1 tour sur 5), envoie les mesures | Périodique, **10 ms (100 Hz)** | 32 | 512 mots |
| **T_Batterie** | Mesure la tension batterie (ADC), l'envoie à T_SD | Périodique, **1 s** | 24 | 512 mots |
| **T_SD** | Reçoit les mesures (enregistrement microSD à venir) | Message dans la file de mesures | 16 | 512 mots |
| **T_Log** | Seule tâche à écrire sur l'UART | Ligne dans la file d'affichage | 12 | 256 mots |
| HeartbeatTask | Fait clignoter la LED, affiche un compteur | Périodique, **500 ms** | 8 | 512 mots |
 
### Organisation du code (`RTOS_CanSat/Core`)
 
| Fichier | Contenu |
| --- | --- |
| `app_config.h` | Tous les réglages : périodes, priorités, piles, constantes matérielles |
| `app_messages.h` | Format `Message_t` échangé entre les tâches (mesure, batterie, ordre de fermeture) |
| `main.c` | Initialisation, création des tâches, tâche de signe de vie |
| `task_capteurs.c` | Acquisition à 100 Hz et affichage des mesures |
| `task_batterie.c` | Mesure de la batterie |
| `task_sd.c` | File de mesures et tâche d'enregistrement |
| `task_log.c` | File d'affichage, `Log_Printf()` et tâche gardienne de l'UART |
| `moteur.c` | PWM du servo et minuteur de largage |
| `bno055.c` / `bmp581.c` | Drivers des capteurs (sans FreeRTOS) |
 
### Capteurs
 
| Capteur | Mode | Fréquence | Données | Conversion |
| --- | --- | --- | --- | --- |
| BNO055 | AMG (sans fusion) | 100 Hz | Accélération et vitesse angulaire sur 3 axes | a = N / 100 (m/s²)<br>ω = N / 16 (°/s) |
| BMP581 | Normal, suréchantillonnage ×16 | 20 Hz | Pression et température | P = N / 64 (Pa)<br>T = N / 65536 (°C) |
 
**N** désigne la valeur brute lue dans les registres (entier signé sur 16 bits pour le BNO055, sur 24 bits pour le BMP581)
 
### Affichage série
 
La carte envoie des lignes lisibles à 115200 bauds
 
```
[IMU] acc=31,-65,939 gyr=-1,0,2
[BARO] P=1012.97 hPa T=26.26 C
[CAPT] err imu=0 baro=0 perdu=0
[SD] t=66000 ms, bat=6793 mV (mes=6528, bat=66)
```
 
La fréquence des lignes `[IMU]` et `[BARO]` se règle avec `PERIODE_AFFICHAGE_MS` dans `app_config.h` (**50 ms** pour tracer des courbes, **1000 ms** pour lire à l'œil)
 
### Tracé en temps réel
 
Le script trace l'accélération, la vitesse angulaire, l'altitude relative et la température sur les 10 dernières secondes. L'altitude est calculée par la formule barométrique, avec **P0** la pression mesurée au démarrage
 
```
h = 44330 × (1 - (P / P0)^(1 / 5,255))
```
 
Fermer PuTTY avant de lancer le script, un seul programme peut ouvrir le port COM à la fois.
 
### Premier test sur carte (11/12)
 
| Mesure | Résultat |
| --- | --- |
| Cadence d'acquisition | 100 mesures/s, 0 perdue |
| Erreurs de communication I2C | 0 |
| Accélération, carte à plat | 9,4 m/s² |
| Pression / température | 1013 hPa / 26 °C |
 
### Avancement
 
| Étape | État |
| --- | --- |
| Signe de vie, liaison série, servo de largage | Fait |
| Mesure batterie, file de messages | Fait |
| Acquisition BNO055 et BMP581 | Fait, testé sur carte |
| Enregistrement sur microSD (FatFS) | À faire |
| Détection du largage (chute libre) et sortie de l'astronaute à t = 3 s | À faire |
| Fermeture propre du fichier sur batterie faible | À faire |
 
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
