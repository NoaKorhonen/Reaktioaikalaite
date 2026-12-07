# 2. Kytkentäkaavio

[← Takaisin](../../README.fi.md)

Kytkentäkaavio on piirretty KiCadissa (`hardware/kicad/`). ERC (sähköisten sääntöjen tarkistus) menee läpi ilman virheitä.

Nykyinen kaavio on **suunnitelma v2**, jonka keskellä on Seeed Studio XIAO ESP32-C6. Ensimmäinen suunnitelma (v1) käytti ESP32-C3 Super Miniä ja erillistä TP4056-latausmoduulia. Sen pinnijärjestys ja virransyöttö on kuvattu sivun lopussa, koska piirilevyn versio A jyrsittiin siitä ja siitä opittiin monta asiaa.

![Ensimmäinen valmis kytkentäkaavio (v1)](../../images/02_kytkentakaavio/16_kaavio_valmis.png)

*Ensimmäinen valmis kytkentäkaavio (v1, ESP32-C3 Super Mini + TP4056).*

## Osat (v2)

| Viite | Osa | Tehtävä |
|---|---|---|
| J1, J2 | Seeed Studio XIAO ESP32-C6 | mikrokontrolleri, LiPo-laturi, USB-C (kaksi 7-pinnistä riviä) |
| J3 | GY-521 (MPU6050-yhteensopiva) | kiihtyvyys- ja gyroanturi, I2C |
| J4 | 0,96" OLED SSD1306 | näyttö, I2C |
| SW1 + R3 100 kΩ | nappi ja ylösvetovastus | päälle/pois, mittauksen käynnistys, herätys lepotilasta |
| BZ1 | aktiivinen piezosummeri | lähtömerkki |
| J6 | akun juotospadit | LP752030 300 mAh akku |
| J7 | XIAO:n akkuliitäntöjen padit | akku XIAO:n pohjapuolen BAT+ / BAT− -padeihin |
| R1, R2 100 kΩ | jännitteenjakaja | akun jännitteen mittaus |

## XIAO ESP32-C6:n pinnit

Pinnijärjestys on valittu piirilevyn johdotuksen ehdoilla (*pin swapping*). Pinni 1 on USB-päässä, ja XIAO:n USB-C osoittaa kotelon päätyseinään.

| Rivi | Pinni | XIAO | GPIO | Signaali | Kytketty |
|---|---|---|---|---|---|
| J1 (oikea) | 2 | D1 | GPIO1 | BTN | nappi SW1, ylösveto R3 |
| J1 | 3 | D2 | GPIO2 | BAT_ADC | R1/R2-jakajan keskipiste |
| J1 | 5 | D4 | GPIO22 | SCL | MPU, OLED |
| J1 | 6 | D5 | GPIO23 | SDA | MPU, OLED |
| J2 (vasen) | 2 | GND | – | GND | maa |
| J2 | 3 | 3V3 | – | +3V3 | MPU, OLED, R3 |
| J2 | 4 | D10 | GPIO18 | BUZ | summeri |

Muut pinnit (D0, D3, D6–D9, 5V) ovat kytkemättä.

**Tarkistetut rajoitukset:**
- BTN:n pitää pystyä herättämään ESP syvästä lepotilasta. ESP32-C6:ssa vain matalan virran GPIO:t (GPIO0–7) pystyvät tähän, joten BTN on D1:ssä (GPIO1).
- BAT_ADC:n pitää olla ADC-pinnissä. D2 (GPIO2) on.
- SDA ja SCL ovat päinvastoin kuin XIAO:n oletuspinneissä (oletus SDA = D4, SCL = D5), koska johtimet muuten risteäisivät. Ohjelmassa: `Wire.begin(23, 22)` (SDA, SCL).
- SDA ja SCL kulkevat oikeasta rivistä levyn oikeaa reunaa pitkin OLEDin oikealle puolelle. BTN ja BAT_ADC nousevat XIAO:n alta vasemman rivin sisäpuolta pitkin. BUZ kulkee napin keskeltä summerille.

## Muiden liittimien pinnit

- **J3 (MPU6050):** 1 +3V3 · 2 GND · 3 SCL · 4 SDA · 5–8 –. Rakennetussa levyssä moduuli on asennettu ylösalaisin, ks. [Piirilevy](03-piirilevy.md#mpun-jalanjälkivirhe-ja-korjaus).
- **J4 (OLED):** 1 GND · 2 +3V3 · 3 SCL · 4 SDA
- **J6 (akku):** 1 VBAT (neliöpadi) · 2 GND
- **J7 (XIAO:n akku):** VBAT · GND

> ⚠️ OLED-moduulien pinnijärjestys vaihtelee valmistajittain (GND-VCC-SCL-SDA tai VCC-GND-SCL-SDA). Tarkista oikean moduulin merkinnät ennen juottamista.

## Virransyöttö

**Akku (J6) → XIAO:n akkupadit (J7) → XIAO:n laturi ja regulaattori → +3V3**

- Akku on kytketty XIAO:n BAT+- ja BAT−-padeihin. XIAO:n laturi (SGM40567) lataa sitä USB-C-portista, ja XIAO:n regulaattori tekee 3,3 V:n jännitteen.
- XIAO:n 3V3-pinni syöttää MPU:ta, OLEDia ja napin ylösvetovastusta.
- Jännitteenjakaja R1/R2 mittaa akun jännitteen suoraan VBAT:sta.
- Samaa USB-C-porttia käytetään lataukseen ja ohjelmointiin, joten koteloon tarvitaan vain yksi aukko.

LP752030-akussa on oma suojapiiri, joka suojaa sitä ylipurkaukselta, ylilataukselta ja oikosululta. Lisäksi ohjelma sammuttaa laitteen 3,30 V:ssa, selvästi ennen kuin suojapiiri katkaisisi virran.

## Miksi kukin osa on piirissä

### Lataus

**Ongelma:** LiPo-akkua pitää ladata hallitusti: ensin vakiovirralla, sitten vakiojännitteellä (4,2 V), kunnes virta pienenee. Liian suuri latausvirta lämmittää akkua, lyhentää sen ikää ja pahimmillaan voi turvottaa sen. Pienille LiPo-akuille suositellaan yleensä enintään 1 C:n latausvirtaa, eli tälle akulle 300 mA.

**Ratkaisu:** XIAO ESP32-C6:n sisäänrakennetun laturin latausvirta on noin 120 mA (0,4 C 300 mAh:n akulle). Lataus tyhjästä täyteen kestää noin 3 tuntia.

**Miksi ei enää TP4056:ta:** TP4056-moduulin latausvirran määrää sen R_PROG-vastus. Moduulin oletusvastus 1,2 kΩ antaa noin 1000 mA (noin 3,3 C), joten se piti vaihtaa 5,1 kΩ:iin (noin 235 mA). Vastus on 0603-kokoa, eikä vaihto onnistunut käsin. XIAO ratkaisi latausvirran ja poisti levyltä kaksi osaa (TP4056-moduulin ja diodin, joka esti ESP:n USB-jännitteen pääsyn akkuun).

### R1 ja R2 – jännitteenjakaja

**Ongelma:** akun jännite (enintään 4,2 V) on suurempi kuin ESP32:n ADC-tulo pystyy luotettavasti mittaamaan. Suora kytkentä antaisi väärän lukeman ja voisi vahingoittaa tuloa.

**Ratkaisu:** kaksi samansuuruista vastusta sarjassa puolittaa jännitteen: U_ADC = U_VBAT × R2 / (R1 + R2) = U_VBAT / 2. Ohjelma kertoo lukeman kahdella saadakseen akun jännitteen ja muuntaa sen akun varausprosentiksi taulukon avulla.

| Akun tila | VBAT | BAT_ADC |
|---|---|---|
| täysi | 4,2 V | 2,1 V |
| nimellinen | 3,7 V | 1,85 V |
| ohjelman sammutusraja | 3,3 V | 1,65 V |

Valmiilla levyllä mitattu arvo oli ladatulla akulla 4,02–4,03 V, mikä on uskottava.

**Miksi 100 kΩ:** jakaja on kytkettynä akkuun koko ajan, myös lepotilassa, ja kuluttaa virtaa I = 4,2 V / 200 kΩ = 21 µA. Pienemmillä vastuksilla (esim. 2 × 10 kΩ) virta olisi kymmenkertainen, 210 µA, ja pelkkä jakaja tyhjentäisi 300 mAh:n akun noin puolessatoista kuukaudessa. 100 kΩ:lla kulutus on niin pieni, ettei sillä ole käytännössä vaikutusta akun kestoon. Haittapuoli on, että jakajan keskipiste on suuri-impedanssinen ja poimii helposti häiriöitä. Siksi BAT_ADC-johdin pidettiin levyllä lyhyenä.

### R3 – ylösvetovastus

**Ongelma:** kun nappia ei paineta, ESP:n BTN-tulo ei ilman vastusta olisi kytketty mihinkään. Tällainen "kelluva" tulo poimii ympäristöstä sähköisiä häiriöitä ja voi lukea satunnaisesti 1 tai 0. Laite voisi silloin käynnistyä, herätä lepotilasta tai aloittaa mittauksen itsestään.

**Ratkaisu:** R3 sitoo tulon +3V3:een, joten levossa tulo on luotettavasti 1 (ylhäällä). Kun nappia painetaan, se kytkee tulon suoraan maahan, ja tulo lukee 0. Vastus rajoittaa painalluksen aikaisen virran arvoon 3,3 V / 100 kΩ = 33 µA. Ulkoinen vastus pitää tulon määriteltynä myös syvässä lepotilassa, joten nappi herättää ESP:n luotettavasti.

### Summerin ohjauspinni

Summeri on aktiivinen: se soi aina, kun sen ohjauspinni on ylhäällä. Latauksen ja ohjelman latauksen aikana ohjelma ei ohjaa GPIO18:aa, pinni kelluu ja summeri voi soida. Tämä on vaaratonta, mutta seuraavaan levyversioon lisätään noin 100 kΩ:n alasvetovastus BUZ:sta GND:hen, jotta summeri pysyy hiljaa aina, kun ohjelma ei ohjaa pinniä.

### Akun kesto (arvio)

Arvio perustuu datalehtien tyypillisiin arvoihin. Todellinen kulutus mitataan valmiista laitteesta.

**Aktiivitila** (radio pois päältä):

| Osa | Virta (tyypillinen) |
|---|---|
| ESP32-C6, prosessori käynnissä | noin 20–30 mA |
| OLED, tekstiä näytöllä | noin 5–10 mA |
| MPU6050, kiihtyvyysanturi ja gyro | noin 4 mA |
| summeri (vain hetkellisesti) | noin 10–30 mA |
| **yhteensä** | **noin 30–45 mA** |

Käyttökelpoinen kapasiteetti on noin 80 % nimellisestä eli noin 240 mAh. Aktiivikäytössä laite toimii siis noin 5–8 tuntia, mikä riittää useisiin harjoituskertoihin yhdellä latauksella.

**Lepotila:** ESP32-C6 kuluttaa syvässä lepotilassa vain mikroampeereja, mutta muut osat ovat edelleen virroissa. Kokonaiskulutukseksi arvioidaan noin 0,1 mA: jännitteenjakaja 21 µA, XIAO:n regulaattorin lepovirta, MPU ja OLED lepotilassa sekä akun suojapiiri. Täysi akku kestää lepotilassa siis muutamia kuukausia. Tämä edellyttää, että ohjelma laittaa MPU:n ja OLEDin lepotilaan ja että moduulien virtaledit poistetaan. Yksikin palava virtaledi kuluttaisi yksinään noin 1–5 mA ja tyhjentäisi akun muutamassa päivässä.

## Suunnitelma v1 (historia): ESP32-C3 Super Mini + TP4056

Piirilevyn versio A jyrsittiin tästä suunnitelmasta, ja sitä käytettiin vain sovitustesteihin.

| J1:n pinni | GPIO | Signaali |
|---|---|---|
| 1 | 5V | +5V (D1:ltä) |
| 2 | GND | GND |
| 3 | 3V3 | +3V3 |
| 4 | GPIO4 | SCL |
| 5 | GPIO3 | BAT_ADC |
| 6 | GPIO2 | SDA |
| 7 | GPIO1 | BUZ |
| 8 | GPIO0 | BTN |

Virransyöttö: akku → TP4056-moduuli (laturi ja suojapiiri) → 1N5817-Schottky-diodi → ESP:n 5V-pinni. Diodi esti ESP:n USB:n 5 V:n pääsyn takaisin akkuun, kun ESP kytkettiin tietokoneeseen ohjelmointia varten.

### Akun suojaus ja BAT−-verkko

Suojapiirillisessä TP4056-moduulissa on kolme osaa: laturi (TP4056), suojapiiri (DW01A) ja kaksi transistoria (8205A). Transistorit ovat **B−:n ja OUT−:n välissä**. Alkuperäisessä v1-kaaviossa sekä B− että OUT− olivat yhteisessä GND-verkossa, jolloin levyn kupari olisi ohittanut transistorit: laite olisi toiminut normaalisti, mutta ilman akun suojausta. Korjauksena akulta B−:aan tehtiin oma **BAT−**-verkko, ja piirin maahan kytkettiin vain OUT−. Sama koski moduulin USB-pään IN−-padia, joka on sisäisesti sama kuin B−. Tämä on kirjattu [opittuihin asioihin](06-opitut-asiat.md#kytkentäkaavio).

## Lähteet

- XIAO ESP32-C6: Seeed Studion wiki ja kytkentäkaavio
- ESP32-C6: Espressifin datalehti (GPIO, LP GPIO, ADC)
- MPU6050: InvenSensen rekisterikartta
- SSD1306: Solomon Systechin datalehti
- TP4056: UMW:n datalehti (v1)
- 1N5817: Vishayn datalehti (v1)
