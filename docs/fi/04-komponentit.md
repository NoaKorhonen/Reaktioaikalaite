# 4. Komponentit

[← Takaisin](../../README.fi.md)

## Osaluettelo (prototyyppi, suunnitelma v2)

### Elektroniikka

| Kpl | Osa | Viite | Huomio |
|---|---|---|---|
| 1 | Seeed Studio XIAO ESP32-C6 | J1, J2 | 21 × 17,8 mm, sisäänrakennettu LiPo-laturi (noin 120 mA), USB-C |
| 1 | GY-521 MPU6050 -moduuli | J3 | MPU6050-yhteensopiva klooni (WHO_AM_I 0x72), asennettu ylösalaisin, kiinnitysreiät Ø 3 mm |
| 1 | 0,96" OLED SSD1306, I2C, 4-pinninen | J4 | osoite 0x3C |
| 1 | LiPo Cellevia LP752030, 300 mAh, suojapiirillä | J6 | 7,5 × 20 × 30 mm, johdot juotettu suoraan levyyn |
| 1 | aktiivinen piezosummeri Bestar BPT-14X | BZ1 | Ø 13,8 mm, korkeus 7,5 mm, jalkaväli 7,5–7,6 mm |
| 1 | painonappi 6 × 6 mm, 4 jalkaa | SW1 | |
| 3 | vastus 100 kΩ, 1/4 W, aksiaalinen | R1, R2, R3 | levyä vasten makaavina |
| 1 | urospiikkirima 2,54 mm, 1 × 40 | | moduulit |

### Mekaniikka

| Kpl | Osa | Käyttö |
|---|---|---|
| 1 | 3D-tulostettu kotelo (kotelo v7) | piirilevy, akku, OLED-ikkuna, napin torni, USB-C-aukko |
| 1 | 3D-tulostettu kansi (kansi v5) | sulkee kotelon, vyöklipsin kiinnitys |
| 1 | 3D-tulostettu napin painin (painike v5) | välittää painalluksen SW1:lle |
| 6 | lämpöinsertti M2 × 4 × 3 | 5 kotelon torneissa, 1 kannessa klipsiä varten |
| 5 | ruuvi M2 × 8 ISO 7380 (kupukanta) | kansi → kotelo |
| 4 | nailonruuvi M2 × 8 + mutteri, välikkeet | OLED → piirilevy |
| 2 | ruuvi M3 × 8 + mutteri, välikkeet | MPU → piirilevy |
| 1 | ruuvi M2 × 5 | vyöklipsi → kansi |
| 1 | metallinen jousiklipsi (mittanauhasta) | vyöklipsi |

Levyn kuparipuolta koskettavat kiinnikkeet ovat johtamattomia (nailonia) tai välikkeiden varassa, koska jyrsityn levyn alapinta on paljasta kuparia ilman juotosmaskia.

Vertailun vuoksi hylätyn PCBWay-vaihtoehdon osaluettelo on tallennettu tiedostoon [`hardware/bom/archive/BOM_PCBWay_Community.csv`](../../hardware/bom/archive/BOM_PCBWay_Community.csv).

### Suunnitelman v1 osat, jotka eivät ole enää käytössä

| | |
|---|---|
| ![TP4056 USB-C suojapiirillä](../../images/03_komponentit_ja_tilaus/24_tp4056_usbc_suojapiiri.png) | ![LP752030-akku](../../images/03_komponentit_ja_tilaus/25_akku_LP752030_300mAh.png) |
| *TP4056-moduuli (v1, korvattu XIAO:n laturilla)* | *LP752030-akku, 300 mAh (edelleen käytössä)* |

- ESP32-C3 Super Mini: korvattu XIAO ESP32-C6:lla.
- TP4056 MNK-401 -latausmoduuli ja sen R_PROG-vaihtovastus: korvattu XIAO:n sisäänrakennetulla laturilla.
- 1N5817-Schottky-diodi: ei tarvita XIAO:n kanssa.
- PH2.0-kulmaliittimet akulle: jäivät käyttämättä, koska akun tehdasliitin on JST SY (2,5 mm:n jako) ja johdot juotetaan suoraan levyyn.

Osat valittiin pääosin PS Elektroniikan valikoimasta, ja akku tilattiin muualta. Drooniakku hylättiin, koska siinä ei ole suojapiiriä.

## Oikeiden osien mittaukset

Jalanjäljet tehtiin ensin tuotesivujen mittojen perusteella. Osien saavuttua mitat tarkistettiin:

- [x] **MPU:** kiinnitysreikien keskiöväli noin 15 mm, noin 12,5 mm piikkirimapuolen reunasta, reiät noin Ø 3 mm (M3). Pinnijärjestys osoittautui jalanjäljessä peilikuvaksi ([Piirilevy](03-piirilevy.md#mpun-jalanjälkivirhe-ja-korjaus)).
- [x] **Summeri:** korkeus 7,5 mm. KiCadin 3D-malli (12 × 9,5 mm) ei vastaa oikeaa osaa.
- [x] **Akku:** paksuus 7,5 mm (aiempi noin 6 mm:n arvio oli väärä). Kotelon akkutila on 7,9 mm, joten väliin mahtuu enintään ohut (≤ 0,5 mm) vaahtoteippi.
- [x] **Akun jännitteen mittaus** levyllä: 4,02–4,03 V, uskottava.
- [x] **Sovitustesti versiolla A (v1):** kaikki osat mahtuvat reikiinsä.
- [x] **Kaikki I2C-laitteet vastaavat** kootulla v2-levyllä (0x3C, 0x68).
- [x] **Napin** sisäinen kytkentä: samannumeroiset jalat ovat sisäisesti yhteydessä.
