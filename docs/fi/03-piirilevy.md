# 3. Piirilevy

[← Takaisin](../../README.fi.md)

Levy on 47 × 60 mm:n kokoinen yksipuolinen piirilevy, joka jyrsitään koulun piirilevyjyrsimellä. Kaikki komponentit ovat läpiladottavia, ja johtimet ovat vain alapinnalla (B.Cu).

## Suunnittelusäännöt

Säännöt perustuvat jyrsimen ominaisuuksiin ja professorin antamaan rajaan (johdin vähintään 0,5 mm).

| Asetus | Arvo |
|---|---|
| Kuparikerrokset | 2 määritelty, käytössä vain B.Cu |
| Eristysväli | 0,4 mm |
| Pienin johdinleveys | 0,5 mm |
| Oletusjohdin (Default) | 0,6 mm |
| Virtajohtimet (verkkoluokka Virta) | 1,0 mm: GND, +3V3, +5V, /VBAT, /BAT+ |
| Pienin poraus | 0,8 mm |
| Rengasleveys | 0,35 mm |
| Piikkirimojen padit | 1,7 mm / reikä 1,0 mm |

Huom: KiCad antaa nimiöillä nimetyille verkoille etuliitteen "/" (esim. `/BAT+`). Tämä on otettava huomioon verkkoluokkia määritettäessä.

## Jalanjäljet

| Osa | Jalanjälki |
|---|---|
| J1, J2 (ESP) | PinHeader_1x08, rivien väli 15,24 mm, pinni 1 USB-päässä |
| J3 (MPU) | PinHeader_1x08 |
| J4 (OLED) | PinHeader_1x04 |
| J5 (TP4056) | PinHeader_1x04 (paikanpitäjä) |
| J6 (akku) | PinHeader_1x02 |
| BZ1 | Buzzer_12x9.5RM7.6 (summeri Ø13,8 mm, jalkaväli 7,5 mm) |
| SW1 | SW_PUSH_6mm |
| D1 | DO-41 P7.62 |
| R1–R3 | DIN0207 P7.62 |
| Kiinnitys | 3 × MountingHole_2.2mm_M2 + OLEDin 4 reikää |

Moduulien jalanjäljet näyttävät vain piikkirimat. Moduulien todelliset ulkomitat piirrettiin siksi apuviivoiksi, jotta päällekkäisyydet ja kotelon mitat näkyvät.

## Asettelu

Koordinaatit on mitattu ruudukon origosta, joka on levyn vasen yläkulma. Piikkirimojen kohdalla koordinaatti on pinnin 1 paikka.

| Osa | X (mm) | Y (mm) |
|---|---|---|
| J1 (ESP vasen rivi) | 29,88 | 9,36 |
| J2 (ESP oikea rivi) | 45,12 | 9,36 |
| J4 (OLED) | 26,00 | 10,19 |
| J3 (MPU, vaakasuunnassa) | 2,11 | 29,77 |
| J5 (TP4056) | 28,19 | 33,50 |
| R1 / R2 | 42,00 / 45,50 | 33,00 |
| D1 / R3 | 42,00 / 45,50 | 44,00 |
| BZ1 (keskipiste) | ~7,5 | ~52,5 |
| SW1 (keskipiste) | ~19 | ~49,5 |
| OLEDin reiät | 2,50 / 25,50 | 2,85 / 25,15 |
| Levyn kiinnitysreiät | (43,5; 3,5), (17,5; 57), (44; 56,5) | |

Asettelu kehittyi useassa vaiheessa:
1. Osat tuotiin levylle ja päällekkäisyydet poistettiin.
2. Osat järjestettiin kahteen sarakkeeseen.
3. Summeri siirrettiin levylle, jolloin levyä piti pidentää 58 → 60 mm.
4. Akkuliitin siirrettiin akun puolelle.
5. Tarkka sijoittelu tehtiin *Sijoita suhteessa* -toiminnolla (Shift+P) ruudukon origon suhteen.
6. Hienosäätö: J2:n varoalue meni levyn reunan yli, joten ESP:tä siirrettiin 0,5 mm vasemmalle. Lisäksi vastukset käännettiin oikein päin ja sarakkeiden väliksi asetettiin 3,5 mm, jotta varoalueet eivät mene päällekkäin.

DRC ei anna virheitä. Silkkipainovaroituksilla ei ole merkitystä jyrsitylle levylle.

## Johdotus

Yksipuolisella levyllä johtimet eivät voi risteytä, joten johdotus vaati suunnittelua:

- Piikkirimojen padien väliin ei mahdu johdinta (väli 0,84 mm), joten johtimet kulkevat rivien päiden kautta.
- Moduulien alla olevaa aluetta voi käyttää johtimille, koska moduulit ovat piikkirimojen varassa levyn yläpuolella.
- Johtimia ei viedä kiinnitysreikien varoalueille eikä ESP:n antennin alle.

Keinot risteysten välttämiseen:
- Saman verkon padit voi yhdistää missä järjestyksessä tahansa.
- Johdin voi kulkea vastuksen tai diodin padien välistä, jolloin komponentti toimii "siltana" (padien väli on noin 5–6 mm).
- Ahtaissa kohdissa voi käyttää paikallisesti 0,6 mm johdinta.
- ESP32-C3:n I2C- ja digitaalipinnit voi määrittää ohjelmassa. Pinnin vaihtaminen voi siis poistaa risteyksen, jos muutos tehdään sekä kaavioon että ohjelmaan.
- Viimeisenä keinona voi käyttää 1–2 hyppylankaa.

Akun liitin J6 sijoitettiin J5:n yläpuolelle, jolloin BAT+-johdin on vain noin 3 mm pitkä. Ensimmäinen BAT+-johdin kiersi OLEDin ympäri ja muodosti "muurin", joka esti muita johtimia.

## Versiot

| Versio | Tila | Huomiot |
|---|---|---|
| A | jyrsitty lokakuussa 2026 | kaikki komponentit mahtuvat paikalleen |
| B | suunnitteilla | mm. MPU-moduulin kiinnitysreiät |

Ennen jyrsintää kannattaa tehdä paperitesti: B.Cu- ja Edge.Cuts-kerrokset tulostetaan mittakaavassa 1:1, ja komponenttien piikit työnnetään paperin läpi.
