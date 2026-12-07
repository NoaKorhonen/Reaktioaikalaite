# Reaktioaikalaite

*[English version](README.md)*

Vyötärölle kiinnitettävä laite, joka mittaa pikajuoksijan reaktioajan lähtömerkistä liikkeelle lähtöön. Laite antaa summerilla lähtömerkin satunnaisen viiveen jälkeen ja tunnistaa kiihtyvyysanturilla, milloin juoksija lähtee liikkeelle. Reaktioaika näytetään pienellä OLED-näytöllä.

Laite on tehty omaan harjoitteluun eikä ole kilpailukäyttöön hyväksytty ajanottolaite. Tulokset kuvaavat kehitystä, eivät virallista reaktioaikaa: lantiolta mitattu liike alkaa myöhemmin kuin lähtötelineiden voima-anturien havaitsema liike.

![Reaktioaikalaite: kotelon 3D-malli](images/06_kotelo/58_kotelo_kansi_edesta.png)

*Kotelon varhainen konseptimalli ([katso selaimessa](hardware/cad/reaktioaikalaite_kokoonpano.stl)). Lopullinen kotelo on mallinnettu alusta alkaen SolidWorksissa, ks. [Kotelo](docs/fi/05-kotelo.md).*

> **Tila (7.12.2026): ensimmäinen toimiva prototyyppi koottu**
>
> Ensimmäinen kokonainen prototyyppi koottiin **30.11.2026**: itse suunniteltu ja itse jyrsitty piirilevy kaikkine moduuleineen, akku sekä 3D-tulostettu kotelo.
>
> - **Elektroniikka:** kaikki osat toimivat jyrsityllä levyllä (XIAO ESP32-C6, MPU6050, OLED, nappi, summeri, akun jännitteen mittaus). Testauksessa löytynyt MPU:n jalanjälkivirhe korjattiin asentamalla moduuli ylösalaisin ([Piirilevy](docs/fi/03-piirilevy.md#mpun-jalanjälkivirhe-ja-korjaus)).
> - **Ohjelmisto:** virranhallinta (päälle/pois, syvä lepotila, akun varaus, alijännitesammutus) toimii laitteessa. Reaktiomittauksen ohjelma on valmis ja testataan laitteessa; liikekynnys kalibroidaan oikeissa lähdöissä.
> - **Kotelo:** piirilevy ja kansi asettuvat paikoilleen suunnitellusti, ja kaikki ruuvit kiinnittyvät lämpöinsertteihin oikein.
>
> **Prototyypin tunnetut ongelmat:**
> 1. **OLED-näyttö ei ole vielä kohdallaan ikkunassaan.** Näyttö on siirtynyt kotelon ikkunaan nähden. Ikkunan paikka on korjattu kotelon seuraavaan versioon (v7).
> 2. **Napin painin jää puristukseen painettaessa.** Syy on painimen laippa, joka on paksumpi kuin kytkimen ja ohjaustornin välinen tila. Ohuempi laippa ja mitoitettu välys on mallinnettu (painike v5).
>
> Molemmat korjaukset varmistetaan seuraavalla tulosteella. Ks. [Kotelo: tunnetut ongelmat](docs/fi/05-kotelo.md#prototyypin-tunnetut-ongelmat).

## Toimintaperiaate

1. Pitkä painallus (~2 s) kytkee laitteen päälle tai pois. Käyttämättömänä laite sammuu itsestään 5 minuutin kuluttua.
2. Tuplapainallus aloittaa mittaussarjan.
3. **10 sekuntia** aikaa asettua lähtöasentoon, sitten **"Paikoillenne"**-merkki.
4. 5 sekunnin kuluttua **"Valmiit"**-merkki. Seuraavan sekunnin aikana juoksija nousee valmiit-asentoon, ja sen lopussa laite tallentaa lepoasennon.
5. Satunnainen viive **1,0–2,5 s**, jotta lähtöä ei voi ennakoida. Liike viiveen aikana on varaslähtö.
6. **Lähtömerkki** (300 ms:n piippaus). Ajanotto alkaa samalla hetkellä.
7. MPU6050 tunnistaa liikkeellelähdön ensimmäisenä poikkeamana lepoasennosta, joka ylittää kynnyksen (aluksi 0,25 g, kalibroidaan oikeissa lähdöissä). Alle 100 ms:n reaktio näytetään varaslähtönä.
8. Reaktioaika näytetään millisekunteina OLED-näytöllä.

Summeri valittiin värinämoottorin sijaan, koska samaa laitetta voi käyttää myös ryhmälähtöjen lähettäjänä harjoituksissa.

## Laitteisto lyhyesti

| Osa | Tehtävä |
|---|---|
| Seeed Studio XIAO ESP32-C6 | mikrokontrolleri, sisäänrakennettu LiPo-laturi, USB-C lataukseen ja ohjelmointiin |
| GY-521 (MPU6050-yhteensopiva) | kiihtyvyys- ja gyroanturi, I2C |
| 0,96" OLED (SSD1306) | näyttö, I2C |
| LiPo LP752030, 300 mAh, suojapiirillä | akku, johdot juotettu suoraan levyyn |
| aktiivinen piezosummeri Bestar BPT-14X | lähtömerkki |
| painonappi 6 × 6 mm | päälle/pois ja mittauksen käynnistys, herätys lepotilasta |
| 2 × 100 kΩ jännitteenjakaja | akun jännitteen mittaus |
| 100 kΩ ylösvetovastus | napin tulo |

Kaikki osat on koottu itse suunnitellulle **yksipuoliselle piirilevylle (47 × 60 mm)**, joka on jyrsitty koulun piirilevyjyrsimellä. Maadoitus on toteutettu kuparitäytöllä, eikä levyllä ole hyppylankoja. Kotelo (52,5 × 85 × 17,8 mm) on itse suunniteltu SolidWorksissa ja 3D-tulostettu. Siinä on lämpöinsertit ja metallinen jousiklipsi vyötärökiinnitystä varten.

## Dokumentaatio

| Osio | Sisältö |
|---|---|
| [1. Suunnittelun lähtökohdat ja historia](docs/fi/01-suunnittelu-ja-historia.md) | aikajana, vaatimukset, hylätyt vaihtoehdot, keskeiset päätökset |
| [2. Kytkentäkaavio](docs/fi/02-kytkentakaavio.md) | osat, pinnit, virransyöttö, lataus ja akun mittaus |
| [3. Piirilevy](docs/fi/03-piirilevy.md) | suunnittelusäännöt, johdotus, kuparitäyttö, versiot, MPU:n jalanjäljen korjaus, käyttöönottotestit |
| [4. Komponentit](docs/fi/04-komponentit.md) | osaluettelo, kiinnikkeet, oikeiden osien tarkistukset |
| [5. Kotelo](docs/fi/05-kotelo.md) | oma SolidWorks-suunnittelu, kiinnitykset, nappi, vyöklipsi, mitat, tunnetut ongelmat |
| [6. Opitut asiat](docs/fi/06-opitut-asiat.md) | havainnot ja virheet suunnittelun ja käyttöönoton aikana |
| [7. Jatkokehitys](docs/fi/07-jatkokehitys.md) | seuraava versio, monilaiteversio, prototyyppi vs. tuotantoversio |
| [Ohjelmisto](firmware/README.md) | mittaussarja, virranhallinta, pinnit, testiohjelmat |

## Kansiorakenne

```
docs/fi, docs/en   dokumentaatio suomeksi ja englanniksi
hardware/kicad     KiCad-projekti (kytkentäkaavio, piirilevy, oma jalanjälkikirjasto)
hardware/bom       osaluettelot
hardware/cad       kotelon ja kokoonpanon 3D-mallit
firmware/          ESP32:n ohjelma (Arduino)
images/            kehityskuvat
```

## Työkalut

KiCad (kytkentäkaavio ja piirilevy), Wokwi (simulointi ennen osien hankkimista), Arduino IDE ja Espressifin ESP32-ydin (ohjelmisto), koulun piirilevyjyrsin, SolidWorks (kotelo ja kokoonpano), FDM-3D-tulostus.

## Tekijä

Noa Korhonen, mekatroniikan opiskelija, Oulun yliopisto.

Projektissa on käytetty tekoälyavustajaa tiedonhakuun, sähkösuunnittelun käsitteiden opetteluun ja suunnitelmien tarkistamiseen sekä työvaiheiden nopeuttamiseen, kuten ohjelmakoodin, apuna käytettyjen 3D-mallien ja dokumentaation luonnosteluun. Projektin ideointi, suunnitteluratkaisut, piirilevyn suunnittelu ja valmistus, kotelon suunnittelu sekä kokoonpano ja testaus ovat tekijän omia.
