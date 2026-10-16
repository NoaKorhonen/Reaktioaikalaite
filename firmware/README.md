# Ohjelmisto / Firmware

ESP32-C3 Super Mini, Arduino-ympäristö. Kirjastot / libraries: Adafruit SSD1306, Adafruit GFX, Adafruit MPU6050.

## Suomeksi

### Versio V1 (simulaatio)
[`wokwi-v1/wokwi-v1.ino`](wokwi-v1/wokwi-v1.ino) on testattu Wokwi-simulaattorissa. Ohjelma kirjoitettiin Clauden kanssa vaiheittain, ja ajastukset ja toiminnot määriteltiin itse.

**Tilakone:** `POIS → VALMIS → VALMISTAUTUU → ODOTTAA → MITTAA → VALMIS`

| Vaihe | Tapahtuma |
|---|---|
| Pitkä painallus ≥ 2 s | päälle/pois |
| Lyhyt painallus < 0,5 s | kuittauspiippaus, valmistautuminen alkaa |
| 8 s | "valmiit"-ääni |
| satunnainen 2,5–4 s | lähtöääni, ajanotto alkaa (`millis()`) |
| liike | reaktioaika = liikkeen hetki − lähtöhetki, tulos näytölle |

**Liikkeen tunnistus:** ohjelma laskee kiihtyvyyden kokonaissuuruuden kolmesta akselista ja vertaa sitä lepotasoon, joka mitataan käynnistyksessä (noin 9,81 m/s² painovoiman vuoksi). Liike tunnistetaan, kun poikkeama ylittää kynnyksen `KYNNYS = 3.0` m/s². Kynnys kalibroidaan oikealla laitteella: liian matala laukeaa tärinästä, liian korkea ei tunnista kevyttä lähtöä.

### Pinnit

| Signaali | Simulaatio (V1) | Piirilevy, versio B |
|---|---|---|
| SDA | GPIO4 | **GPIO2** |
| SCL | GPIO5 | **GPIO4** |
| BTN | GPIO3 | **GPIO0** |
| BUZ | GPIO6 | **GPIO1** |
| BAT_ADC | – | **GPIO3** |

### Avoimet asiat ennen piirilevyä
- [ ] Pinnit piirilevyn mukaisiksi, esimerkiksi `Wire.begin(2, 4)` (SDA, SCL).
- [ ] `randomSeed(analogRead(0))`: GPIO0 on piirilevyllä napin pinni (ylösvedetty), joten se ei anna satunnaista arvoa. ESP32:n `esp_random()` on parempi siemen.
- [ ] **Summeri on aktiivinen** (BPT-14X, sisäinen oskillaattori). `tone()`-funktion eri taajuudet eivät todennäköisesti kuulosta erilaisilta. Äänimerkit erotetaan kestolla ja piippausten määrällä, ja tämä testataan oikealla summerilla.
- [ ] Akun jännitteen luku (BAT_ADC) ja näyttö.
- [ ] Syvä lepotila ja herätys napista.
- [ ] Liikekynnyksen kalibrointi.

## In English

### Version V1 (simulation)
[`wokwi-v1/wokwi-v1.ino`](wokwi-v1/wokwi-v1.ino) was tested in the Wokwi simulator. It was written step by step together with Claude, and the timings and features were defined by the author.

**State machine:** `POIS (off) → VALMIS (ready) → VALMISTAUTUU (preparing) → ODOTTAA (waiting) → MITTAA (measuring) → VALMIS`

| Step | Event |
|---|---|
| Long press ≥ 2 s | on/off |
| Short press < 0.5 s | acknowledge beep, preparation starts |
| 8 s | "set" sound |
| random 2.5–4 s | start sound, timing starts (`millis()`) |
| movement | reaction time = movement time − start time, shown on display |

**Movement detection:** the program computes the total acceleration magnitude from the three axes and compares it to a rest level measured at startup (about 9.81 m/s² due to gravity). Movement is detected when the deviation exceeds `KYNNYS = 3.0` m/s² (threshold). The threshold is calibrated with the real device: too low triggers on vibration, too high misses a light start.

### Pins
See the table above (Simulation vs. PCB rev B).

### Open items before the PCB
- [ ] Update pins to match the PCB, e.g. `Wire.begin(2, 4)` (SDA, SCL).
- [ ] `randomSeed(analogRead(0))`: GPIO0 is the button pin on the PCB (pulled up), so it gives no randomness. ESP32's `esp_random()` is a better seed.
- [ ] **The buzzer is active** (BPT-14X, built-in oscillator), so different `tone()` frequencies will probably not sound different. Tell the signals apart by duration and number of beeps, and test with the real buzzer.
- [ ] Battery voltage reading (BAT_ADC) and display.
- [ ] Deep sleep and wake from the button.
- [ ] Movement threshold calibration.
