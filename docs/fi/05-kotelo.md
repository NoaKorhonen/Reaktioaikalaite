# 5. Kotelo

[← Takaisin](../../README.fi.md)

Kotelo 3D-tulostetaan itse. Sen pohjaan on saranoitu jousitoiminen vyöklipsi, jolla laite kiinnitetään vyötärölle.

3D-kokoonpano tehdään **SolidWorksilla** (opiskelijalisenssi). SolidWorks valittiin Siemens NX:n sijaan harjoituksen vuoksi, jotta kokemusta kertyy molemmista ohjelmista.

> **Tila 17.10.2026:** kotelon, kannen, vyöklipsin ja kiinnitysten 3D-malli on valmis ja koottu SolidWorksissa piirilevyn kanssa. Mallia ei ole vielä tulostettu.

![Kotelo edestä: OLED-ikkuna, napin kraateri, summerin ääniaukot ja kannen ruuvit](../../images/06_kotelo/58_kotelo_kansi_edesta.png)

**3D-malli selaimessa:** [`reaktioaikalaite_kokoonpano.stl`](../../hardware/cad/reaktioaikalaite_kokoonpano.stl). GitHub näyttää STL-tiedoston pyöriteltävänä mallina. CAD-ohjelmaan tarkoitettu versio, jossa jokainen osa on nimetty komponentti, on [`reaktioaikalaite_kokoonpano.step`](../../hardware/cad/reaktioaikalaite_kokoonpano.step).

## Kokoonpano

1. **Piirilevyn 3D-malli KiCadista:** *Tiedosto → Vie → STEP*, origona ruudukon origo (levyn vasen yläkulma). Näin koordinaatit vastaavat KiCadia. Malliin tulevat levy, reiät, piikkirimat, vastukset, diodi, nappi ja summeri, mutta ei moduulien runkoja.
2. **Moduulit** (ESP, MPU, OLED, TP4056) lisättiin valmiina 3D-malleina piikkirimojen päälle, jotta korkeudet ovat realistiset.
3. **Akkuliittimen J6 piikkirimamalli poistettiin,** koska akun johdot juotetaan suoraan levyyn.

![Piirilevy moduuleineen SolidWorksissa](../../images/06_kotelo/60_piirilevy_moduulit_3d.png)

### Mallien tarkistaminen
Netistä ladatut 3D-mallit eivät aina vastanneet oikeita osia, joten jokainen malli tarkistettiin mittaamalla (Measure):

| Malli | Havainto | Ratkaisu |
|---|---|---|
| ESP32-C3 Super Mini ("v5") | puolireikien keskiöväli 18 mm, oikea 15,24 mm | piirilevy on oikein; etsitään parempi malli |
| TP4056 (ladattu) | liian kapea, reiät eri kohdissa kuin oikeassa moduulissa | uusi malli piirilevyn jalanjäljen koordinaateista |
| Summeri (KiCad) | Ø 12 × 9,5 mm, oikea BPT-14X Ø 13,8 × 7,5 mm | uusi malli valmistajan mitoista |

TP4056:n ja summerin uudet STEP-mallit generoitiin skriptillä. TP4056-mallin reiät laskettiin suoraan KiCadin `TP4056_MNK401`-jalanjäljestä, joten ne vastaavat piirilevyä. Summerin mitat ovat Bestarin datalehdestä.

SolidWorksissa STEP-tiedostot kannattaa avata *3D Interconnect* pois päältä (*Tools → Options → System Options → Import*). Muuten tuotuja osia ei voi muokata.

## Kotelon rakenne

Kotelon osat generoitiin skriptillä tekoälyavustajan kanssa piirilevyn STEP-tiedoston reikien ja komponenttien korkeuksien perusteella. Vaatimukset ja ratkaisut (kiinnitystapa, napin toiminta, klipsin malli ja käyttöasento) käytiin läpi ja korjattiin iteratiivisesti SolidWorks-kokoonpanossa tehtyjen tarkistusten pohjalta.

| | |
|---|---|
| Ulkomitat | **52 × 88 × 18,6 mm**, vyöklipsin kanssa 25,7 mm |
| Osat | pohja, kansi, vyöklipsi, napin painin |
| Akku | levyn vieressä, kehdon kulmat + kaksipuolinen vaahtomuoviteippi |
| Käyttöasento | pohja kehoa vasten, pitkä sivu vaakatasossa |

### Kiinnitykset
Kaikki kiinnikkeet ovat **nailonia (M2)**, koska levyn alapinta on paljasta kuparia (jyrsitty levy, ei juotosmaskia) eikä metalli saa koskea siihen.

| Liitos | Toteutus |
|---|---|
| Piirilevy → pohja | 2 nailonvälikepylvästä (M-F 10 mm): urospää levyn ja tornin läpi pohjan mutteriin. Lisäksi OLEDin kulmaruuvi tornin mutteriin ja kohdistustappi summerin vieressä. |
| Kansi → pohja | 4 × M2×6: kaksi välikepylväiden yläpäihin, kaksi takakulmien pilareiden sivu-uriin työnnettyihin muttereihin |
| OLED, MPU → piirilevy | M2×8 + välike 2,6 mm + mutteri levyn alla |

Mutterit on sijoitettu niin, että ruuvi vetää mutteria aina muovia vasten, ei kiinnitettävää osaa vasten. Pohjan pyöreisiin mutterikoloihin mutteri painetaan kuumalla kolvilla, jolloin sen kulmat painuvat muoviin eikä se pyöri.

### Nappi
Kanteen on muotoiltu pehmeäreunainen kraateri, jonka pohjalla on irrallinen painin. Painin lepää piirilevyn oman napin päällä, ja kannen alla oleva ohjausputki pitää sen suorassa ja estää sitä karkaamasta. Napin oma jousi palauttaa painimen. Ratkaisussa ei ole taipuvia muoviosia, jotka väsyisivät, eikä se vaadi muutoksia piirilevyyn. Kraateri estää myös vahingossa painamisen, kun laite on vyöllä.

Ensimmäisessä luonnoksessa nappi toimi kanteen leikatulla joustokielellä. Taivutusvenymäksi laskettiin noin 2 %, mikä on liikaa toistuvalle taivutukselle PLA:lla ja PETG:llä, joten ratkaisu vaihdettiin.

### Vyöklipsi

![Kotelo takaa: saranoitu vyöklipsi ja painolevy](../../images/06_kotelo/59_kotelo_takaa_vyoklipsi.png)

- Sarana kotelon pohjassa, akselina pätkä 1,75 mm:n tulostuslankaa. Akselin päät lämmitetään nupeiksi, jolloin akseli lukittuu.
- Painolevyn ja pohjan välissä on puristusjousi (Ø 5 mm). Kun painolevyä ja koteloa puristaa yhteen, varren alapää aukeaa noin 8 mm. Kun irrottaa otteen, jousi puristaa varren vyötärönauhaa vasten.
- Varsi on 66 mm leveä ja muodoltaan superellipsi, jossa ei ole teräviä kulmia.

### Muut ratkaisut
- TP4056:n USB-C-liitin on kotelon päätyseinässä, joten latauksessa koteloa ei tarvitse avata. Läpimenevä aukko on liittimen kokoinen (9,7 × 4,0 mm). Ulkopinnassa on matala syvennys kaapelin kumiosalle, koska liittimen etupinta on 2,4 mm seinän ulkopinnan sisäpuolella.
- ESP:n oma USB jää kotelon sisään. Ohjelmointi tehdään ennen kokoamista tai kansi auki.
- Kotelon korkeuden määräävät pystyvastukset (9,6 mm). Kannen alle jää 0,4 mm, joten vastusten jalkalenkit tarkistetaan juotoksen jälkeen. Levyn alapuolen piikit ja summerin jalat lyhennetään noin 2 mm:iin.

### Avoimet asiat
- MPU:n kiinnitysreikä on versiossa B M3-kokoinen, mutta kotelomallissa siinä on M2-ruuvi. Toisen MPU-reiän vieressä on mallissa komponentti, joten siihen ei ole sijoitettu ruuvia.
- Toleranssit (mutterikolot, pilarin ura, painimen ohjausputki) tarkistetaan ensimmäisestä tulosteesta.

## Vesitiiviys

Tavoitteena on roiske- ja hikiveden kesto puhelimen tapaan, jotta laitteella voi harjoitella kentällä kevyessä sateessa. Täyttä vesitiiviyttä ei tavoitella, eikä laitetta ole testattu minkään IP-luokan mukaan.

Latausaukkoa (USB-C) ja painimen rakoa ei tiivistetä tässä versiossa. Aukkoon voidaan myöhemmin lisätä erikseen ostettava tulppa ja napin päälle TPU-kalvo.

## Seuraavat vaiheet

1. Ensimmäinen tuloste (PETG) ja sovitus: USB-C-aukko, mutterikolot, OLED-ikkuna, painimen liike ja klipsin jousi.
2. Toleranssien korjaus tulosteen perusteella.
3. Kokoaminen ja testaus juoksuharjoituksessa.
