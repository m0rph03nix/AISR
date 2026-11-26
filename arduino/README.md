# arduino

Code embarque pour l'ESP32 TTGO T-Display V1.1.

## Sketches disponibles

| Dossier | Capteurs | Protocole | Hardware interface ROS |
|---|---|---|---|
| `sharp_sensor/` | 1 Sharp (GPIO 36) | `"0.080\n"` | `SharpHardwareInterface` |
| `sharp_multi_sensor/` | 3 Sharp (GPIO 36/33/32) | `"0.080,inf,0.062\n"` | `SharpMultiHardwareInterface` |

## Materiel

- **Microcontroleur** : TTGO T-Display V1.1 (ESP32)
- **Capteur** : Sharp GP2Y0A51SK0F (infrarouge, 2-15 cm)

## Cablage

### 1 capteur (`sharp_sensor`)

```
Sharp GP2Y0A51SK0F      TTGO T-Display V1.1
---------------------   --------------------
Vcc  (pin 1)        --> 5V
GND  (pin 2)        --> GND
Vout (pin 3)        --> GPIO 36 (SVP / ADC1_CH0)
```

### 3 capteurs (`sharp_multi_sensor`)

```
Capteur   Vcc   GND   Vout -> GPIO    ADC
--------  ----  ----  ---------------  ----------
Gauche    5V    GND   GPIO 36 (SVP)    ADC1_CH0
Droit     5V    GND   GPIO 33          ADC1_CH5
Centre    5V    GND   GPIO 32          ADC1_CH4
```

Le GP2Y0A51SK0F s'alimente entre 4,5 et 5,5 V : ne pas l'alimenter en 3,3 V.
Placer un condensateur d'au moins 10 uF entre Vcc et GND, au plus pres de chaque capteur.
La sortie typique va d'environ 0,4 V a 15 cm a environ 2 V a 2 cm. Verifier au multimetre
qu'elle reste sous 3,3 V avant de la relier a l'ESP32.

La loi distance/tension des sketchs (`CAL_K`, `CAL_P`) est une valeur de depart :
elle doit etre recalibree avec des mesures reelles en 5 V (voir le TP4).

Les GPIO 36, 33 et 32 appartiennent tous a ADC1 : pas de conflit avec le Wi-Fi.
Sur la T-Display, GPIO 34 n'est pas accessible : il mesure la tension de la batterie. GPIO 39 n'est
pas utilise : il forme une paire avec GPIO 36 (SENSOR_VP / SENSOR_VN), et la mesure d'un capteur se
retrouvait sur les deux.

## Compiler et flasher

Methode recommandee : PlatformIO, avec le fichier `sharp_multi_sensor/platformio.ini`. La procedure
complete, dans le conteneur des TP ou sur l'hote, est sur le wiki : page "Flasher l'ESP32".

```bash
cd sharp_multi_sensor
pio run -t upload
pio device monitor
```

## Configuration Arduino IDE

Avec l'IDE, installer la version 3.3.8 du support ESP32 : `TFT_eSPI` 2.5.43 ne compile pas avec les
versions 4.x.

1. Ajouter le support ESP32 dans les URLs de gestionnaire :
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
2. Installer la carte **"ESP32 Arduino > TTGO T1"** (support ESP32 en version 3.3.8)
3. Installer la bibliotheque **TFT_eSPI** (Bodmer)
4. Dans `Bibliotheques/TFT_eSPI/User_Setup_Select.h`, activer la ligne
   `#include <User_Setups/Setup25_TTGO_T_Display.h>`.
5. Selectionner le port serie et flasher le sketch voulu.

## Protocoles serie

### 1 capteur — `sharp_sensor`

Une valeur par ligne, 50 Hz, 115200 bauds :

```
0.080
0.082
inf
```

### 3 capteurs — `sharp_multi_sensor`

Trois valeurs separees par virgules (CSV), meme cadence :

```
0.080,0.105,0.062
0.081,inf,0.063
```

Ordre : gauche, droit, centre. Unite : metres (float ASCII, 3 decimales).

Valeurs speciales, selon la convention de `sensor_msgs/Range` (REP 117) :

| Valeur | Sens |
|---|---|
| `inf` | Rien dans la portee (au-dela de 15 cm) |
| `nan` | Pas de signal : capteur debranche ou non alimente |

Sous 2 cm, la tension du Sharp redescend : le capteur ne peut pas signaler "trop pres", et la
valeur envoyee est fausse.
