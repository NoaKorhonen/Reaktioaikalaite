# Reaktioaikalaite

*[English version](README.md)*

Vyötärölle kiinnitettävä laite, joka mittaa pikajuoksijan reaktioajan lähtömerkistä liikkeelle lähtöön. Laite antaa summerilla lähtömerkin satunnaisen viiveen jälkeen ja tunnistaa kiihtyvyysanturilla, milloin juoksija lähtee liikkeelle. Reaktioaika näytetään pienellä OLED-näytöllä.

Laite on tehty omaan harjoitteluun eikä ole kilpailukäyttöön hyväksytty ajanottolaite.

> **Tila (lokakuu 2026):** Piirilevyn versio A on jyrsitty, ja kaikki komponentit mahtuvat paikoilleen. Versiota B suunnitellaan (mm. MPU-moduulin kiinnitysreiät). Ohjelmisto ja kotelo ovat työn alla.

## Toimintaperiaate

1. Pitkä painallus (~2 s) kytkee laitteen päälle tai pois.
2. Lyhyt painallus käynnistää mittauksen. Laite odottaa satunnaisen ajan (1,0–2,5 s) ja antaa sen jälkeen lähtömerkin summerilla.
3. MPU6050 tunnistaa liikkeellelähdön kiihtyvyyden muutoksesta.
4. Reaktioaika (lähtömerkki → liike) näytetään OLED-näytöllä. Näytöllä näkyy myös virran tila ja akun varaus.

Summeri valittiin värinämoottorin sijaan, koska samaa laitetta voi käyttää myös ryhmälähtöjen lähettäjänä harjoituksissa.

## Laitteisto lyhyesti

| Osa | Tehtävä |
|---|---|
| ESP32-C3 Super Mini | mikrokontrolleri |
| GY-521 (MPU6050) | kiihtyvyys- ja gyroanturi, I2C |
| 0,96" OLED (SSD1306) | näyttö, I2C |
| TP4056 (suojapiirillä) | akun lataus USB-C:llä ja akun suojaus |
| LiPo LP752030, 300 mAh | akku |
| aktiivinen piezosummeri | lähtömerkki |
| painonappi | päälle/pois ja mittauksen käynnistys, herätys lepotilasta |
| 1N5817 Schottky-diodi | estää USB:n 5 V:n pääsyn akkuun |
| 2 × 100 kΩ jännitteenjakaja | akun jännitteen mittaus |

Kaikki osat on koottu itse suunnitellulle **yksipuoliselle piirilevylle (47 × 60 mm)**, joka on jyrsitty koulun piirilevyjyrsimellä.

## Dokumentaatio

| Osio | Sisältö |
|---|---|
| [1. Suunnittelun lähtökohdat ja historia](docs/fi/01-suunnittelu-ja-historia.md) | vaatimukset, hylätyt vaihtoehdot, keskeiset päätökset |
| [2. Kytkentäkaavio](docs/fi/02-kytkentakaavio.md) | osat, pinnit, virransyöttö |
| [3. Piirilevy](docs/fi/03-piirilevy.md) | suunnittelusäännöt, jalanjäljet, asettelu, johdotus, versiot |
| [4. Komponentit](docs/fi/04-komponentit.md) | osaluettelo ja mittauslista |
| [5. Kotelo](docs/fi/05-kotelo.md) | mitat ja mekaaniset ratkaisut |
| [6. Opitut asiat](docs/fi/06-opitut-asiat.md) | havainnot ja virheet suunnittelun aikana |
| [7. Jatkokehitys](docs/fi/07-jatkokehitys.md) | monilaiteversio, prototyyppi vs. tuotantoversio |

## Kansiorakenne

```
docs/fi, docs/en   dokumentaatio suomeksi ja englanniksi
hardware/kicad     KiCad-projekti (kytkentäkaavio ja piirilevy)
hardware/bom       osaluettelot
firmware/          ESP32-C3:n ohjelma (Arduino)
images/            kehityskuvat
```

## Työkalut

KiCad (kytkentäkaavio ja piirilevy), Wokwi (simulointi ennen osien tilaamista), Arduino-ympäristö (ohjelmisto), koulun piirilevyjyrsin, 3D-tulostus (kotelo).

## Tekijä

Noa Korhonen, mekatroniikan opiskelija, Oulun yliopisto.

Sähkösuunnittelun käsitteiden selittämisessä ja dokumentaation jäsentelyssä on käytetty apuna tekoälyavustajaa (Claude). Suunnitteluratkaisut, piirilevyn suunnittelu ja valmistus ovat tekijän omia.
