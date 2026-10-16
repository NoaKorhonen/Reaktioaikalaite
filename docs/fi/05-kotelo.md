# 5. Kotelo

[← Takaisin](../../README.fi.md)

Kotelo suunnitellaan ja 3D-tulostetaan itse. Kotelon mukana tulee kiinnike, jolla laite kiinnitetään lantiolle tai alaselkään.

3D-malli tehdään **SolidWorksilla** (opiskelijalisenssi). SolidWorks valittiin Siemens NX:n sijaan harjoituksen vuoksi, jotta kokemusta kertyy molemmista ohjelmista.

> **Tila 16.10.2026:** piirilevyn kokoonpano on SolidWorksissa. Kotelosta on ensimmäinen luonnos, jota ei ole vielä tarkistettu eikä tulostettu.

## Kokoonpano

1. **Piirilevyn 3D-malli KiCadista:** *Tiedosto → Vie → STEP*, origona ruudukon origo (levyn vasen yläkulma). Näin koordinaatit vastaavat KiCadia. Malliin tulevat levy, reiät, piikkirimat, vastukset, diodi, nappi ja summeri, mutta ei moduulien runkoja.
2. **Moduulit** (ESP, MPU, OLED, TP4056) lisättiin valmiina 3D-malleina piikkirimojen päälle, jotta korkeudet ovat realistiset.
3. **Akkuliittimen J6 piikkirimamalli poistettiin,** koska akun johdot juotetaan suoraan levyyn.

### Mallien tarkistaminen
Netistä ladatut 3D-mallit eivät aina vastanneet oikeita osia, joten jokainen malli tarkistettiin mittaamalla (Measure):

| Malli | Havainto | Ratkaisu |
|---|---|---|
| ESP32-C3 Super Mini ("v5") | puolireikien keskiöväli 18 mm, oikea 15,24 mm | piirilevy on oikein; etsitään parempi malli |
| TP4056 (ladattu) | liian kapea, reiät eri kohdissa kuin oikeassa moduulissa | uusi malli piirilevyn jalanjäljen koordinaateista |
| Summeri (KiCad) | Ø 12 × 9,5 mm, oikea BPT-14X Ø 13,8 × 7,5 mm | uusi malli valmistajan mitoista |

TP4056:n ja summerin uudet STEP-mallit generoitiin skriptillä (Claude). TP4056-mallin reiät laskettiin suoraan KiCadin `TP4056_MNK401`-jalanjäljestä, joten ne vastaavat piirilevyä. Summerin mitat ovat Bestarin datalehdestä.

SolidWorksissa STEP-tiedostot kannattaa avata *3D Interconnect* pois päältä (*Tools → Options → System Options → Import*). Muuten tuotuja osia ei voi muokata.

## Kiinnitysperiaate

- **Ruuvi tulee ylhäältä** levyn ja tarvittaessa moduulin läpi.
- **Levyn alla on kotelon muovinen torni**, jonka pohjassa olevassa kuusiokolossa on mutteri. Levyn alapintaa koskettaa vain muovi.
- Levyn alapinta on paljas kupari (jyrsitty levy, ei juotosmaskia). Metallimutteri levyn alapintaa vasten voisi oikosulkea viereisen johtimen ja maatäytön, joten mutteria ei sijoiteta levyä vasten.
- Tornin yläpään halkaisija pidetään noin 5 mm:ssä, jotta se ei osu juotoksiin.
- **Välikkeet** (noin 2,5 mm, sama korkeus kuin piikkiriman muoviosa) moduulien ja levyn välissä pitävät moduulit suorassa ja ottavat vastaan puristuksen.

### MPU:n tuenta
MPU on kiinni levyssä yhdellä piikkirivillä, joten ilman tukea se on uloke, joka värähtelee nopeassa liikkeessä. Kiihtyvyysanturi mittaisi silloin myös oman värähtelynsä, mikä haittaa liikkeen alkuhetken tunnistamista. Versiossa B MPU kiinnitetään vapaasta päästään M3-nailonruuveilla ja välikkeillä.

### Muut ratkaisut
- Kotelossa on tukitappi napin alla, jotta painallus ei taivuta levyä.
- TP4056:n USB-C-liitin on kotelon päätyseinässä, joten latauksessa koteloa ei tarvitse avata.
- ESP:n oma USB jää kotelon sisään. Ohjelmointi tehdään ennen kokoamista tai kansi auki.

## Ensimmäinen kotelo-luonnos

Ensimmäinen luonnos generoitiin skriptillä (Claude) piirilevyn STEP-tiedoston reikien ja komponenttien korkeuksien perusteella. Se on lähtökohta omalle SolidWorks-mallille, ei valmis kotelo.

- Ulkomitat **52 × 88 × 20 mm**, akku levyn vieressä.
- Pohja: tornit levyn alla, kaksi kulmapilaria, akun kehto, USB-C-aukko.
- Kansi: OLED-ikkuna, summerin ääniaukot ja joustokielinen nappi, jonka tappi painaa levyn nappia.
- Kansi kiinnitetään 5 × M2-ruuvilla. Kolme niistä kulkee levyn läpi ja puristaa kannen, levyn ja pohjan yhteen.

Luonnoksessa on poikkeamia, jotka pitää ratkaista omassa mallissa:
- Summerin viereisessä reiässä on kohdistustappi ruuvin sijaan, koska reikä on vain 0,75 mm:n päässä summerista.
- MPU:lla on luonnoksessa vain yksi M2-ruuvi, mutta piirilevyn versiossa B on kaksi M3-reikää.
- Kotelon korkeuden määräävät pystyvastukset ja TP4056:n piikit (noin 9,5 mm). Jos jalat lyhennetään, kantta voi madaltaa.
- Alkuperäinen paksuustavoite oli noin 15 mm.

## Vesitiiviys

Tavoitteena on roiske- ja hikiveden kesto puhelimen tapaan, jotta laitteella voi harjoitella kentällä kevyessä sateessa. Täyttä vesitiiviyttä ei tavoitella, eikä laitetta ole testattu minkään IP-luokan mukaan.

Latausaukkoa (USB-C) ei tiivistetä tässä versiossa. Aukkoon voidaan myöhemmin lisätä erikseen ostettava tulppa. Aukkoon jätetään noin 0,75–1 mm:n välys, koska aukon paikkaan vaikuttavat monet pienet mittaepätarkkuudet: padien paikat, moduulin asento juotettaessa, levyn asento kotelossa ja 3D-tulostuksen tarkkuus. Aukon paikka ja koko tehdään muuttujiksi, jotta ne on helppo korjata ensimmäisen tulosteen jälkeen.

## Seuraavat vaiheet

1. Oma kotelomalli SolidWorksissa luonnoksen pohjalta, poikkeamat korjattuina.
2. Ensimmäinen tuloste ja sovitus: USB-C-aukko, ruuvitornit, OLED-ikkuna ja napin painettavuus.
3. Vyökiinnike kotelon pohjaan.
