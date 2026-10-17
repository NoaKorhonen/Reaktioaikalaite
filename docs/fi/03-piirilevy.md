# 3. Piirilevy

[← Takaisin](../../README.fi.md)

Levy on 47 × 60 mm:n kokoinen yksipuolinen piirilevy (FR-4, oletettu paksuus 1,6 mm), joka jyrsitään koulun piirilevyjyrsimellä. Kaikki komponentit ovat läpiladottavia, ja johtimet ovat vain alapinnalla (B.Cu).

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
| TP4056:n padit | reikä 1,2 mm |

Huom: KiCad antaa nimiöillä nimetyille verkoille etuliitteen "/" (esim. `/BAT+`). Tämä on otettava huomioon verkkoluokkia määritettäessä.

![Verkkoluokat](../../images/05_piirilevy/41_verkkoluokka_BAT_korjattu.png)

*Verkkoluokan Virta säännöt osuvat oikeisiin verkkoihin vasta, kun nimissä on etuliite.*


## Jalanjäljet

| Osa | Jalanjälki |
|---|---|
| J1, J2 (ESP) | PinHeader_1x08, rivien väli 15,24 mm, pinni 1 USB-päässä |
| J3 (MPU) | PinHeader_1x08 |
| J4 (OLED) | PinHeader_1x04 |
| J5 (TP4056) | **oma jalanjälki `reaktioaika:TP4056_MNK401`** |
| J6 (akku) | PinHeader_1x02 |
| BZ1 | Buzzer_12x9.5RM7.6 |
| SW1 | SW_PUSH_6mm |
| D1 | DO-41, P7.62, vaakasuora |
| R1–R3 | R_Axial_DIN0207, P7.62 |
| Kiinnitys | 3 × MountingHole_2.2mm_M2 (levy), OLEDin 4 reikää (M2), 2 × MountingHole_3.2mm_M3 (MPU, versio B) |

Moduulien jalanjäljet näyttävät vain piikkirimat. Moduulien todelliset ulkomitat piirrettiin siksi apuviivoiksi, jotta päällekkäisyydet ja kotelon mitat näkyvät.

### Oma TP4056-jalanjälki

TP4056-moduulin padit eivät ole 2,54 mm:n piikkirimajaolla, ja eri valmistajien moduuleissa ne ovat eri kohdissa. Alkuperäinen paikanpitäjä (PinHeader_1x04, järjestys B+, B−, OUT+, OUT−) ei siksi sopinut. Projektikohtaiseen kirjastoon `reaktioaika` tehtiin oma jalanjälki fyysisestä MNK-401-moduulista otetun kuvan ja viivainmittausten perusteella:

- Akkupään padit, järjestys toisesta päästä alkaen: **OUT−, B−, B+, OUT+**. Uloimpien padien keskiöväli 14,1 mm.
- USB-pään tukipadit IN+ ja IN− noin 23 mm akkupään padiriviltä. Ne ovat numerottomia (ei verkkoa) ja niiden eristysväli on 1,0 mm.
- Moduulin ulkomitat noin 17,4 × 28 mm, USB-C osoittaa levyn reunaan.

**Paperitesti 16.10.:** levy tulostettiin 1:1 ja oikea moduuli asetettiin paperille. Akkupään padit osuivat, mutta USB-pään padit olivat liian kaukana toisistaan, joten kumpaakin siirrettiin 0,4 mm toisiaan kohti. Uusinta testissä padit osuivat.

## Sijoittelu

Koordinaatit mitataan ruudukon origosta, joka on levyn vasen yläkulma. Sijoittelu kehittyi monessa vaiheessa:

1. Osat tuotiin levylle ja päällekkäisyydet poistettiin, ja ne järjestettiin kahteen sarakkeeseen.
2. Summeri siirrettiin levylle, jolloin levyä piti pidentää 58 → 60 mm.
3. Tarkka sijoittelu tehtiin *Sijoita suhteessa* -toiminnolla (Shift+P) ruudukon origon suhteen.
4. ESP:tä siirrettiin, jotta J2:n varoalue pysyy levyllä. Vastussarakkeiden väliksi asetettiin 3,5 mm.
5. Johdotuksen aikana akkuliitintä J6, ESP:tä, vastuksia, summeria, nappia ja diodia siirrettiin ja käännettiin, jotta risteyksiä tulisi mahdollisimman vähän. Esimerkiksi summeri käännettiin 180° ja R3 käännettiin vaakasuoraan.
6. TP4056:n oma jalanjälki korvasi paikanpitäjän, ja sen ympäristö johdotettiin uudelleen.
7. Versiossa B MPU:ta nostettiin 0,3 mm ja sen kiinnitysreiät lisättiin kohtiin (4,0; 40,67) ja (19,0; 40,67).

Ajantasaiset koordinaatit ovat KiCad-tiedostossa.

| | |
|---|---|
| ![Osat tuotu levylle](../../images/05_piirilevy/45_sijoittelu_v1_paallekkaisyydet.png) | ![Moduulien todelliset koot apuviivoina](../../images/05_piirilevy/44_moduulien_todelliset_koot.png) |
| *Osat tuotu levylle* | *Moduulien todelliset koot apuviivoina* |
| ![Summeri siirretty levylle](../../images/05_piirilevy/49_sijoittelu_v4_summeri_levylla.png) | ![Sijoittelu ennen johdotusta](../../images/05_piirilevy/50_sijoittelu_v5_J6_ylhaalla.png) |
| *Summeri siirretty levylle* | *Sijoittelu ennen johdotusta* |


## Johdotus

Yksipuolisella levyllä johtimet eivät voi risteytä, joten johdotus vaati suunnittelua:

- Piikkirimojen padien väliin ei mahdu johdinta (väli 0,84 mm), joten johtimet kulkevat rivien päiden kautta.
- Moduulien alla olevaa aluetta voi käyttää johtimille, koska moduulit ovat piikkirimojen varassa levyn yläpuolella.
- Johtimia ei viedä kiinnitysreikien varoalueille.
- BAT_ADC-johdin pidettiin lyhyenä. Se on 100 kΩ:n vastusten välissä eli korkeaimpedanssinen, joten pitkä johdin poimisi häiriöitä.

Keinot risteysten välttämiseen:
- Saman verkon padit voi yhdistää missä järjestyksessä tahansa.
- Johdin voi kulkea vastuksen tai diodin padien välistä, jolloin komponentti toimii "siltana".
- **Pinnien vaihto:** signaalit siirrettiin ESP:n vasemmalle riville samaan järjestykseen kuin osat ovat levyllä. Tämä poisti pitkän SCL-silmukan levyn yläreunan yli ja tarpeen hyppylangalle ([pinnit](02-kytkentakaavio.md#esp32-c3n-pinnit)).
- **Napin sisäinen kytkentä:** 6 × 6 mm:n painonapin samannumeroiset jalat ovat sisäisesti samaa metalliliuskaa. Napin kautta yhdistyvät R3 ja ESP:n BTN sekä napin kaksi GND-jalkaa. DRC:ssä tästä tulee kaksi kommentoitua poissulkua.

Lopullisessa levyssä ei ole hyppylankoja.

## Kuparitäyttö (ground pour)

Maadoitus toteutettiin B.Cu-kerroksen kuparitäytöllä: kaikki vapaa kupari on GND-verkkoa, ja se liittyy GND-padeihin lämpöpuolilla (*thermal relief*). Täyttö pienentää maan resistanssia ja häiriösilmukoita, korvaa vaikeasti johdotettavan GND-verkon, ja se myös vastaa jyrsintää: jyrsin poistaa vain johtimien ympärykset, joten muu kupari jää levylle joka tapauksessa.

Täytön suurin ongelma olivat **saarekkeet**: täytön palat, joita johtimet sulkevat irti muusta maasta. Esimerkiksi TP4056:n OUT− (J5.4) jäi useaan otteeseen saarekkeeseen. Saarekkeet poistettiin siirtämällä johtimia ja J6:ta niin, että täytölle jäi vähintään noin 1,3 mm:n kaista (2 × 0,4 mm eristysväli + 0,5 mm täyttöä).

DRC:ssä on kolme kommentoitua poissulkua:
- napin BTN-jalat (napin sisäinen kytkentä)
- napin GND-jalat (napin sisäinen kytkentä)
- J5.4:n lämpöpuola osuu pieneen eristettyyn palaan, mutta J5.4 on maassa toista reittiä

Kun J5:n jalanjälki päivitetään kirjastosta, J5.4:n poissulku pitää tehdä uudelleen.

## Antennin keepout

ESP:n antennin alle ei lisätty kuparin kieltoaluetta. Nykyinen versio ei käytä radiota, ja kieltoalue olisi katkaissut J5.4:n maakäytävän. ESP on piikkirimojen varassa noin 2,5 mm levyn yläpuolella, joten vaikutus olisi joka tapauksessa pienempi kuin suoraan levyyn juotetussa antennissa. Monilaiteversiossa kantama testataan, ja keepout lisätään tarvittaessa.

## Versiot

| Versio | Tila | Muutokset |
|---|---|---|
| A | jyrsitty lokakuussa 2026 | sovitustesti: kaikki komponentit mahtuvat paikalleen |
| B | suunniteltu, DRC puhdas | MPU:n M3-kiinnitysreiät, TP4056:n USB-pään tukipadit (1,0 mm eristysväli), paperitestin perusteella korjatut tukipadien paikat |

Versiota A käytetään sovitukseen ja jatkuvuusmittauksiin. Moduuleja ei juoteta siihen, jotta samat moduulit voidaan käyttää versiossa B. Ohjelma testataan koekytkentälevyllä samoilla pinneillä kuin piirilevyllä.

### Valmistus
- Gerber-tiedostot: B.Cu ja Edge.Cuts. Poraustiedosto: Excellon, millimetrit.
- Ennen jyrsintää tehdään paperitesti: B.Cu ja Edge.Cuts tulostetaan 1:1 ("todellinen koko"), mitta tarkistetaan viivaimella (47 × 60 mm), ja komponenttien piikit työnnetään paperin läpi.
- Jyrsityn levyn jatkuvuus mitataan yleismittarilla ennen juottamista: GND kaikkialle, J5.4 ↔ J1.2, VBAT, +3V3, ja ettei vierekkäisten johtimien välillä ole oikosulkua.

### Juottaminen
- Ensin juotetaan, sitten lyhennetään jalat noin 1 mm juotoksen yli terävillä sivuleikkureilla. Jyrsityn levyn padit irtoavat helpommin kuin tehdaslevyn.
- Piikkirima juotetaan ESP:hen lyhyt pää ylöspäin.
- Diodin raita (katodi) tulee +5V-puolelle. Jalat taivutetaan vähintään 1,5–2 mm rungosta.
- Kokoaminen tehdään vaiheittain: ensin virransyöttö, sitten ESP, sitten oheislaitteet.
