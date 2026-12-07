# 3. Piirilevy

[← Takaisin](../../README.fi.md)

Levy on 47 × 60 mm:n yksipuolinen piirilevy (FR-4, noin 1,5 mm paksu), joka on jyrsitty koulun piirilevyjyrsimellä. Kaikki komponentit ovat läpiladottavia, ja kaikki johtimet ovat alapuolen kuparissa (B.Cu). Komponentit ovat levyn yläpuolella kotelon näyttöpuolta kohti, ja kupari on kantta kohti.

![Koottu v2-levy: XIAO ESP32-C6, ylösalaisin asennettu MPU6050, OLED, summeri, nappi, makaavat vastukset ja suoraan juotettu akku](../../images/07_syksy_2026/67_koottu_piirilevy_ja_akku.jpg)

*Koottu v2-levy. MPU6050 on asennettu ylösalaisin, ja akun johdot on juotettu suoraan levyyn.*

## Suunnittelusäännöt

Säännöt perustuvat jyrsimen ominaisuuksiin ja professorin rajaan (johtimet vähintään 0,5 mm).

| Asetus | Arvo |
|---|---|
| Kuparikerrokset | 2 määritelty, vain B.Cu käytössä |
| Eristysväli | 0,4 mm |
| Pienin johdinleveys | 0,5 mm |
| Oletusjohdin (signaalit) | 0,6 mm |
| Virtajohtimet (verkkoluokka "Virta") | 1,0 mm: GND, +3V3, /VBAT |
| Pienin poraus | 0,8 mm |
| Padin rengas | 0,35 mm |
| Reunaväli | 0,5 mm |
| Kiinnitysreikien varoalueet | M2-reiät 0,6 mm, M3-reiät 0,5 mm |

Huom: KiCad lisää nimiöillä nimetyille verkoille etuliitteen "/" (esim. `/VBAT`). Tämä pitää ottaa huomioon verkkoluokkia määritettäessä.

![Verkkoluokat](../../images/05_piirilevy/41_verkkoluokka_BAT_korjattu.png)

*"Virta"-verkkoluokan säännöt osuvat oikeisiin verkkoihin vasta, kun etuliite on mukana.*

## Jalanjäljet (v2)

| Osa | Jalanjälki |
|---|---|
| J1, J2 (XIAO ESP32-C6) | 2 × PinHeader_1x07, pinni 1 USB-päässä |
| J3 (MPU) | PinHeader_1x08 |
| J4 (OLED) | PinHeader_1x04 |
| J6 (akku) | 2 padia, jako 2,0 mm, reikä 0,8 mm, padi 1,5 mm, padi 1 (neliö) = VBAT |
| J7 (XIAO:n akku) | 2 padia XIAO:n BAT+ / BAT− -padien alla |
| BZ1 | jalkaväli 7,6 mm, ääriviiva Ø 13,8 mm |
| SW1 | SW_PUSH_6mm |
| R1–R3 | R_Axial_DIN0207, P7.62, levyä vasten makaavina, padit 2,0 mm / reikä 1,0 mm |
| Kiinnitys | 3 levyn kiinnitysreikää, OLEDin 4 reikää (M2), MPU:lle 2 × M3-reikä |

Moduulien jalanjäljet näyttävät vain piikkirimat, joten moduulien todelliset ääriviivat piirrettiin apuviivoiksi. Näin päällekkäisyydet ja koteloon sopiminen näkyvät.

## Sijoittelu

Koordinaatit mitataan levyn vasempaan yläkulmaan asetetusta ruudukon origosta. Sijoittelu kävi v1:ssä läpi monta iteraatiota, ja v2 säilytti saman yleisasettelun: OLED ja MPU toisella puolella, mikrokontrolleri toisella sekä summeri ja nappi USB-päässä.

1. Osat tuotiin levylle, päällekkäisyydet poistettiin ja osat järjestettiin kahteen sarakkeeseen.
2. Summeri siirrettiin levylle, mikä vaati levyn pidentämistä 58:sta 60 mm:iin.
3. Tarkka sijoittelu *Sijoita suhteessa* -toiminnolla (Shift+P) ruudukon origoon nähden.
4. v1:n johdotuksen aikana osia siirrettiin ja käännettiin risteysten minimoimiseksi. Esimerkiksi summeria käännettiin 180°.
5. v2:ssa XIAO korvasi ESP32-C3:n ja TP4056-moduulin, 1206-pintaliitosvastukset vaihdettiin levyä vasten makaaviin läpiladottaviin vastuksiin ja pinnijärjestys optimoitiin uudelleen.

![Lopullinen v2-levy KiCadissa johdotettuna: XIAO ESP32-C6, MPU6050, OLED, summeri, nappi, vastukset ja akun padit, maadoitus kuparitäytöllä](../../images/05_piirilevy/58_lopullinen_johdotus_v2.png)

*Lopullinen v2-levy KiCadissa: kaikki johtimet yhdellä kuparikerroksella ja vapaa kupari GND-täyttönä.*

| | |
|---|---|
| ![Summeri siirretty levylle](../../images/05_piirilevy/49_sijoittelu_v4_summeri_levylla.png) | ![Sijoittelu ennen johdotusta](../../images/05_piirilevy/50_sijoittelu_v5_J6_ylhaalla.png) |
| *Summeri siirretty levylle (v1)* | *Sijoittelu ennen johdotusta (v1)* |

## Johdotus

Yksipuolisella levyllä johtimet eivät voi risteytä, joten johdotus piti suunnitella. v2:ssa reittisuunnitelma piirrettiin ensin apukerrokselle oikeilla johdinleveyksillä ja tarkistettiin ennen kuparin johdottamista.

- Piikkirimojen padien väliin ei mahdu johdinta (väli 0,84 mm), joten johtimet kiertävät rivien päiden kautta.
- Moduulien alla olevaa aluetta voi käyttää johtimille, koska moduulit ovat piikkirimojen varassa levyn yläpuolella.
- Kiinnitysreikien varoalueilla ei ole johtimia.
- BAT_ADC-johdin pidettiin lyhyenä. Se on kahden 100 kΩ:n vastuksen välissä eli suuri-impedanssinen, joten pitkä johdin poimisi häiriöitä.

Keinot risteysten välttämiseen:
- Saman verkon padit voi yhdistää missä järjestyksessä tahansa.
- **Komponentti siltana:** johdin voi kulkea läpiladottavan vastuksen padien välistä. v2:ssa SCL- ja SDA-johtimet kulkevat R3:n padien välistä.
- **Pinnien vaihto:** signaalit sijoitettiin XIAO:n pinneihin samassa järjestyksessä kuin osat ovat levyllä ([pinnit](02-kytkentakaavio.md#xiao-esp32-c6n-pinnit)).
- **Napin sisäinen kytkentä:** 6 × 6 mm:n painonapin samannumeroiset jalat ovat sisäisesti samaa metalliliuskaa. KiCadissa tämä ilmoitetaan asetuksella `duplicate_pad_numbers_are_jumpers`. BUZ-johdin kulkee napin keskeltä.
- XIAO:n GND-pinni on yhdistetty lyhyellä 1,0 mm:n johtimella napin GND-padiin. Muuten XIAO:n GND olisi jäänyt kuparitäytössä saarekkeeksi.

Valmiissa levyssä ei ole hyppylankoja.

## Kuparitäyttö (maataso)

Maadoitus on toteutettu B.Cu-kerroksen kuparitäytöllä: kaikki vapaa kupari on GND-verkkoa, joka on yhdistetty GND-padeihin lämpöliitoksilla. Täyttö pienentää maan resistanssia ja häiriösilmukoita, korvaa GND-verkon, jonka johdottaminen olisi ollut erittäin vaikeaa, ja sopii jyrsintään: jyrsin poistaa vain johtimien ympäriltä ääriviivat, joten muu kupari jää levylle joka tapauksessa.

Täytön suurin ongelma ovat **saarekkeet**: johtimien muusta maasta erottamat täytön palat. Jokaisella GND-padilla pitää olla täytön kautta reitti muuhun maahan. Saarekkeet poistettiin siirtämällä johtimia ja osia niin, että täytölle jää vähintään noin 1,3 mm:n kanava (2 × 0,4 mm eristysväli + 0,5 mm täyttöä).

## Antennin kieltoalue

v2:ssa XIAO:n antennin alla on sääntöalue (ei johtimia eikä kuparitäyttöä), jotta radiota voidaan käyttää monilaiteversiossa. v1:ssä kieltoaluetta ei lisätty, koska radiota ei käytetty ja kieltoalue olisi katkaissut maayhteyden.

## MPU:n jalanjälkivirhe ja korjaus

**Havainto (16.11.2026):** ensimmäisessä laitteistotestissä kaikki osat toimivat MPU:ta lukuun ottamatta. I2C-skannaus löysi vain OLEDin (0x3C), ei MPU:ta (0x68 tai 0x69).

**Vianetsintä poissulkemalla:**
1. I2C-skannaus normaalilla (100 kHz) ja hitaalla (10 kHz) nopeudella, SDA ja SCL ohjelmallisesti ristiin sekä WHO_AM_I-rekisterin luku kummastakin mahdollisesta osoitteesta: ei vastausta.
2. Johtopäätös: ohjelmisto ja väylä ovat kunnossa, koska OLED vastaa samalla väylällä, joten vika on MPU:n fyysisessä kytkennässä.
3. Silmämääräinen tarkistus: levyn SDA- ja SCL-johtimet päättyivät moduulin XDA- ja XCL-pinneihin, ja myös VCC ja GND olivat väärällä puolella. **Jalanjäljen pinnijärjestys oli peilikuva** GY-521:n todellisesta järjestyksestä (VCC–GND–SCL–SDA–XDA–XCL–AD0–INT).
4. Peilikuvassa levyn 3V3 osui INT-pinniin ja GND AD0:aan. Moduuli sai virtaa vain kiertotietä (INT:n suojadiodin ja AD0:n alasvetovastuksen kautta), minkä vuoksi sen ledi paloi, vaikka anturi ei toiminut. Jatkuvuusmittaus kaaviota vastaan ei paljastanut virhettä, koska johtimet kulkivat kaavion mukaan: virhe oli padien fyysisessä järjestyksessä.

**Korjaus:** MPU-moduuli asennettiin **ylösalaisin** (komponentit piirilevyä kohti). Kääntö peilaa pinnijärjestyksen, joten kaikki 8 pinniä osuvat oikein ja moduulin runko pysyy samalla kohdalla. Piikkirima jäi juotetuksi levyyn; vain moduulin 8 juotosta irrotettiin, ja moduuli juotettiin uudelleen toiselta puoleltaan. Jyrsityn levyn padeihin ei koskettu. MPU:n akselien etumerkit korjataan ohjelmassa.

Käännön jälkeen väylä hiljeni kokonaan. Kun SDA ja SCL luettiin levossa digitaalisina tuloina, tulos oli **SDA = 1, SCL = 0**: SCL oli oikosulussa maahan. Syynä oli uudelleenjuotoksessa syntynyt tinasilta vierekkäisten GND- ja SCL-pinnien välillä. Sillan poistamisen jälkeen: SDA = 1, SCL = 1, ja molemmat laitteet vastaavat (0x3C OLED, 0x68 MPU). **Kaikki levyn osat toimivat.**

MPU osoittautui MPU6050-yhteensopivaksi klooniksi (WHO_AM_I = 0x72 eikä 0x68). Sen rekisterit ovat yhteensopivat ja mittaus toimii, mutta valmiit kirjastot voivat hylätä piirin tunnistetarkistuksen takia, joten ohjelma lukee rekisterit suoraan.

Hylätyt vaihtoehdot: korjausjohtimet (eivät korjaisi virtapinnejä ja olisivat heikko kohta iskuissa ja tärinässä) sekä uusi levy heti (testattu levy olisi hylätty yhden jalanjäljen takia).

**Päätös seuraavaan versioon:** ylösalainen asennus säilytetään tietoisena valintana. Yksipuolisella levyllä nykyinen johdotus on tarkistettu ja risteyksetön juuri tälle pinnijärjestykselle, ja ratkaisu on jo testattu. Jalanjälki piirretään uudelleen ylösalaista asennusta varten niin, että pinninumerot vastaavat todellisuutta, ja 3D-malli päivitetään vastaamaan rakennettua laitetta.

## Versiot

| Suunnitelma | Versio | Tila | Huomiot |
|---|---|---|---|
| v1 (ESP32-C3 Super Mini + TP4056) | A | jyrsitty lokakuussa 2026 | sovitustesti: kaikki komponentit mahtuvat. Moduuleja ei juotettu. |
| v1 | B | suunniteltu, DRC puhdas, ei jyrsitty | MPU:n M3-reiät, TP4056:n tukipadit. Korvattiin v2:lla. |
| **v2 (XIAO ESP32-C6)** | A | **jyrsitty ja koottu marraskuussa 2026, toimivassa prototyypissä** | MPU asennettu ylösalaisin (peilikuvana oleva jalanjälki) |
| v2 | B | suunnitteilla | MPU:n jalanjälki ylösalaista asennusta varten, noin 100 kΩ:n alasveto summerin pinniin |

## Käyttöönottotestit

Testattu Arduino IDE:llä (esp32 by Espressif 3.3.12, kortti XIAO_ESP32C6).

| Testi | Tulos |
|---|---|
| Ohjelman lataus | ✅ |
| OLED (0x3C), I2C SDA GPIO23 / SCL GPIO22 | ✅ |
| Akun jännite (R1/R2, GPIO2) | ✅ 4,02–4,03 V |
| Summeri (GPIO18) | ✅ |
| Nappi ja R3-ylösveto (GPIO1) | ✅ |
| MPU6050 (0x68) | ✅ ylösalaisin kääntämisen jälkeen |
| Virta päälle/pois ja syvä lepotila | ✅ |

## Valmistus

- Gerber-tiedostot: B.Cu ja Edge.Cuts. Poraustiedosto: Excellon, millimetrit.
- Ennen jyrsintää: kuparitäyttö päivitetty, DRC 0 virhettä ja 0 kytkemätöntä.
- Paperitesti: tulosta B.Cu ja Edge.Cuts mittakaavassa 1:1 ("todellinen koko"), tarkista viivaimella (47 × 60 mm) ja työnnä komponenttien jalat paperin läpi.
- Tarkista jyrsitty levy yleismittarilla ennen juottamista: GND-jatkuvuus, VBAT, +3V3, eikä oikosulkuja vierekkäisten johtimien välillä.

## Juottaminen

- Juota ensin ja katkaise jalat sitten noin 1 mm juotoksen yläpuolelta terävillä sivuleikkureilla. Jyrsityn levyn padit irtoavat helpommin kuin tehdasvalmisteisen levyn.
- Kokoa vaiheittain: ensin virransyöttö, sitten mikrokontrolleri ja lopuksi oheislaitteet.
- **Akun johdot:** katkaise ja teippaa johdot yksi kerrallaan (oikosulkuvaara), kuori 2–3 mm, tinaa, pujota komponenttipuolelta ja juota kuparipuolelta: punainen → VBAT, musta → GND. Vedonpoisto kuumaliimalla tai epoksilla levyn pintaan noin 5 mm:n päähän rei'istä, koska reiät eivät ole pinnoitettuja ja padit irtoavat helposti. Mittaa J7:stä, että VBAT on positiivinen, ennen XIAO:n juottamista.
- Tarkista jokaisen uudelleenjuotoksen jälkeen vierekkäisten pinnien tinasillat. GY-521:ssä GND ja SCL ovat vierekkäin.
