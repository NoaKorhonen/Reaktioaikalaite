# 2. Kytkentäkaavio

[← Takaisin](../../README.fi.md)

Kytkentäkaavio on piirretty KiCadilla (`hardware/kicad/`). ERC (sähköisten sääntöjen tarkistus) menee läpi ilman virheitä.

## Osat

| Viite | Osa | Tehtävä |
|---|---|---|
| J1, J2 | ESP32-C3 Super Mini | mikrokontrolleri (kaksi 8-pinnistä piikkirimaa, J2 ei käytössä) |
| J3 | GY-521 MPU6050 | kiihtyvyys- ja gyroanturi, I2C |
| J4 | 0,96" OLED SSD1306 | näyttö, I2C |
| SW1 + R3 100 kΩ | nappi ja ylösvetovastus | päälle/pois, mittauksen käynnistys, herätys lepotilasta |
| BZ1 | aktiivinen piezosummeri | lähtömerkki |
| J5 | TP4056 MNK-401 (suojapiirillä) | akun lataus ja suojaus |
| J6 | akun juotospisteet | akku LP752030 300 mAh |
| D1 | 1N5817 Schottky | estää USB:n 5 V:n syötön akkuun |
| R1, R2 100 kΩ | jännitteenjakaja | akun jännitteen mittaus |

## ESP32-C3:n pinnit

Pinnit valittiin piirilevyn johdotuksen ehdoilla (*pin swapping*). Kaikki signaalit ovat ESP:n vasemmalla rivillä (J1), samassa järjestyksessä kuin osat sijaitsevat levyllä, jotta yksipuolisen levyn johtimet eivät risteä.

| J1-pinni | GPIO | Signaali | Kytkeytyy |
|---|---|---|---|
| 1 | 5V | +5V | D1:n katodi |
| 2 | GND | GND | maa |
| 3 | 3V3 | +3V3 | MPU, OLED, R3 |
| 4 | GPIO4 | SCL | MPU, OLED |
| 5 | GPIO3 | BAT_ADC | R1/R2:n välipiste |
| 6 | GPIO2 | SDA | MPU, OLED |
| 7 | GPIO1 | BUZ | summeri |
| 8 | GPIO0 | BTN | nappi SW1 (ylösveto R3) |

J2:n pinneissä ei ole kytkentöjä.

**Rajoitukset, jotka tarkistettiin:**
- BAT_ADC:n pitää olla ADC1-pinnissä (GPIO0–4). GPIO3 on.
- BTN:n pitää pystyä herättämään ESP syvästä lepotilasta (GPIO0–5). GPIO0 pystyy.
- GPIO2 on *strapping*-pinni, jonka pitää olla käynnistyksessä ylhäällä. I2C-linja on ylösvedetty moduulien vastuksilla, joten SDA sopii siihen.
- GPIO8 ja GPIO9 (strapping) sekä GPIO18 ja GPIO19 (USB) jätettiin käyttämättä.

Simulaatiossa käytettiin alkuperäistä järjestystä (SDA 4, SCL 5, BTN 3, BUZ 6, BAT_ADC 1). Ohjelma päivitetään piirilevyn mukaiseksi, esimerkiksi `Wire.begin(2, 4)`.

## Muiden liittimien pinnit

- **J3 (MPU6050):** 1 +3V3 · 2 GND · 3 SCL · 4 SDA · 5–8 –
- **J4 (OLED):** 1 GND · 2 +3V3 · 3 SCL · 4 SDA
- **J5 (TP4056 MNK-401):** 1 VBAT (OUT+) · 2 BAT+ (B+) · 3 BAT− (B−) · 4 GND (OUT−) · lisäksi kaksi numerotonta tukipadia (IN+, IN−)
- **J6 (akku):** 1 BAT+ · 2 BAT−

> ⚠️ OLED-moduulien pinnijärjestys vaihtelee valmistajan mukaan (GND-VCC-SCL-SDA tai VCC-GND-SCL-SDA). Järjestys tarkistetaan moduulin merkinnöistä ennen juottamista.

## Virransyöttö

**Akku (J6) → TP4056 (J5) → diodi D1 → ESP (J1)**

| Väli | Mistä | Mihin | Verkko |
|---|---|---|---|
| Akku → TP4056 | J6.1 / J6.2 | B+ / B− | BAT+ / BAT− |
| TP4056 → diodi | OUT+ | D1:n anodi | VBAT |
| Diodi → ESP | D1:n katodi | J1.1 (5V) | +5V |
| Jännitteenjakaja | VBAT → R1 → BAT_ADC → R2 → GND | | |
| Maa | OUT− | koko piirin maa | GND |

- ESP:n oma regulaattori muuttaa 5V-pinnin jännitteen 3,3 V:ksi (+3V3), jolla anturi ja näyttö toimivat.
- Kun ESP:n USB on kytkettynä ohjelmointia varten, sen 5V-pinnissä on USB:n 5 V. Diodi päästää virran vain akulta ESP:lle, joten USB:n jännite ei pääse TP4056:n lähtöön eikä akkuun.

### Akun suojaus ja BAT−-verkko

Suojapiirillisessä TP4056-moduulissa on kolme osaa: latauspiiri (TP4056), suojapiiri (DW01A) ja kaksi transistoria (8205A). Transistorit ovat **B−:n ja OUT−:n välissä**. Ne katkaisevat akun miinuslinjan, jos akku purkautuu liian tyhjäksi (noin 2,4–2,5 V), ylilatautuu (noin 4,3 V) tai jos virta on liian suuri (esim. oikosulku).

Alkuperäisessä kaaviossa B− ja OUT− olivat molemmat yhteisessä GND-verkossa. Silloin levyn kupari olisi ohittanut transistorit: laite olisi toiminut normaalisti, mutta ilman akun suojausta. Korjaus:
- J6.2 ↔ B− on oma verkkonsa **BAT−**, johon ei kytketä mitään muuta.
- OUT− on koko muun piirin maa (**GND**).

Sama koskee moduulin USB-pään padia **IN−**, joka on moduulin sisällä sama kuin B−. Siksi USB-pään tukipadit ovat levyllä numerottomia eli kytkemättömiä, ja niiden ympärillä on tavallista suurempi eristysväli (1,0 mm), jotta juote ei siltaa niitä maahan.

### Verkkojen nimet

Verkot nimettiin niiden tehtävän mukaan, ei moduulin padimerkintöjen mukaan:

| Moduulin merkintä | Verkko | Tehtävä |
|---|---|---|
| B+ | BAT+ | akun plusnapa |
| B− | BAT− | akun miinusnapa ennen suojapiiriä |
| OUT+ | VBAT | suojattu akkujännite: D1:lle ja jännitteenjakajalle |
| OUT− | GND | koko piirin yhteinen maa |

## Miksi kukin osa on piirissä

> ✍️ **Kirjoitetaan omin sanoin.** Jokaisesta osasta kuvataan ongelma, jonka se ratkaisee, ja miten se sen ratkaisee. Samat laskut toimivat myös kertauksena.

### D1 – Schottky-diodi
*TODO: Miksi juuri Schottky? Kuinka suuri jännitehäviö on laitteen virralla (1N5817:n datalehti, kuva 3)?*

### R1 ja R2 – jännitteenjakaja
*TODO: Miksi akun jännitettä ei voi mitata suoraan? Laske jakajan lähtöjännite täydellä (4,2 V) ja tyhjällä akulla sekä jakajan läpi kulkeva virta. Miksi vastukset ovat juuri 100 kΩ? Miksi BAT_ADC-johdin kannattaa pitää lyhyenä?*

### R3 – ylösvetovastus
*TODO: Mikä on napin tulon tila, kun nappia ei paineta, jos ylösvetoa ei ole?*

### TP4056 ja R_PROG
*TODO: Laske latausvirta datalehden kaavalla (I ≈ 1200 / R_PROG, mA / kΩ) alkuperäisellä 1,2 kΩ:n ja uudella 5,1 kΩ:n vastuksella. Miksi latausvirta valitaan akun kapasiteetin mukaan?*

### Akun kesto
*TODO: Arvio laitteen virrankulutuksesta aktiivitilassa ja lepotilassa sekä akun kestosta.*

## Lähteet

- 1N5817: Vishay, datalehti
- TP4056: UMW, datalehti
- SSD1306: Solomon Systech, datalehti
- ESP32-C3: Espressif, datalehti (GPIO, ADC, strapping-pinnit)
