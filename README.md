# OnStepX Telescope Controller

## What is OnStepX?
OnStepX is the advanced version of the OnStep computerized telescope controller with support for interfacing with/controlling a variety of motor drivers (and so motors) including Step/Dir, ODrive, and Servo (a combination of encoder and DC motor or Stepper motor) types.

It supports:
* Telescope Mount control (Alt/Azm and Equatorial GEM/Fork.) Optional support for Eq mounts with Tangent Arm Declination. Usually the Goto capability is enabled, but that's optional as well for those who just want basic mount control.
* Telescope Rotator control (including Alt/Azm de-rotation.)
* Telescope Focuser control (up to 6 focusers so it can handle collimation as well as focusing.)
* Telescope Accessory control (combination of up to 8 dew-heaters, switches, analog PWM.)

## Features
OnStepX supports a wide variety of connection options. Several serial "command channels" can be utilized. One of the these is normally devoted to a USB connection and for the other(s) choose from the following:

* Bluetooth
* ESP8266 WiFi
* Arduino M0/Ethernet Shield
* Even another USB port or RS232 serial isn't very difficult to add.

In the case of running OnStepX on an ESP32 it can provide its own Bluetooth or WiFi IP command channels without additional hardware by simply activating the feature in OnStepX.

Other software in the OnStep ecosystem include:
* an [ASCOM](http://ascom-standards.org/) driver (with IP and Serial support),
* an Android App useable over WiFi or Bluetooth equipped Phones/Tablets,
* a "built-in" website (on the Ethernet and/or WiFi device),
* a full planetarium program that controls all features ([Sky Planetarium](http://stellarjourney.com/index.php?r=site/software_sky)).

OnStep is compatible with the LX200 protocol. This means it can be controlled from other planetarium software, like: Sky Safari, CdC (even without ASCOM), Stellarium, etc.

There are also [INDI](http://www.indilib.org/about.html) drivers so it can be used from Linux, with CdC or KStars.

## Documentation
Detailed documentation, including the full set of features, detailed designs for PCBs, instructions on how to build a controller, how to configure the firmware for your particular mount, can all be found the [OnStep Group Wiki](https://groups.io/g/onstep/wiki/home).

## Change Log
All the changes are tracking in git, and a detailed list can be accessed using the following git command:
```bash
git log --date=short --pretty=format:"%h %ad %<(20)%an %<(150,trunc)%s"
```

## Support
Questions and discussion should be on the mailing list (also accessible via the web) at the [OnStep Group](https://groups.io/g/onstep/).

## License
OnStep is open source free software, licensed under the GPL.
See [LICENSE.txt](./LICENSE.txt) file.

## Author
[Howard Dutton](http://www.stellarjourney.com)

---

# OnStep Motorizzazione EQ-1 - Hardware & Assembly

## 🎯 Obiettivo
Motorizzare montatura equatoriale EQ-1 esistente con controller OnStep Teensy 4.1 per tracking e GoTo.

### Setup:
* **Montatura:** EQ-1 (worm gear ~90:1)
* **Controller:** Teensy 4.1
* **Motori:** 2× NEMA 17
* **Driver:** 2× TMC2209

## 🛒 Bill of Materials - SOLO Hardware Necessario

### 1. Controller & Driver
| Componente | Specifiche Esatte | Qty | Prezzo | Link/Codice |
|------------|-------------------|-----|--------|-------------|
| Teensy 4.1 | ARM Cortex-M7 600MHz, 8MB Flash | 1 | 30€ | PJRC.com (DEV-16771) |
| TMC2209 V3.0 | StepStick, 2A, UART, dissipatore incluso | 2 | 12€ | AliExpress "TMC2209 V3.0 StepStick" |
| DS3231 RTC Module | AT24C32 I2C, CR2032 inclusa | 1 | 3€ | AliExpress "DS3231 precision RTC" |
| ESP8266 ESP-01S | 1MB Flash, WiFi 802.11b/g/n | 1 | 4€ | AliExpress "ESP-01S 1MB" |
| LM2596 Buck Converter | 12V→5V, 3A, con potenziometro | 1 | 2€ | AliExpress "LM2596 DC-DC step down" |
| **Subtotale** | | | **63€** | |

### 2. Motori
| Componente | Specifiche Esatte | Qty | Prezzo | Link/Codice |
|------------|-------------------|-----|--------|-------------|
| NEMA 17 Stepper 0.9° | 17HS19-0906S, 400 step/rev, 48mm, 0.9A, 44 Ncm | 2 | 15€ | Stepperonline (17HS19-0906S) |
| **Subtotale** | | | **30€** | |

### 3. Trasmissione Meccanica
| Componente | Specifiche Esatte | Qty | Prezzo | Note |
|------------|-------------------|-----|--------|------|
| Puleggia GT2 20 denti | Bore 5mm, larghezza 6mm, alluminio | 2 | 3€ | Per albero motore NEMA 17 |
| Puleggia GT2 60 denti | Bore 8mm (o adattabile), larghezza 6mm | 2 | 5€ | Per asse montatura EQ-1 |
| Cinghia GT2 closed loop | 200mm circonferenza, larghezza 6mm | 2 | 4€ | Misura dopo montaggio pulegge |
| Set screw M3×3mm | Grani per bloccare pulegge motore | 4 | 1€ | Acciaio, testa esagonale |
| **Subtotale** | | | **26€** | |

> **Note cinghie:** Misura distanza pulegge dopo montaggio, ordina lunghezza corretta (disponibili 150mm, 200mm, 250mm, 300mm)

### 4. Alimentazione
| Componente | Specifiche Esatte | Qty | Prezzo | Note |
|------------|-------------------|-----|--------|------|
| Power Supply 12V 5A | Switching, 60W, jack DC 5.5×2.1mm | 1 | 18€ | Mean Well RS-50-12 o compatibile |
| Jack DC barrel | 5.5×2.1mm, PCB mount o con cavi | 1 | 2€ | Per connessione power supply |
| **Subtotale** | | | **20€** | |

### 5. Componenti Passivi
| Componente | Specifiche | Qty | Prezzo |
|------------|------------|-----|--------|
| Condensatori elettrolitici 100µF 25V | Radial | 2 | 1€ |
| Condensatori ceramici 0.1µF 50V | Multilayer | 5 | 1€ |
| Resistenze 220Ω 1/4W | Carbon film | 3 | 0.50€ |
| LED 5mm rosso | 2V, 20mA | 1 | 0.30€ |
| **Subtotale** | | | **3€** |

### 6. Connessioni & Cablaggio
| Componente | Specifiche | Qty | Prezzo |
|------------|------------|-----|--------|
| Breadboard 830 punti | Trasparente, 2 bus alimentazione | 1 | 5€ |
| Jumper wires M-F 20cm | Dupont, 40 pezzi assortiti | 1 set | 3€ |
| Jumper wires M-M 10cm | Dupont, 40 pezzi | 1 set | 3€ |
| Cavo 4 core 22AWG | Schermato o twisted pair | 3m | 6€ |
| Header pins 2.54mm | Maschio singolo, 40 pin | 2 strip | 2€ |
| **Subtotale** | | | **19€** |

### 7. Fissaggi Meccanici
| Componente | Specifiche | Qty | Prezzo |
|------------|------------|-----|--------|
| Viti M3 assortite | 10mm, 16mm, 20mm + dadi + rondelle | 1 set | 5€ |
| Viti M4×12mm | Con dadi e rondelle | 8 | 3€ |
| Bracket alluminio 90° | 40×40mm, 2mm spessore | 2 | 4€ |
| Fascette nylon 200mm | Nere, larghezza 3.6mm | 10 | 2€ |
| **Subtotale** | | | **14€** |

### 8. Enclosure (Opzionale)
| Componente | Specifiche | Qty | Prezzo |
|------------|------------|-----|--------|
| Box plastico IP54 | 150×100×70mm, ABS, con guarnizione | 1 | 12€ |
| Passacavi PG7 | Per cavi motori | 2 | 3€ |
| **Subtotale opzionale** | | | **15€** |

## 💰 Budget Totale
| Categoria | Costo |
|-----------|-------|
| Controller & Driver | 63€ |
| Motori | 30€ |
| Trasmissione | 26€ |
| Alimentazione | 20€ |
| Passivi | 3€ |
| Cablaggio | 19€ |
| Fissaggi | 14€ |
| **TOTALE BASE** | **175€** |
| Enclosure (opzionale) | +15€ |
| **TOTALE CON BOX** | **190€** |

## 🔌 Wiring Diagram Preciso

### Schema Connessioni
```text
POWER SUPPLY 12V 5A
  │
  ├─[+12V]──┬─→ LM2596 IN+
  │         ├─→ TMC2209 #1 VMOT
  │         └─→ TMC2209 #2 VMOT
  │
  └─[GND]───┴─→ GROUND COMUNE (★)

LM2596 BUCK CONVERTER (Regola output a 5.0V con trimmer)
  ├─[OUT+]──→ Teensy 4.1 VIN (pin VIN)
  └─[OUT-]──→ GROUND COMUNE (★)

TEENSY 4.1
  ├─[VIN]────── 5V da LM2596
  ├─[GND]────── GROUND COMUNE (★)
  ├─[3.3V]───┬─→ DS3231 VCC
  │          ├─→ ESP8266 VCC
  │          └─→ ESP8266 CH_PD (chip enable)
  │
  ├─[Pin 0 RX1]─→ TMC2209 #1 PDN_UART (TX driver)
  ├─[Pin 1 TX1]─→ TMC2209 #1 PDN_UART (RX driver - via 1kΩ)
  ├─[Pin 7 RX2]─→ TMC2209 #2 PDN_UART (TX driver)
  ├─[Pin 8 TX2]─→ TMC2209 #2 PDN_UART (RX driver - via 1kΩ)
  │
  ├─[Pin 2]──→ TMC2209 #1 STEP
  ├─[Pin 3]──→ TMC2209 #1 DIR
  ├─[Pin 4]──→ TMC2209 #2 STEP
  ├─[Pin 5]──→ TMC2209 #2 DIR
  │
  ├─[Pin 18 SDA0]─→ DS3231 SDA
  ├─[Pin 19 SCL0]─→ DS3231 SCL
  │
  ├─[Pin 14 TX3]─→ ESP8266 RX
  ├─[Pin 15 RX3]─→ ESP8266 TX
  │
  └─[Pin 13]─→ LED rosso (+ resistenza 220Ω → GND)

TMC2209 #1 (Axis1/AR)
  ├─[VMOT]─── 12V
  ├─[GND]──── GROUND COMUNE (★)
  ├─[VIO]──── 3.3V da Teensy (per logica)
  ├─[A1, A2]─→ NEMA 17 #1 coil A (nero/verde)
  ├─[B1, B2]─→ NEMA 17 #1 coil B (rosso/blu)
  └─[100µF]── Condensatore VMOT↔GND (vicino driver)

TMC2209 #2 (Axis2/DEC)
  ├─[VMOT]─── 12V
  ├─[GND]──── GROUND COMUNE (★)
  ├─[VIO]──── 3.3V
  ├─[A1, A2]─→ NEMA 17 #2 coil A
  ├─[B1, B2]─→ NEMA 17 #2 coil B
  └─[100µF]── Condensatore VMOT↔GND

DS3231 RTC
  ├─[VCC]──── 3.3V Teensy
  ├─[GND]──── GROUND COMUNE (★)
  ├─[SDA]──── Pin 18 Teensy
  ├─[SCL]──── Pin 19 Teensy
  └─[BAT]──── CR2032 (già inserita nel module)

ESP8266 ESP-01S
  ├─[VCC]──── 3.3V Teensy
  ├─[GND]──── GROUND COMUNE (★)
  ├─[CH_PD]── 3.3V (pull-up enable)
  ├─[TX]───── Pin 15 Teensy (RX3)
  ├─[RX]───── Pin 14 Teensy (TX3)
  ├─[GPIO0]── Non collegato (boot normale)
  └─[GPIO2]── Non collegato
```

> **(★) GROUND COMUNE:** Tutti i GND devono essere collegati allo stesso nodo.

### ⚠️ Note Critiche
* **Condensatore 100µF:** OBBLIGATORIO vicino a VMOT ogni TMC2209 (stabilizzazione corrente)
* **Condensatori 0.1µF:** Uno vicino a VCC Teensy, uno per DS3231, uno per ESP8266
* **Ground comune:** Se non collegato correttamente = malfunzionamenti casuali
* **TMC2209 UART:** Pin PDN_UART serve sia per TX che RX (single-wire UART mode)
* **ESP8266 CH_PD:** DEVE essere a 3.3V altrimenti chip in sleep mode

## 🔧 Assembly Procedure

### Step 1: Verifica EQ-1
Prima di ordinare componenti:
* [ ] Smonta coperchi ingranaggi AR e DEC
* [ ] Ispezione visiva:
    * Denti ingranaggi: consumati? rotti?
    * Worm gear: allineato? giochi?
* [ ] Misura worm ratio:
    * Segna posizione tubo telescopio
    * Gira manopola AR e conta giri per 360° completo
    * Numero giri = worm ratio (tipico EQ-1 = 90:1)
* [ ] Test movimento:
    * Allenta frizioni completamente
    * Muovi assi a mano: movimento fluido? Grippaggi?
* [ ] Se ingranaggi troppo consumati: Ordina ricambi prima (~15€)
* [ ] Se movimento OK: Procedi con ordine componenti

### Step 2: Montaggio Elettronica su Breadboard

**Layout breadboard:**
```text
    [Bus +]  ──────────────────────────────────
    [Bus -]  ──────────────────────────────────
         |
         |  [DS3231]    [ESP8266]
         |     RTC        WiFi
         |      |           |
         |  ┌───┴───────────┴───┐
         |  │    TEENSY 4.1     │
         |  │                   │
         |  │  [USB]            │
         |  └─┬─────────────┬───┘
         |    |             |
    [TMC2209 #1]      [TMC2209 #2]
      Axis1/AR         Axis2/DEC
         |                 |
    [NEMA 17 #1]     [NEMA 17 #2]
```

**Sequenza montaggio:**
1. Posiziona Teensy 4.1 al centro breadboard (lascia spazio sopra/sotto)
2. **Header pins:** Salda header su Teensy se non pre-saldati
3. Inserisci Teensy in breadboard (occupa ~35 righe)
4. **TMC2209 #1:** Lato sinistro, distanza 5-6 righe da Teensy
5. **TMC2209 #2:** Lato destro, simmetrico
6. **DS3231:** Sopra Teensy, 2 righe distanza
7. **ESP8266:** Sotto Teensy o lato (usa header femmina 2×4 pin)
8. **LM2596:** Angolo breadboard (lontano da logica)

**Connessioni bus:**
* Bus + superiore: +5V da LM2596
* Bus - superiore: GROUND COMUNE
* Collega bus +/- tra loro (jumper corto) per alimentazione uniforme

**Cablaggio:**
* Usa jumper M-M per collegamenti corti (<10cm)
* Usa jumper M-F per collegamenti lunghi
* **Colori:**
    * Rosso: +5V / +12V
    * Nero: GND
    * Giallo: STEP
    * Verde: DIR
    * Blu: UART TX
    * Bianco: UART RX
    * Altro: I2C (SDA/SCL)

### Step 3: Configurazione TMC2209 UART Address
**CRITICO:** Ogni TMC2209 deve avere indirizzo UART diverso.
* **Default:** Address = 0 (tutti driver uguali → conflitto!)

**Modifica address:**
* **TMC2209 #1 (Axis1/AR):**
    * Pin MS1: Lascia OPEN (non collegato)
    * Pin MS2: Lascia OPEN
    * _Address risultante: 0 (default)_
* **TMC2209 #2 (Axis2/DEC):**
    * Pin MS1: Collega a GND con resistenza 10kΩ
    * Pin MS2: Lascia OPEN
    * _Address risultante: 1_

> **OPPURE (metodo più semplice):** Usa due porte UART separate Teensy (TX1/RX1 per driver #1, TX2/RX2 per driver #2) → no conflitto indirizzi.

### Step 4: Test Alimentazione
Prima di collegare Teensy:
1. Collega solo power supply + LM2596
2. Regola LM2596:
    * Gira trimmer potenziometro
    * Misura output con multimetro
    * Regola a 5.0V esatti (±0.1V)
3. Scollega alimentazione
4. Collega LM2596 output a bus + breadboard
5. Misura tensione bus: Deve essere 5.0V
6. Collega 12V a TMC2209 VMOT (entrambi driver)
7. Misura tensione VMOT: 12V presente?
8. Se tutto OK: Procedi
9. Se tensioni sbagliate: Controlla wiring, polarità

### Step 5: Primo Boot Teensy (Senza Motori)
Collega Teensy via USB a PC (NON alimentare 12V ancora).
1. **Arduino IDE:** Tools → Board → Teensy 4.1
2. **Upload blink test:**

```cpp
void setup() {
  pinMode(13, OUTPUT);
}
void loop() {
  digitalWrite(13, HIGH);
  delay(1000);
  digitalWrite(13, LOW);
  delay(1000);
}
```
* **LED Teensy (arancione) deve lampeggiare → OK**
* Scollega USB
* Alimenta breadboard con 12V (da power supply)
* **LED Teensy deve lampeggiare ancora → Alimentazione 5V OK**

### Step 6: Installazione OnStep Firmware
**Download OnStep:**
```bash
git clone https://github.com/hjd1964/OnStep.git
cd OnStep
```

**Configura per EQ-1:**
Apri `Config.h` e modifica:
```cpp
// ===== MOUNT =====
#define MOUNT_TYPE_GEM

// ===== DRIVER =====
#define AXIS1_DRIVER_MODEL TMC2209
#define AXIS2_DRIVER_MODEL TMC2209
#define AXIS1_MICROSTEPS 256
#define AXIS2_MICROSTEPS 256

// ===== STEPS PER DEGREE =====
// EQ-1: Worm 90:1, Pulley 3:1, Total 270:1
// Formula: (400 step/rev × 256 micro × 270 gear) / 360° = 76800
#define AXIS1_STEPS_PER_DEGREE  76800.0
#define AXIS2_STEPS_PER_DEGREE  76800.0

// ===== DRIVER CURRENT (TMC2209) =====
#define AXIS1_DRIVER_IRUN  1000  // 1.0A run current (sicuro per 0.9A motor)
#define AXIS1_DRIVER_IHOLD 400   // 0.4A hold
#define AXIS2_DRIVER_IRUN  1000
#define AXIS2_DRIVER_IHOLD 400

// ===== PIN MAPPING =====
#define PINMAP TEENSY41

// ===== UART PINS (Teensy Serial1 e Serial2) =====
#define SERIAL_A Serial1  // TMC2209 #1 (AR)
#define SERIAL_B Serial2  // TMC2209 #2 (DEC)

// ===== LOCATION =====
#define LOCATION_LATITUDE  45.44  // Verona
#define LOCATION_LONGITUDE 10.99

// ===== FEATURES =====
#define WIFI ON
#define SERIAL_B_ESP_FLASHING OFF  // ESP8266 su Serial3
#define RTC DS3231
```

**Salva e compila:**
1. **Arduino IDE:** File → Open → OnStep.ino
2. Sketch → Verify/Compile
3. Attendi "Done compiling" (no errori)

**Upload:**
1. Collega Teensy via USB
2. Sketch → Upload
3. Attendi "Reboot OK"

**Test boot:**
1. Tools → Serial Monitor (115200 baud)
2. Output deve mostrare:
   * "OnStep v4.x.x"
   * "Mount: GEM"
   * "Driver: TMC2209"
   * "RTC: Found"
3. Se errori: Controlla `Config.h` syntax, ricompila

### Step 7: Test Motori (Bench Test - Senza Montatura)
**Setup:**
* Motori NEMA 17 sul tavolo (NON montati ancora)
* Collegati a TMC2209 secondo wiring diagram
* Alimentazione 12V ON

**Connetti WiFi:**
* Smartphone → WiFi Settings
* SSID: OnStep (appare dopo boot Teensy)
* Password: password
* App OnStep (o browser 192.168.4.1):

**Test Axis1 (AR):**
1. Tap "Move East" (freccia destra)
2. Motore #1 deve girare (CW o CCW, dipende wiring)
3. Movimento smooth, no scatti
4. Tap "Stop"

**Test Axis2 (DEC):**
1. Tap "Move North" (freccia su)
2. Motore #2 deve girare
3. Smooth
4. Stop

**Troubleshooting Motori:**
* **Se motore NON gira:**
    * Controlla cavi motore (4 fili collegati)
    * Verifica STEP/DIR pins wiring
    * Serial Monitor → messaggi errore?
* **Se motore gira a scatti:**
    * Allenta vite albero motore (non deve avere attrito)
    * Verifica corrente driver (Config.h IRUN)
* **Se direzione opposta:**
    * Inverti cavi motore (A1↔A2) oppure cambia `AXIS_DRIVER_DIR_REV` in Config.h

### Step 8: Montaggio Meccanico su EQ-1
**Preparazione montatura:**
* [ ] Smonta manopole slow-motion AR e DEC (viti serraggio)
* [ ] Rimuovi coperchi ingranaggi
* [ ] Pulisci ingranaggi: Sgrassatore + panno
* [ ] Rilubrifica: Grasso al litio sottile strato su worm gear
* [ ] Rimonta coperchi (temporaneo, serve accesso dopo)

**Installazione Puleggia Montatura (60 denti):**
* **Asse AR:**
    * Misura diametro asse con calibro (tipico 8mm)
    * Se puleggia 60T ha bore diverso: Ordina adattatore bore (es. 8mm → 6mm) o stampa 3D bushing adattatore
    * Posiziona puleggia 60T su asse AR (lato esterno montatura)
    * Blocca con set screw M3 (stringi FORTE, usa Loctite)
* **Asse DEC:** Identico ad AR

**Bracket Motori:**
* **Se hai stampante 3D:** File STL: "EQ-1 motor mount" (Thingiverse) -> Stampa 2 bracket (uno per AR, uno per DEC)
* **Se NON hai stampante:** Bracket alluminio 90° (40×40mm) -> Fora a misura per: 4× fori M3 per montaggio NEMA 17 (distanza 31mm) e 2× fori M4 per fissaggio su corpo montatura

**Montaggio Motore AR:**
1. Installa puleggia 20T su albero NEMA 17 (set screw M3)
2. Fissa motore su bracket (viti M3)
3. Posiziona bracket su montatura (vicino asse AR)
4. Regola distanza: Puleggia 20T deve allinearsi con puleggia 60T
5. Fissa bracket su montatura (viti M4, stringi FORTE)

**Cinghia GT2:**
1. Misura distanza pulegge center-to-center (es. 80mm)
2. Calcola lunghezza cinghia: `L = 2 × distanza + π × (D1 + D2) / 2`
3. Per 20T/60T a 80mm distanza → cinghia ~200mm
4. Monta cinghia su entrambe pulegge
5. **Tensione:** Premendo cinghia al centro, deve cedere 2-3mm (non troppo tesa!)

**Motore DEC:** Ripeti procedura identica

**Cable routing:**
* Cavi motori: Fascette lungo montatura
* Lascia slack per movimento assi (no tensione cavi!)
* Routing lontano da ingranaggi/parti mobili

### Step 9: Bilanciamento & Regolazione Frizioni
**Bilanciamento AR:**
1. Monta telescopio + camera
2. Allenta frizione AR completamente
3. Muovi contrappesi finché telescopio resta in equilibrio
4. Test: Lasci asse AR libero, telescopio NON deve cadere
5. Blocca contrappesi

**Bilanciamento DEC:**
1. Allenta frizione DEC
2. Sposta tubo negli anelli finché orizzontale da solo
3. Stringi anelli (tubo bloccato)

**Regolazione Frizioni (CRITICO per OnStep):**
* **Frizione AR:**
    1. Stringi vite frizione fino a sentire resistenza
    2. Allenta 1.5 giri dalla posizione bloccato
    3. Test: Spingi tubo con 2 dita → deve muoversi con leggera resistenza
* **Frizione DEC:**
    1. Stringi fino a resistenza
    2. Allenta 1 giro
    3. Test: Spingi con mano aperta → muove con sforzo moderato
> **NON stringere troppo** → motori perdono step durante slew!

### Step 10: Test Completo con Montatura Motorizzata
**Setup:**
* Montatura completa con motori
* Elettronica alimentata 12V
* WiFi connesso

**Home Position:**
1. Spegni OnStep
2. Muovi MANUALMENTE telescopio:
   * Contrappeso verso BASSO (ore 6)
   * Tubo parallelo asse AR, verso EST
3. Riaccendi OnStep → Step counter resettato a (0, 0)

**Test Slew:**
1. App OnStep → "Move East" (30 secondi)
2. **Osserva:**
   * Motore AR gira smooth?
   * Cinghia NON salta?
   * Telescopio si muove fluido?
3. Stop → "Move West" (ritorno)
4. **Test DEC:** Identico

**Problemi comuni:**
| Sintomo | Causa | Fix |
|---------|-------|-----|
| Motore fa rumore grinding | Frizione troppo stretta | Allenta 1/2 giro |
| Cinghia salta | Tensione insufficiente o pulegge disallineate | Ritensiona o allinea |
| Telescopio si muove a scatti | Ingranaggi grippati | Rilubrifica worm gear |
| Nessun movimento | Lost steps per attrito eccessivo | Allenta frizioni + verifica bilanciamento |

## ⚙️ Calibrazione AXIS_STEPS_PER_DEGREE
**Test precisione:**
1. Segna posizione telescopio (es. punta Nord)
2. Comando slew +90° East via app
3. Misura angolo reale con bussola/goniometro
4. **Confronta:**
   * Punta esattamente 90° → Config.h corretto ✅
   * Punta ~85° → Steps/degree troppo basso
   * Punta ~95° → Steps/degree troppo alto

**Correzione:**
Se angolo misurato ≠ 90°:
```cpp
Nuovo valore = Vecchio × (90 / Angolo_Misurato)
```
*Esempio:*
* Vecchio: 76800
* Misurato: 85°
* Nuovo: 76800 × (90/85) = 81247

```cpp
// In Config.h:
#define AXIS1_STEPS_PER_DEGREE  81247.0
```
Ricompila, upload, riprova.

## ✅ Checklist Finale

### Hardware:
- [ ] Tutti componenti montati su breadboard
- [ ] Wiring verificato (no cortocircuiti)
- [ ] Alimentazione 5V e 12V presenti
- [ ] Motori girano bench test
- [ ] Pulegge montate e allineate
- [ ] Cinghie tensionate correttamente
- [ ] Bracket motori fissati FORTE

### Software:
- [ ] OnStep firmware compilato e uploaded
- [ ] Config.h configurato per EQ-1 (worm 90:1, pulley 3:1)
- [ ] WiFi connette (SSID "OnStep" visibile)
- [ ] App OnStep controlla motori

### Montatura:
- [ ] Ingranaggi puliti e lubrificati
- [ ] Telescopio bilanciato (AR e DEC)
- [ ] Frizioni regolate (leggere)
- [ ] Home position settato correttamente

### Test:
- [ ] Slew AR funziona (smooth, no grinding)
- [ ] Slew DEC funziona
- [ ] Test 90° precisione OK (±2°)
- [ ] Nessun lost step durante slew

> **Se tutti □ checkati → Sistema operativo, pronto per alignment stelle! 🚀**

## 📐 Reference: Calcolo Gear Ratio

### Formula AXIS_STEPS_PER_DEGREE:
```math
Steps/grado = (Motor steps/rev × Microstepping × Gear ratio totale) / 360
```
**Gear ratio totale:**
```math
Gear totale = Worm gear × (Puleggia asse / Puleggia motore)
```

**Esempio EQ-1:**
* **Motor:** 400 step/rev (NEMA 17 0.9°)
* **Microstepping:** 256 (TMC2209)
* **Worm:** 90:1
* **Pulegge:** 60/20 = 3:1
* **Gear totale:** 90 × 3 = 270:1

**Calcolo:**
```math
Steps/grado = (400 × 256 × 270) / 360 = 76,800
```

**Se worm diverso (misura tu):**
1. Conta giri manopola per 360° completo telescopio
2. Usa quel numero invece di 90

## 🛠️ Troubleshooting Hardware

### LED Teensy non si accende
* **Check:**
    * Tensione VIN: 5V presente? (multimetro)
    * Ground collegato?
    * USB funziona? (collega a PC, LED accende?)
* **Fix:** Verifica LM2596 output, controlla wiring alimentazione

### TMC2209 surriscalda (>80°C)
* **Check:**
    * Corrente IRUN troppo alta? (>2A = overspec)
    * Dissipatore montato?
    * Ventilazione?
* **Fix:** Riduci IRUN in Config.h (1000mA sicuro), aggiungi dissipatore

### Motore perde step durante slew
* **Sintomo:** GoTo impreciso, errore crescente dopo ogni movimento
* **Cause:**
    * Frizioni troppo strette → Allenta
    * Cinghia troppo tesa → Rilascia tensione
    * Corrente driver insufficiente → Aumenta IRUN +200mA
    * Pulegge disallineate → Verifica allineamento piano

### WiFi non connette
* **Check:**
    * ESP8266 LED acceso?
    * CH_PD collegato a 3.3V?
    * Alimentazione 3.3V stabile?
* **Fix:**
    * Misura 3.3V su VCC ESP8266 (deve essere 3.2-3.4V)
    * Riflasha ESP8266 con firmware OnStep dedicated
    * Verifica TX/RX non invertiti

---
**README Version:** 2.0
**Last Update:** 28 Dicembre 2025
**Focus:** Hardware only, no software capture