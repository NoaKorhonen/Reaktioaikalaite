# Reaktioaikalaite

*[English version](README.md)*

Vyötärölle kiinnitettävä laite, joka mittaa pikajuoksijan reaktioajan lähtömerkistä liikkeelle lähtöön. Laite antaa summerilla lähtömerkin satunnaisen viiveen jälkeen ja tunnistaa kiihtyvyysanturilla, milloin juoksija lähtee liikkeelle. Reaktioaika näytetään pienellä OLED-näytöllä.

Laite on tehty omaan harjoitteluun eikä ole kilpailukäyttöön hyväksytty ajanottolaite. Tulokset kuvaavat kehitystä, eivät virallista reaktioaikaa: lantiolta mitattu liike alkaa myöhemmin kuin lähtötelineiden voima-anturien havaitsema liike.

![Reaktioaikalaite: kotelon 3D-malli](images/06_kotelo/58_kotelo_kansi_edesta.png)

*Kotelon 3D-malli ([katso selaimessa](hardware/cad/reaktioaikalaite_kokoonpano.stl)).*

> **Tila (16.10.2026):**
> - Piirilevyn **versio A** on jyrsitty, ja sillä tehtiin sovitustesti: kaikki komponentit mahtuvat paikalleen. Moduuleja ei juoteta versioon A.
> - **Versio B** on suunniteltu ja DRC:n mukaan puhdas (MPU:n M3-kiinnitysreiät, TP4056:n tukipadit, paperitestillä korjatut padien paikat). Jyrsintä on suunniteltu seuraavalle koululla käynnille.
> - Ohjelmiston **V1-logiikka** toimii Wokwi-simulaattorissa. Pinnit päivitetään piirilevyn mukaisiksi.
> - **Kotelon** 3D-malli (pohja, kansi, vyöklipsi, nailonkiinnikkeet) on valmis ja koottu piirilevyn kanssa SolidWorksissa (17.10.2026). Tulostamatta.

## Toimintaperiaate

1. Pitkä painallus (~2 s) kytkee laitteen päälle tai pois.
2. Lyhyt painallus aloittaa mittauksen, ja laite kuittaa sen lyhyellä piippauksella.
3. **8 sekunnin** valmistautumisaika, jonka aikana juoksija asettuu lähtöasentoon.
4. **"Valmiit"-äänimerkki.**
5. Satunnainen viive **2,5–4 s**, jotta lähtöä ei voi ennakoida.
6. **Lähtömerkki.** Ajanotto alkaa samalla hetkellä.
7. MPU6050 tunnistaa liikkeellelähdön, kun kokonaiskiihtyvyys poikkeaa lepotasosta yli kynnysarvon (aluksi 3,0 m/s², kalibroidaan oikealla laitteella).
8. Reaktioaika näytetään millisekunteina OLED-näytöllä.

Summeri valittiin värinämoottorin sijaan, koska samaa laitetta voi käyttää myös ryhmälähtöjen lähettäjänä harjoituksissa.

## Laitteisto lyhyesti

| Osa | Tehtävä |
|---|---|
| ESP32-C3 Super Mini | mikrokontrolleri |
| GY-521 (MPU6050) | kiihtyvyys- ja gyroanturi, I2C |
| 0,96" OLED (SSD1306) | näyttö, I2C |
| TP4056 MNK-401 (USB-C, suojapiiri) | akun lataus ja suojaus |
| LiPo LP752030, 300 mAh | akku |
| aktiivinen piezosummeri Bestar BPT-14X | lähtömerkki |
| painonappi 6 × 6 mm | päälle/pois ja mittauksen käynnistys, herätys lepotilasta |
| 1N5817 Schottky-diodi | estää USB:n 5 V:n pääsyn akkuun |
| 2 × 100 kΩ jännitteenjakaja | akun jännitteen mittaus |

Kaikki osat on koottu itse suunnitellulle **yksipuoliselle piirilevylle (47 × 60 mm)**, joka on jyrsitty koulun piirilevyjyrsimellä. Maadoitus on toteutettu kuparitäytöllä, eikä levyllä ole hyppylankoja.

## Dokumentaatio

| Osio | Sisältö |
|---|---|
| [1. Suunnittelun lähtökohdat ja historia](docs/fi/01-suunnittelu-ja-historia.md) | aikajana, vaatimukset, hylätyt vaihtoehdot, keskeiset päätökset |
| [2. Kytkentäkaavio](docs/fi/02-kytkentakaavio.md) | osat, pinnit, virransyöttö ja akun suojaus |
| [3. Piirilevy](docs/fi/03-piirilevy.md) | suunnittelusäännöt, oma TP4056-jalanjälki, johdotus, kuparitäyttö, versiot A ja B |
| [4. Komponentit](docs/fi/04-komponentit.md) | osaluettelo, ostettavat ja tarkistettavat asiat |
| [5. Kotelo](docs/fi/05-kotelo.md) | CAD-kokoonpano, kiinnitykset, nappi, vyöklipsi, mitat |
| [6. Opitut asiat](docs/fi/06-opitut-asiat.md) | havainnot ja virheet suunnittelun aikana |
| [7. Jatkokehitys](docs/fi/07-jatkokehitys.md) | monilaiteversio, prototyyppi vs. tuotantoversio |
| [Ohjelmisto](firmware/README.md) | toiminta, tilakone, pinnit |

## Kansiorakenne

```
docs/fi, docs/en   dokumentaatio suomeksi ja englanniksi
hardware/kicad     KiCad-projekti (kytkentäkaavio, piirilevy, oma jalanjälkikirjasto)
hardware/bom       osaluettelot
hardware/cad       kotelon ja kokoonpanon 3D-mallit
firmware/          ESP32-C3:n ohjelma (Arduino)
images/            kehityskuvat
```

## Työkalut

KiCad (kytkentäkaavio ja piirilevy), Wokwi (simulointi ennen osien hankkimista), Arduino-ympäristö (ohjelmisto), koulun piirilevyjyrsin, SolidWorks (kotelo ja kokoonpano), 3D-tulostus.

## Tekijä

Noa Korhonen, mekatroniikan opiskelija, Oulun yliopisto.

Projektissa on käytetty tekoälyavustajaa tiedonhakuun, sähkösuunnittelun käsitteiden opetteluun ja suunnitelmien tarkistamiseen sekä työvaiheiden nopeuttamiseen, kuten ohjelmakoodin, apuna käytettyjen 3D-mallien ja dokumentaation luonnosteluun. Projektin ideointi, suunnitteluratkaisut, piirilevyn suunnittelu ja valmistus sekä CAD-työ ovat tekijän omia.
