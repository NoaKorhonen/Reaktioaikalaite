# 4. Komponentit

[← Takaisin](../../README.fi.md)

## Osaluettelo

| | |
|---|---|
| ![TP4056 USB-C suojapiirillä](../../images/03_komponentit_ja_tilaus/24_tp4056_usbc_suojapiiri.png) | ![Akku LP752030](../../images/03_komponentit_ja_tilaus/25_akku_LP752030_300mAh.png) |
| *TP4056-moduuli (USB-C, suojapiiri)* | *Akku LP752030, 300 mAh* |


| Määrä | Osa | Viite | Huom. |
|---|---|---|---|
| 1 | ESP32-C3 Super Mini (perusversio, ei Plus) | J1, J2 | 22,5 × 18 mm, rivien väli 15,24 mm |
| 1 | GY-521 MPU6050 -moduuli | J3 | n. 20,5 × 15,5 mm, kiinnitysreiät Ø 3 mm |
| 1 | 0,96" OLED SSD1306, I2C, 4 pinniä | J4 | tarkista pinnijärjestys |
| 1 | TP4056 MNK-401, USB-C, suojapiiri (DW01A + 8205A) | J5 | n. 17,4 × 28 mm; R_PROG vaihdetaan |
| 1 | LiPo LP752030, 300 mAh, suojapiirillä | J6 | n. 30 × 20 × 7,5 mm |
| 1 | aktiivinen piezosummeri Bestar BPT-14X | BZ1 | Ø 13,8 mm, korkeus 7,5 mm, jalkaväli 7,5–7,6 mm |
| 1 | painonappi 6 × 6 mm, 4 jalkaa | SW1 | |
| 1 | 1N5817 Schottky-diodi | D1 | |
| 3 | vastus 100 kΩ, 1/4 W | R1, R2, R3 | |
| 1 | vastus 5,1 kΩ | TP4056:n R_PROG | korvaa moduulin 1,2 kΩ:n vastuksen (merkintä "122") |
| 1 | urospiikkirima 2,54 mm, 1 × 40 | | moduulit + 6 yksittäistä piikkiä TP4056:lle |
| 2 | M3 × 10 -ruuvi ja -mutteri, nailonia | | MPU:n kiinnitys |
| 7 | M2 × 10 -ruuvi ja -mutteri | | OLED ja levyn kiinnitys |
| – | välikkeet n. 2,5 mm | | 3D-tulostetaan (OLED M2, MPU M3) |

Osat valittiin PS Elektroniikan valikoimasta, ja akku tilattiin muualta. Akkuvaihtoehdoista hylättiin drooniakku, koska siinä ei ole suojapiiriä. Akun johtimet katkaistaan yksi kerrallaan, jotta ne eivät oikosulje toisiaan.

**R_PROG-vaihto:** moduulin latausvirran asettava vastus on kytketty TP4056-piirin PROG-pinniin (pinni 2). 5,1 kΩ:n arvo tarkistetaan yleismittarilla ennen juottamista. SMD-koko on 0603 tai 0805, mutta myös läpiladottava vastus käy.

Vertailun vuoksi hylätyn PCBWay-vaihtoehdon osaluettelo on tallennettu: [`hardware/bom/archive/BOM_PCBWay_Community.csv`](../../hardware/bom/archive/BOM_PCBWay_Community.csv).

## Mittaukset fyysisistä osista

Jalanjäljet tehtiin aluksi tuotesivujen mittojen perusteella. Osien saavuttua mitat tarkistettiin:

- [x] **TP4056 MNK-401:** padien järjestys (OUT−, B−, B+, OUT+), padien paikat kuvan ja viivaimen avulla, USB-pään tukipadit ja paperitesti. Padien paikat korjattiin.
- [x] **MPU:** kiinnitysreikien keskiöväli noin 15 mm, etäisyys piikkiriman puoleisesta reunasta noin 12,5 mm, reiät Ø noin 3 mm (M3).
- [x] **Summeri:** korkeus 7,5 mm. KiCadin 3D-malli (12 × 9,5 mm) ei vastaa oikeaa osaa.
- [x] **Sovitustesti versiolla A:** kaikki osat mahtuvat reikiinsä.
- [ ] **OLED:** pinnijärjestys (GND-VCC vai VCC-GND) moduulin merkinnöistä
- [ ] **Piirilevyaihion paksuus** (oletus 1,6 mm)
- [ ] **Akku:** ulkomitat ja johtojen värit
- [ ] **Napin** sisäinen kytkentä yleismittarilla: samannumeroiset jalat 0 Ω
