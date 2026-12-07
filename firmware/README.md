# Ohjelmisto / Firmware

Seeed Studio XIAO ESP32-C6, Arduino IDE, ESP32-ydin / ESP32 core by Espressif 3.3.12, kortti / board `XIAO_ESP32C6`.

## Suomeksi

### Nykyinen tila (7.12.2026)

Ohjelmisto on kehitetty vaiheittain erillisillä testiohjelmilla koottua piirilevyä vasten:

| Ohjelma | Sisältö | Tila |
|---|---|---|
| T01 laitteistotesti | kaikki kytkennät ja I2C-laitteet näytölle, I2C-skanneri, väylätesti (SDA/SCL-lepotila) | ✅ |
| T02 virta ja akku | syvä lepotila, 2 s pitkä painallus päälle/pois, akun varaus taulukosta, automaattinen sammutus 5 min, alijännitesammutus 3,30 V | ✅ toimii laitteessa |
| T03 MPU-testi | WHO_AM_I ja kiihtyvyys g-yksiköissä | ✅ |
| T04 reaktiomittaus | T02:n virranhallinta + mittaussarja | valmis, testataan laitteessa; liikekynnys kalibroidaan |

Kansiossa [`wokwi-v1/`](wokwi-v1/wokwi-v1.ino) on alkuperäinen Wokwi-simulaattorissa tehty versio, josta mittauslogiikka lähti liikkeelle.

### Mittaussarja (T04)

1. Tuplapainallus aloittaa sarjan.
2. 10 s aikaa asettua lähtöasentoon → **"Paikoillenne"**.
3. 5 s → **"Valmiit"**.
4. 1 s nostoaika; sen lopussa mitataan lepoasento.
5. Satunnainen viive 1,0–2,5 s. Liike viiveen aikana on varaslähtö.
6. Lähtömerkki (300 ms). Ajanotto alkaa samalla hetkellä.
7. Reaktio = ensimmäinen hetki, jolloin kiihtyvyys poikkeaa lepoasennosta yli kynnyksen `KYNNYS_G` (aluksi 0,25 g). Alle 100 ms on varaslähtö.
8. Tulosnäytöllä näytetään reaktioaika ja "kohina", eli suurin poikkeama paikallaan ollessa. Kohina-arvon avulla kynnys säädetään: liian matala laukeaa tärinästä, liian korkea ei tunnista kevyttä lähtöä.

### Anturin asetukset

- MPU6050: ±8 g, näytteenotto 1 kHz, digitaalinen alipäästösuodatin 184 Hz (noin 2 ms viive), I2C 400 kHz.
- Anturi on MPU6050-yhteensopiva klooni (WHO_AM_I = 0x72). Valmiit kirjastot voivat hylätä sen tunnistetarkistuksen takia, joten ohjelma lukee rekisterit suoraan ilman kirjastoa.
- Anturi on asennettu ylösalaisin, joten akselien etumerkit korjataan ohjelmassa. Laite pöydällä näyttö ylöspäin: Z ≈ ±1 g.

### Pinnit

| Signaali | XIAO | GPIO |
|---|---|---|
| BTN (herätys lepotilasta) | D1 | GPIO1 |
| BAT_ADC | D2 | GPIO2 |
| SCL | D4 | GPIO22 |
| SDA | D5 | GPIO23 |
| BUZ | D10 | GPIO18 |

`Wire.begin(23, 22)` (SDA, SCL): järjestys on päinvastainen kuin XIAO:n oletus, koska piirilevyn johtimet eivät muuten risteäisi.

### Ohjelman lataus lepotilassa olevaan laitteeseen

Akku pitää XIAO:n virroissa, joten USB:n kytkeminen ei käynnistä sitä uudelleen. Menettely: USB kiinni → pidä B-nappia → paina ja vapauta R → vapauta B → (portti voi vaihtua) → Upload → paina R.

Summeri voi soida latauksen aikana, koska ohjelma ei silloin ohjaa sen pinniä. Tämä on vaaratonta, ja seuraavaan piirilevyversioon lisätään alasvetovastus.

## In English

### Current status (7 Dec 2026)

The firmware was developed step by step with separate test sketches on the assembled board:

| Sketch | Contents | Status |
|---|---|---|
| T01 hardware test | all connections and I2C devices on the display, I2C scanner, bus test (SDA/SCL idle state) | ✅ |
| T02 power and battery | deep sleep, 2 s long press on/off, battery level from a lookup table, auto-off after 5 min, low-voltage shutdown at 3.30 V | ✅ works on the device |
| T03 IMU test | WHO_AM_I and acceleration in g | ✅ |
| T04 reaction measurement | T02 power management + measurement sequence | complete, being tested on the device; movement threshold to be calibrated |

The folder [`wokwi-v1/`](wokwi-v1/wokwi-v1.ino) contains the original version made in the Wokwi simulator, where the measurement logic started.

### Measurement sequence (T04)

1. A double press starts the sequence.
2. 10 s to get into the starting position → **"On your marks"**.
3. 5 s → **"Set"**.
4. 1 s to rise; the rest position is recorded at its end.
5. Random delay of 1.0–2.5 s. Movement during the delay is a false start.
6. Start signal (300 ms). Timing starts at the same moment.
7. Reaction = the first moment the acceleration deviates from the rest position by more than the threshold `KYNNYS_G` (initially 0.25 g). Under 100 ms is a false start.
8. The result screen shows the reaction time and the "noise", i.e. the largest deviation while still. The noise value is used to tune the threshold: too low triggers on vibration, too high misses a light start.

### Sensor settings

- MPU6050: ±8 g, 1 kHz sample rate, digital low-pass filter 184 Hz (about 2 ms delay), I2C 400 kHz.
- The sensor is an MPU6050-compatible clone (WHO_AM_I = 0x72). Ready-made libraries can reject it because of the ID check, so the firmware reads the registers directly without a library.
- The sensor is mounted upside down, so the axis signs are corrected in firmware. Device on a table, display up: Z ≈ ±1 g.

### Pins

See the table above. `Wire.begin(23, 22)` (SDA, SCL): the order is the reverse of the XIAO's default, because the PCB traces would otherwise cross.

### Uploading to a sleeping device

The battery keeps the XIAO powered, so plugging in USB does not restart it. Procedure: connect USB → hold B → press and release R → release B → (the port may change) → Upload → press R.

The buzzer may sound during upload because the firmware is not driving its pin. This is harmless, and a pull-down resistor is added in the next board revision.
