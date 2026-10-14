# 2. Kytkentäkaavio

[← Takaisin](../../README.fi.md)

Kytkentäkaavio on piirretty KiCadilla (`hardware/kicad/`). ERC (sähköisten sääntöjen tarkistus) menee läpi ilman virheitä.

## Osat

| Viite | Osa | Tehtävä |
|---|---|---|
| J1, J2 | ESP32-C3 Super Mini | mikrokontrolleri (kaksi 8-pinnistä piikkirimaa) |
| J3 | GY-521 MPU6050 | kiihtyvyys- ja gyroanturi, I2C |
| J4 | 0,96" OLED SSD1306 | näyttö, I2C |
| SW1 + R3 100 kΩ | nappi ja ylösvetovastus | päälle/pois, mittauksen käynnistys, herätys lepotilasta |
| BZ1 | aktiivinen piezosummeri | lähtömerkki |
| J5 | TP4056 (suojapiirillä) | akun lataus ja suojaus |
| J6 | akun juotospisteet | akku LP752030 300 mAh |
| D1 | 1N5817 Schottky | estää USB:n 5 V:n syötön akkuun |
| R1, R2 100 kΩ | jännitteenjakaja | akun jännitteen mittaus (GPIO1) |

## ESP32-C3:n pinnit

| Signaali | GPIO | Kytkeytyy |
|---|---|---|
| SDA | GPIO4 | MPU6050, OLED |
| SCL | GPIO5 | MPU6050, OLED |
| BTN | GPIO3 | nappi SW1 (ylösveto R3) |
| BUZ | GPIO6 | summeri BZ1 |
| BAT_ADC | GPIO1 | jännitteenjakajan keskipiste |

Strapping-pinnejä GPIO2, GPIO8 ja GPIO9 ei käytetä, koska niiden tila vaikuttaa ESP32-C3:n käynnistykseen.

## Liittimien pinnijärjestys

- **J1:** 1 +5V · 2 GND · 3 +3V3 · 4 SDA · 5 BTN · 6 – · 7 BAT_ADC · 8 –
- **J2:** 1 SCL · 2 BUZ · 3–8 –
- **J3 (MPU6050):** 1 +3V3 · 2 GND · 3 SCL · 4 SDA · 5–8 –
- **J4 (OLED):** 1 GND · 2 +3V3 · 3 SCL · 4 SDA
- **J5 (TP4056):** 1 BAT+ · 2 GND · 3 VBAT · 4 GND
- **J6 (akku):** 1 BAT+ · 2 GND

> ⚠️ OLED-moduulien pinnijärjestys vaihtelee valmistajan mukaan (GND-VCC-SCL-SDA tai VCC-GND-SCL-SDA). Järjestys tarkistetaan moduulin merkinnöistä ennen juottamista.

## Virransyöttö

- Akku kytkeytyy TP4056-moduulin akkupuolelle (BAT+). Moduulin suojapiiri on akun ja muun piirin välissä, ja sen lähtö on VBAT.
- VBAT syöttää ESP32-C3:n 5 V -pinniä diodin D1 kautta. ESP:n oma regulaattori tekee siitä 3,3 V:n jännitteen (+3V3), jolla anturi ja näyttö toimivat.
- Kun ESP:n USB on kytkettynä ohjelmointia varten, D1 estää USB:n 5 V:n pääsyn akkulinjaan.
- R1 ja R2 jakavat VBAT-jännitteen, jotta se voidaan mitata ESP:n ADC-tulolla.

## Miksi kukin osa on piirissä

> ✍️ **Kirjoitetaan omin sanoin.** Jokaisesta osasta kuvataan ongelma, jonka se ratkaisee, ja miten se sen ratkaisee. Samat laskut toimivat myös kertauksena.

### D1 – Schottky-diodi
*TODO: Mitä tapahtuisi ilman diodia, kun USB on kytkettynä? Miksi juuri Schottky? Kuinka suuri jännitehäviö on laitteen virralla (1N5817:n datalehti, kuva 3)?*

### R1 ja R2 – jännitteenjakaja
*TODO: Miksi akun jännitettä ei voi mitata suoraan? Laske jakajan lähtöjännite täydellä (4,2 V) ja tyhjällä akulla sekä jakajan läpi kulkeva virta. Miksi vastukset ovat juuri 100 kΩ?*

### R3 – ylösvetovastus
*TODO: Mikä on napin tulon tila, kun nappia ei paineta, jos ylösvetoa ei ole?*

### TP4056 ja R_PROG
*TODO: Laske latausvirta datalehden kaavalla (R_PROG ≈ 1200 / I, kΩ / mA), kun R_PROG = 5,1 kΩ. Miksi latausvirta valitaan akun kapasiteetin mukaan?*

### Akun kesto
*TODO: Arvio laitteen virrankulutuksesta aktiivitilassa ja lepotilassa sekä akun kestosta.*

## Lähteet

- 1N5817: Vishay, datalehti
- TP4056: UMW, datalehti
- SSD1306: Solomon Systech, datalehti
