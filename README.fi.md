# Reaktioaikalaite

*[English version](README.md)*

Vyötärölle kiinnitettävä laite, joka mittaa pikajuoksijan reaktioajan lähtömerkistä liikkeelle lähtöön. Laite antaa lähtökomennot ja lähtömerkin summerilla satunnaisen viiveen jälkeen, tunnistaa liikkeellelähdön kiihtyvyysanturilla ja näyttää reaktioajan OLED-näytöllä.

Projekti on suunniteltu ja rakennettu kokonaan itse syksyn 2026 aikana: kytkentäkaavio ja piirilevy KiCadissa, levyn jyrsintä ja juottaminen, kotelo SolidWorksissa ja 3D-tulostettuna sekä sulautettu ohjelmisto Arduino-ympäristössä. Projekti on nyt **loppuvaiheessa**: ensimmäinen kokonainen prototyyppi koottiin 30.11.2026, ja viimeiset mekaaniset korjaukset on mallinnettu.

Laite on tehty omaan harjoitteluun eikä ole kilpailukäyttöön hyväksytty ajanottolaite. Lantiolta mitattu liike alkaa myöhemmin kuin lähtötelineiden voima-anturien havaitsema liike, joten tulokset kuvaavat omaa kehitystä, eivät virallista reaktioaikaa.

| | |
|---|---|
| ![Valmis laite kotelossaan, OLED päällä](images/07_syksy_2026/69_valmis_kotelo_edesta.jpg) | ![Valmis kotelo sivulta, metallinen vyöklipsi](images/07_syksy_2026/70_valmis_kotelo_sivulta_klipsi.jpg) |
| *Koottu laite: OLED-ikkuna, nappi ja summerin ääniaukot* | *Sivuprofiili ja metallinen vyöklipsi* |
| ![Koottu piirilevy: XIAO ESP32-C6, MPU6050, OLED, summeri, nappi ja akku](images/07_syksy_2026/67_koottu_piirilevy_ja_akku.jpg) | ![Jyrsitty piirilevy ja 3D-tulostettu kotelo](images/07_syksy_2026/68_jyrsitty_levy_ja_tulostettu_kotelo.jpg) |
| *Koottu piirilevy ja akku* | *Jyrsitty levy kuparipuolelta sekä tulostettu kotelo ja kansi* |

## Projektin kohokohdat

| Osa-alue | Mitä tehtiin |
|---|---|
| **Elektroniikka** | Oma yksipuolinen 47 × 60 mm:n piirilevy, jyrsitty ja juotettu itse. Ei hyppylankoja: risteykset vältetty pinnien vaihdolla ja komponenttien käytöllä siltoina. |
| **Mekaniikka** | Oma kotelo SolidWorksissa (52,5 × 85 × 17,8 mm), lämpöinsertit, metallinen jousiklipsi, koko kokoonpanon törmäys- ja välystarkistus ennen tulostusta. |
| **Sulautettu ohjelmisto** | Virranhallinta syvällä lepotilalla, akun valvonta, mittaussarja varaslähtövalvonnalla, IMU:n rekisterit luettu suoraan ilman kirjastoa. |
| **Testaus ja vianetsintä** | Vaiheittainen käyttöönotto testiohjelmilla (T01–T04). Peilikuvana ollut anturin jalanjälki löydettiin poissulkemalla ja korjattiin ilman uutta levyä. |

## Toimintaperiaate

1. Pitkä painallus (~2 s) kytkee laitteen päälle tai pois. Käyttämättömänä laite sammuu 5 minuutin kuluttua.
2. Tuplapainallus aloittaa mittaussarjan: 10 s asettumisaika → **"Paikoillenne"** → 5 s → **"Valmiit"**.
3. Sekunnin nostoajan lopussa laite tallentaa lepoasennon.
4. Satunnainen viive **1,0–2,5 s**, jonka aikana liike on varaslähtö.
5. **Lähtömerkki** (300 ms), ajanotto alkaa.
6. Reaktio = ensimmäinen poikkeama lepoasennosta yli kynnyksen (aluksi 0,25 g). Alle 100 ms on varaslähtö.
7. Reaktioaika näytetään millisekunteina OLED-näytöllä.

Summeri valittiin värinämoottorin sijaan, jotta samaa laitetta voi käyttää myös ryhmälähtöjen lähettäjänä.

## Järjestelmän arkkitehtuuri

```
LiPo 300 mAh ──► XIAO ESP32-C6 (laturi + regulaattori) ──► 3,3 V
                      │  I2C (400 kHz)
                      ├──► MPU6050  ±8 g, 1 kHz   (liikkeen tunnistus)
                      ├──► OLED SSD1306           (komennot, tulos)  
                      ├──◄ painonappi + 100 kΩ ylösveto (herätys lepotilasta)
                      ├──► aktiivinen summeri     (lähtökomennot)
                      └──◄ jännitteenjakaja 2 × 100 kΩ (akun jännite)
```

| Osa | Tehtävä | Muutos alkuperäiseen |
|---|---|---|
| Seeed Studio XIAO ESP32-C6 | mikrokontrolleri, LiPo-laturi, USB-C lataukseen ja ohjelmointiin | **Vaihdettu** ESP32-C3 Super Ministä + TP4056-moduulista: TP4056:n latausvirtaa ei saatu käsin pienennettyä 300 mAh:n akulle sopivaksi. XIAO:n oma laturi on valmiiksi noin 120 mA (0,4 C). |
| GY-521 (MPU6050-yhteensopiva) | kiihtyvyys- ja gyroanturi | ennallaan; asennettu ylösalaisin jalanjälkivirheen vuoksi |
| 0,96" OLED SSD1306 | näyttö | ennallaan |
| LiPo LP752030, 300 mAh, suojapiirillä | akku | ennallaan; liitin **korvattu** suoralla juotoksella (iskunkestävyys, korkeus) |
| aktiivinen piezosummeri Bestar BPT-14X | lähtömerkki | ennallaan |
| painonappi 6 × 6 mm | päälle/pois, mittaus, herätys | ennallaan |
| 3 × 100 kΩ | jännitteenjakaja ja ylösveto | **vaihdettu** 1206-pintaliitoksista läpiladottaviin (helpompi juottaa jyrsittyyn levyyn) |
| 1N5817-diodi | – | **poistettu**: tarpeeton XIAO:n kanssa |

Lisää: [Kytkentäkaavio](docs/fi/02-kytkentakaavio.md) · [Komponentit](docs/fi/04-komponentit.md)

## Piirilevy

- Yksipuolinen FR-4, 47 × 60 mm, jyrsitty koulun piirilevyjyrsimellä. Kaikki johtimet alapuolen kuparissa, maadoitus kuparitäytöllä.
- Säännöt jyrsimen mukaan: johdin vähintään 0,5 mm, eristysväli 0,4 mm, virtajohtimet 1,0 mm.
- Antennin alla kieltoalue tulevaa monilaiteversiota varten.

| Suunnitelma | Versio | Tila |
|---|---|---|
| v1 (ESP32-C3 + TP4056) | A | jyrsitty 10/2026, sovitustesti |
| v1 | B | suunniteltu, korvattiin v2:lla |
| **v2 (XIAO ESP32-C6)** | **A** | **jyrsitty ja koottu 11/2026, prototyypissä, kaikki osat toimivat** |
| v2 | B | suunnitteilla: anturin jalanjälki ylösalaista asennusta varten, alasveto summerin pinniin |

Lisää: [Piirilevy](docs/fi/03-piirilevy.md)

## Kotelo ja kokoonpano

| | |
|---|---|
| Ulkomitat | 52,5 × 85 × 17,8 mm |
| Valmistus | FDM-3D-tulostus (PLA/PETG) |
| Kiinnitys | kansi 5 × M2 × 8 ISO 7380 → M2 × 4 × 3 -lämpöinsertit; OLED M2-nailonruuveilla, anturi M3-ruuveilla |
| Vyöklipsi | metallinen jousiklipsi, M2 × 5 kanteen insertillä |
| Rakenne | piirilevy USB-C-päässä, akkutila toisessa päässä väliseinän takana; näyttö ja nappi ulospäin, kansi kehoa vasten |

Lisää: [Kotelo](docs/fi/05-kotelo.md)

## Kehityskaari: haasteet ja ratkaisut

| Ajankohta | Haaste | Ratkaisu |
|---|---|---|
| 9/2026 | Toimiiko konsepti ennen osien ostamista? | Koko mittaussarja simuloitiin Wokwissa; ajastukset säädettiin simulaatiossa. |
| 10/2026 | Valmis 4-kerroksinen avoimen lähdekoodin levy vs. oma levy | Oma yksipuolinen levy valmiilla moduuleilla: valmistettavissa koulun jyrsimellä ja mitoitettavissa koteloon. |
| 10/2026 | Akku levyn alla teki laitteesta noin 22 mm paksun | Akku levyn viereen, kotelo pidemmäksi. |
| 10/2026 | Kaaviossa akun miinus olisi ohittanut suojapiirin | Oma BAT−-verkko ennen jyrsintää. |
| 10–11/2026 | Kotelon kiinnitys: läpipulttaus muttereilla | Vaihdettiin lämpöinsertteihin: toistuvat avaukset, siistimpi näyttöpuoli. |
| 11/2026 | TP4056:n latausvirta liian suuri, vastuksen vaihto ei onnistunut | Vaihto XIAO ESP32-C6:een, levy suunniteltiin ja johdotettiin uudelleen. |
| 11/2026 | Anturi ei vastannut I2C-väylällä | Vianetsintä poissulkemalla → jalanjäljen pinnijärjestys peilikuva → moduuli ylösalaisin, tinasilta poistettu. Kaikki osat toimivat. |
| 11/2026 | Anturi on klooni (WHO_AM_I 0x72), kirjastot hylkäävät sen | Rekisterit luetaan suoraan ilman kirjastoa. |
| 11/2026 | Akku 7,5 mm eikä arvioitu 6 mm | Akkutila 7,9 mm riittää; suunniteltu 2 mm:n vaahtomuovi jätettiin pois, väliin mahtuu enintään ohut vaahtoteippi. |
| 30.11.2026 | Prototyypissä OLED ei kohdallaan ja painin jää puristukseen | Ikkunan paikka korjattu (kotelo v7), painimen laippa ohennettu ja välys mitoitettu (painike v5). |

Lisää: [Suunnittelu ja historia](docs/fi/01-suunnittelu-ja-historia.md) · [Opitut asiat](docs/fi/06-opitut-asiat.md)

## Nykytila ja seuraavat askeleet

**Toimii:** piirilevy ja kaikki osat, virranhallinta ja akun valvonta, kotelon kokoonpano ja ruuvikiinnitykset.

**Avoinna:**
1. OLED ei ole vielä kohdallaan ikkunassaan → korjattu kotelo v7 tulostetaan ja tarkistetaan.
2. Napin painin jää puristukseen painettaessa → painike v5 tulostetaan ja testataan.
3. Liikekynnyksen kalibrointi oikeissa pikajuoksun lähdöissä. [TÄYDENNÄ: kalibroitu kynnys ja mitatut reaktioajat]
4. Seuraava piirilevyversio (v2 B) ja monilaiteversio Bluetoothilla.

Lisää: [Jatkokehitys](docs/fi/07-jatkokehitys.md) · [Ohjelmisto](firmware/README.md)

## Dokumentaatio

| Osio | Sisältö |
|---|---|
| [1. Suunnittelu ja historia](docs/fi/01-suunnittelu-ja-historia.md) | aikajana, vaatimukset, hylätyt vaihtoehdot, keskeiset päätökset |
| [2. Kytkentäkaavio](docs/fi/02-kytkentakaavio.md) | osat, pinnit, virransyöttö, lataus ja akun mittaus |
| [3. Piirilevy](docs/fi/03-piirilevy.md) | suunnittelusäännöt, johdotus, versiot, anturin jalanjäljen korjaus, käyttöönottotestit |
| [4. Komponentit](docs/fi/04-komponentit.md) | osaluettelo, kiinnikkeet, oikeiden osien tarkistukset |
| [5. Kotelo](docs/fi/05-kotelo.md) | suunnittelu, kiinnitykset, nappi, vyöklipsi, tunnetut ongelmat |
| [6. Opitut asiat](docs/fi/06-opitut-asiat.md) | havainnot ja virheet suunnittelun ja käyttöönoton aikana |
| [7. Jatkokehitys](docs/fi/07-jatkokehitys.md) | seuraava versio, monilaiteversio, prototyyppi vs. tuotantoversio |
| [Ohjelmisto](firmware/README.md) | mittaussarja, virranhallinta, pinnit, testiohjelmat |

## Kansiorakenne

```
docs/fi, docs/en   dokumentaatio suomeksi ja englanniksi
hardware/kicad     KiCad-projekti
hardware/bom       osaluettelot
hardware/cad       kotelon 3D-mallit
firmware/          ESP32:n ohjelma (Arduino)
images/            kehityskuvat
```

## Työkalut

KiCad, Wokwi, Arduino IDE (Espressifin ESP32-ydin), koulun piirilevyjyrsin, SolidWorks, FDM-3D-tulostus.

## Tekijä

Noa Korhonen, mekatroniikan opiskelija, Oulun yliopisto.

Projektissa on käytetty tekoälyavustajaa tiedonhakuun, sähkösuunnittelun käsitteiden opetteluun ja suunnitelmien tarkistamiseen sekä työvaiheiden nopeuttamiseen, kuten ohjelmakoodin, apuna käytettyjen 3D-mallien ja dokumentaation luonnosteluun. Projektin ideointi, suunnitteluratkaisut, piirilevyn suunnittelu ja valmistus, kotelon suunnittelu sekä kokoonpano ja testaus ovat tekijän omia.
