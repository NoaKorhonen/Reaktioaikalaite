# 2. Kytkentäkaavio

[← Takaisin](../../README.fi.md)

Kytkentäkaavio on piirretty KiCadilla (`hardware/kicad/`). ERC (sähköisten sääntöjen tarkistus) menee läpi ilman virheitä.

![Ensimmäinen valmis kytkentäkaavio](../../images/02_kytkentakaavio/16_kaavio_valmis.png)

*Ensimmäinen valmis kytkentäkaavio. Tässä versiossa J5:n pinnit 2 ja 4 (B− ja OUT−) ovat vielä samassa GND-verkossa, ja pinnit ovat alkuperäisessä järjestyksessä. Molemmat korjattiin myöhemmin.*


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

![ESP32-C3 Super Minin pinnit](../../images/02_kytkentakaavio/06_esp32c3_supermini_pinout.png)

*ESP32-C3 Super Minin pinnit.*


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

### D1 – Schottky-diodi

**Ongelma:** ESP:n 5V-pinni on suoraan yhteydessä sen USB-liittimeen. Kun ESP on kytketty tietokoneeseen ohjelmointia varten, 5V-pinnissä on USB:n 5 V. Ilman diodia tämä jännite pääsisi VBAT-linjaa pitkin TP4056:n lähtöön ja akkuun ohi laturipiirin, jolloin akkua "ladattaisiin" hallitsemattomasti.

**Ratkaisu:** diodi päästää virran vain yhteen suuntaan, anodilta katodille eli akulta ESP:lle. USB:n jännite ei pääse takaisin akun puolelle.

**Miksi Schottky:** diodin yli häviää aina jännitettä. Tavallisella piidiodilla (esim. 1N4007) häviö on noin 0,7 V, Schottky-diodilla (1N5817) laitteen virroilla (kymmeniä milliampeereja) noin 0,3 V. Täydestä akusta (4,2 V) ESP:n 5V-pinniin jää noin 3,9 V. ESP:n regulaattori tekee siitä 3,3 V. Kun akun jännite laskee alle noin 3,6 V:n, +3V3-linja laskee hieman alle 3,3 V:n, mutta ESP32-C3 toimii vielä 3,0 V:lla. Piidiodilla raja tulisi vastaan selvästi aiemmin, ja osa akun kapasiteetista jäisi käyttämättä.

### R1 ja R2 – jännitteenjakaja

**Ongelma:** akun jännite (enintään 4,2 V) on suurempi kuin ESP32-C3:n ADC-tulo kestää ja pystyy mittaamaan (noin 0–2,5 V suurimmalla vaimennuksella). Suora kytkentä antaisi virheellisen lukeman ja voisi vaurioittaa tuloa.

**Ratkaisu:** kaksi yhtä suurta vastusta sarjassa jakavat jännitteen puoleen: U_ADC = U_VBAT × R2 / (R1 + R2) = U_VBAT / 2. Ohjelma kertoo lukeman kahdella ja saa akun jännitteen.

| Akun tila | VBAT | BAT_ADC |
|---|---|---|
| täysi | 4,2 V | 2,1 V |
| nimellinen | 3,7 V | 1,85 V |
| käytännössä tyhjä | 3,3 V | 1,65 V |

**Miksi 100 kΩ:** jakaja on kytketty akkuun koko ajan, myös lepotilassa, ja kuluttaa virtaa I = 4,2 V / 200 kΩ = 21 µA. Pienemmillä vastuksilla (esim. 2 × 10 kΩ) virta olisi kymmenkertainen eli 210 µA, ja jakaja yksin tyhjentäisi 300 mAh:n akun noin puolessatoista kuukaudessa. 100 kΩ:n vastuksilla kulutus on niin pieni, että se ei käytännössä vaikuta akun kestoon. Kääntöpuolena jakajan välipiste on korkeaimpedanssinen, joten se poimii helposti häiriöitä. Siksi BAT_ADC-johdin pidettiin levyllä lyhyenä.

### R3 – ylösvetovastus

**Ongelma:** kun nappia ei paineta, ESP:n BTN-tulo ei ilman vastusta olisi kytketty mihinkään. Tällainen "kelluva" tulo poimii ympäristön sähköisiä häiriöitä ja voi lukea satunnaisesti joko 1 tai 0. Laite voisi silloin käynnistyä, herätä lepotilasta tai aloittaa mittauksen itsestään.

**Ratkaisu:** R3 kytkee tulon +3V3:een, joten tulo on lepotilassa varmasti 1 (ylhäällä). Kun nappia painetaan, nappi yhdistää tulon suoraan maahan, ja tulo on 0. Vastus rajoittaa painalluksen aikana kulkevan virran pieneksi: 3,3 V / 100 kΩ = 33 µA. Ulkoinen vastus pitää tulon määriteltynä myös syvässä lepotilassa, jolloin nappi voi herättää ESP:n luotettavasti.

### TP4056 ja R_PROG

**Ongelma:** LiPo-akku pitää ladata hallitusti: ensin vakiovirralla ja lopuksi vakiojännitteellä (4,2 V), kunnes virta pienenee. Liian suuri latausvirta lämmittää akkua, lyhentää sen ikää ja voi pahimmillaan aiheuttaa turpoamisen.

**Ratkaisu:** TP4056-piiri hoitaa latauksen, ja latausvirran määrää PROG-pinnin vastus R_PROG. Datalehden mukaan I ≈ 1200 / R_PROG (mA, kΩ):

| R_PROG | Latausvirta | Suhteessa 300 mAh akkuun |
|---|---|---|
| 1,2 kΩ (moduulin oletus) | noin 1000 mA | noin 3,3 C – liian suuri |
| 5,1 kΩ (vaihdettu) | noin 235 mA | noin 0,8 C – sopiva |

Latausvirta ilmoitetaan usein suhteessa akun kapasiteettiin (C). Pienille LiPo-akuille suositellaan yleensä enintään 1 C:n latausta. Moduulin oletusvirta on mitoitettu isommille akuille, esimerkiksi 1000–2000 mAh:n kennoille, joten se piti pienentää. Lataus 235 mA:llä kestää tyhjästä täyteen noin 1,5–2 tuntia.

Moduulin suojapiiri (DW01A ja 8205A) suojaa akkua ylipurkaukselta, ylilataukselta ja oikosululta. Sen toiminta edellyttää, että akun miinus kulkee transistorien kautta, minkä takia BAT− on oma verkkonsa.

### Akun kesto (arvio)

Arvio perustuu komponenttien datalehtien tyypillisiin arvoihin. Todellinen kulutus mitataan valmiista laitteesta.

**Aktiivitila** (radio pois päältä):

| Osa | Virta (tyypillinen) |
|---|---|
| ESP32-C3, prosessori käynnissä | noin 20–25 mA |
| OLED, tekstiä näytöllä | noin 5–10 mA |
| MPU6050, kiihtyvyys ja gyro | noin 4 mA |
| summeri (vain hetkellisesti) | noin 10–30 mA |
| **yhteensä** | **noin 30–40 mA** |

Käytettävä kapasiteetti on noin 80 % nimellisestä eli noin 240 mAh. Aktiivikäytössä laite toimii siis noin 6–8 tuntia, mikä riittää usean harjoituskerran käyttöön yhdellä latauksella.

**Lepotila:** ESP32-C3:n syvä lepotila kuluttaa vain muutamia mikroampeereja, mutta muut osat ovat edelleen virransyötössä. Kokonaiskulutus on arviolta noin 0,1 mA: jännitteenjakaja 21 µA, ESP-moduulin regulaattorin lepovirta (kymmeniä µA), MPU ja OLED lepotilassa sekä akun suojapiiri. Täysi akku kestää lepotilassa siten noin 2–3 kuukautta. Tämä edellyttää, että ohjelma asettaa MPU:n ja OLEDin lepotilaan ja että moduulien virtaledit on poistettu. Yksi palava virtaledi kuluttaisi yksin noin 1–5 mA ja tyhjentäisi akun muutamassa päivässä.

## Lähteet

- 1N5817: Vishay, datalehti
- TP4056: UMW, datalehti
- SSD1306: Solomon Systech, datalehti
- ESP32-C3: Espressif, datalehti (GPIO, ADC, strapping-pinnit)
