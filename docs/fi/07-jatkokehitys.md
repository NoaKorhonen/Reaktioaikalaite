# 7. Jatkokehitys

[← Takaisin](../../README.fi.md)

## Monilaiteversio

Useampi laite voidaan yhdistää toisiinsa langattomasti (ESP32-C6:ssa on Bluetooth LE, Wi-Fi 6 ja IEEE 802.15.4 -radio). Silloin laitteet antavat lähtömerkin samanaikaisesti ja mittaavat jokaisen juoksijan reaktioajan samasta lähdöstä. Parhaimmillaan laitetta voisi käyttää jopa kilpailutilanteissa.

Monilaiteversio vaatisi:
- käyttöliittymän laitteiden yhdistämiseen ja reaktioaika- ja sijoitusdatan tarkasteluun. Tähän tarvittaisiin lisää nappeja tai puhelinsovellus.
- radion kantaman testauksen. v2-levyssä XIAO:n antennin alla on jo kuparin kieltoalue. Kantama mitataan esimerkiksi puhelimen nRF Connect -sovelluksella (RSSI eri etäisyyksillä).
- tarkan ajoituksen laitteiden välillä, jotta lähtömerkki tulee kaikista laitteista samaan aikaan.

### Napit
Alun perin harkitussa PCBWay-piirilevyssä oli kolme nappia. Ajatus oli käyttää yhtä ja jättää kaksi varalle monilaiteversion toimintoja varten, jolloin uutta levykierrosta ei olisi tarvittu. Oma piirilevy suunniteltiin yhdelle napille. XIAO:ssa on kuitenkin vapaita pinnejä (D0, D3, D6–D9), joten nappeja voi lisätä myöhempään levyversioon.

## Seuraavat vaiheet ensimmäisen prototyypin jälkeen

### Kotelo
- Tulostetaan kotelo v7 ja painin v5 ja varmistetaan kaksi avointa asiaa: OLEDin kohdistus ikkunaan ja napin jääminen puristukseen ([Kotelo](05-kotelo.md#prototyypin-tunnetut-ongelmat)).
- USB-C-aukon tulppa.

### Ohjelmisto
- Liikekynnyksen (aluksi 0,25 g) kalibrointi oikeissa pikajuoksun lähdöissä laite lantiolla, tulosnäytön kohina-arvon avulla.
- Laite ei mene syvään lepotilaan USB:n ollessa kytkettynä, jolloin lataus ja ohjelmointi onnistuvat ilman näppäinyhdistelmää.
- Bluetooth-yhteys monilaiteversiota varten.

### Seuraava piirilevyversio (v2, versio B)
- MPU:n jalanjälki piirretään uudelleen ylösalaista asennusta varten, jotta pinninumerot vastaavat rakennettua laitetta.
- Noin 100 kΩ:n alasvetovastus summerin ohjauspinnistä (GPIO18) GND:hen, jotta summeri pysyy hiljaa latauksen, käynnistyksen ja lepotilan aikana.
- Matalampi summeri kotelon ohentamiseksi (nykyinen summeri määrää kotelon korkeudeksi noin 17–18 mm).
- Valinnainen 100 nF:n kondensaattori BAT_ADC:n ja GND:n välille tasaamaan lukemaa.

## Prototyyppi vs. tuotantoversio

Nykyinen laite on prototyyppi, jonka ratkaisut on valittu opiskelijan resursseilla tehtävän yksipuolisen jyrsityn levyn ehdoilla. Tuotantoversiossa ylimääräiset komponentit ja turhat kulut karsittaisiin pois.

Prototyypin kompromisseja, jotka muuttuisivat tuotantoversiossa:
- napin sisäistä kytkentää käytetään siltana, koska yksipuolisella levyllä johtimet eivät voi risteytä. Kaksikerroksisella levyllä jalat yhdistettäisiin kuparilla.
- valmiit moduulit piikkirimoilla nostavat laitteen korkeutta.
- jyrsitty levy ilman juotosmaskia ja läpivientipinnoitusta.
- 3D-tulostettu kotelo ilman sertifioitua tiivistystä.

### Mitä tuotantoversiossa muuttuisi

| Osa-alue | Prototyyppi | Tuotantoversio | Miksi |
|---|---|---|---|
| Elektroniikka | valmiit moduulit (XIAO ESP32-C6 -kortti, GY-521, OLED-moduuli) piikkirimoilla | piirit juotettuina suoraan omalle levylle: ESP32-C6-piiri tai -moduuli, pieni IMU-piiri, latauspiiri ja suojapiiri | moduuleissa on paljon turhaa: omat piirilevyt, regulaattorit, ledit, USB-liittimet ja piikkirimat. Ne kasvattavat kokoa, painoa, virrankulutusta ja hintaa |
| Piirilevy | yksipuolinen, jyrsitty, läpiladottavat osat | 2–4-kerroksinen tehdaslevy, pintaliitososat, juotosmaski ja pinnoitetut läpiviennit | johtimet voivat risteytä, maataso saadaan omaksi kerroksekseen, ja levy voidaan koota koneellisesti |
| Koko | levy 47 × 60 mm, kotelo 52,5 × 85 × 17,8 mm | levy murto-osan nykyisestä, laite selvästi ohuempi | korkeutta lisäävät nyt piikkirimat ja moduulien päällekkäisyys |
| Kotelo | 3D-tulostettu, ruuvikiinnitys, USB-C-aukko tiivistämättä | ruiskuvalettu, tiiviste saumoissa, tiivis liitin tai johdoton lataus | tasainen laatu, todellinen vedenkestävyys ja testattu IP-luokka |
| Ohjelmointi | XIAO:n USB-C kotelon aukon kautta | testipisteet levyllä, ohjelmointi tuotannossa ennen kokoonpanoa | käyttäjä ei avaa laitetta |
| Kustannukset | moduulit ja yksittäiset osat vähittäishintaan | komponentit suurissa erissä halvemmalla, mutta kertaluonteiset kulut (piirilevyn suunnittelu, ruiskuvalumuotti, sertifioinnit) | kappalehinta laskee vasta suurilla määrillä |

Prototyypin ratkaisut eivät ole virheitä, vaan ne on valittu tätä vaihetta varten. Moduulien ansiosta levyn sai suunniteltua, jyrsittyä ja koottua itse, ja jokaisen osan pystyy vaihtamaan ja testaamaan erikseen.
