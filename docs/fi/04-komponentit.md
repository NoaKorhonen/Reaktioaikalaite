# 4. Komponentit

[← Takaisin](../../README.fi.md)

## Osaluettelo

| Määrä | Osa | Viite | Huom. |
|---|---|---|---|
| 1 | ESP32-C3 Super Mini (perusversio, ei Plus) | J1, J2 | |
| 1 | GY-521 MPU6050 -moduuli | J3 | |
| 1 | 0,96" OLED SSD1306, I2C, 4 pinniä | J4 | |
| 1 | TP4056 USB-C -latausmoduuli suojapiirillä | J5 | R_PROG vaihdetaan 5,1 kΩ:ksi |
| 1 | LiPo LP752030, 300 mAh | J6 | |
| 1 | aktiivinen piezosummeri Ø13,8 mm, jalkaväli 7,5 mm | BZ1 | |
| 1 | painonappi 6 × 6 mm | SW1 | |
| 1 | 1N5817 Schottky-diodi | D1 | |
| 3 | vastus 100 kΩ | R1, R2, R3 | |
| 1 | vastus 5,1 kΩ | TP4056:n R_PROG | |
| – | piikkirimat | | |
| 4 + | M2×10-ruuvit, mutterit, ~2,5 mm välikkeet | | OLEDin kiinnitys |

Osat valittiin PS Elektroniikan valikoimasta. Akkuvaihtoehdoista hylättiin drooniakku, koska siinä ei ole suojapiiriä.

Vertailun vuoksi hylätyn PCBWay-vaihtoehdon osaluettelo on tallennettu: [`hardware/bom/archive/BOM_PCBWay_Community.csv`](../../hardware/bom/archive/BOM_PCBWay_Community.csv).

## Mittauslista osien saavuttua

Jalanjäljet ja asettelu tehtiin tuotesivujen mittojen perusteella. Ennen lopullista levyä mitat tarkistetaan työntömitalla:

- [ ] ESP: rivien väli, pinnin 1 paikka (USB-päässä), USB-liittimen ulkonema reunasta
- [ ] MPU: piikkiriman paikka moduulin reunasta, kiinnitysreiät
- [ ] OLED: pinnijärjestys (GND-VCC vai VCC-GND), kiinnitysreikien väli ja halkaisija (M2 vai M1,6), lasin ja aktiivisen kuva-alueen (noin 21,74 × 10,86 mm) paikka
- [ ] TP4056: padien (B+, B−, OUT+, OUT−) paikat ja välit, ulkomitat, USB-C:n paikka
- [ ] Summeri: korkeus, jalkojen väli, napaisuus
- [ ] Nappi: jalkojen väli ja korkeus
- [ ] Akku: ulkomitat ja johtojen värit
