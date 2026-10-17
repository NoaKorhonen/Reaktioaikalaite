# 7. Jatkokehitys

[← Takaisin](../../README.fi.md)

## Monilaiteversio

Useampi laite voidaan yhdistää toisiinsa langattomasti (ESP32-C3:ssa on Bluetooth ja WiFi). Silloin laitteet antavat lähtömerkin samanaikaisesti ja mittaavat jokaisen juoksijan reaktioajan samasta lähdöstä. Parhaimmillaan laitetta voisi käyttää jopa kilpailutilanteissa.

Monilaiteversio vaatisi:
- käyttöliittymän laitteiden yhdistämiseen ja reaktioaika- ja sijoitusdatan tarkasteluun. Tähän tarvittaisiin lisää nappeja tai puhelinsovellus.
- radion kantaman testauksen. Nykyisessä levyssä ESP:n antennin alla on kuparitäyttöä. Kantama mitataan esimerkiksi puhelimen nRF Connect -sovelluksella (RSSI eri etäisyyksillä), ja tarvittaessa antennin alle lisätään kuparin kieltoalue.
- tarkan ajoituksen laitteiden välillä, jotta lähtömerkki tulee kaikista laitteista samaan aikaan.

### Napit
Alun perin harkitussa PCBWay-piirilevyssä oli kolme nappia. Ajatus oli käyttää yhtä ja jättää kaksi varalle monilaiteversion toimintoja varten, jolloin uutta levykierrosta ei olisi tarvittu. Oma piirilevy suunniteltiin yhdelle napille. ESP:n vapaita pinnejä (J2-rivi) on kuitenkin jäljellä, joten nappeja voi lisätä seuraavaan levyversioon.

## Seuraavan version korjauslista

- ohjelman pinnit piirilevyn mukaisiksi ja akun jännitteen näyttö (BAT_ADC)
- liikekynnyksen kalibrointi oikealla laitteella lantiolla
- USB-C-aukon tulppa
- kotelon ensimmäinen tuloste ja toleranssien korjaus (vyöklipsi on mallinnettu)
- 100 nF:n kondensaattori BAT_ADC:n ja GND:n välille tasaamaan lukemaa (valinnainen)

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
| Elektroniikka | valmiit moduulit (ESP-kehityskortti, GY-521, OLED-moduuli, TP4056-moduuli) piikkirimoilla | piirit juotettuina suoraan omalle levylle: ESP32-C3-piiri tai -moduuli, pieni IMU-piiri, latauspiiri ja suojapiiri | moduuleissa on paljon turhaa: omat piirilevyt, regulaattorit, ledit, USB-liittimet ja piikkirimat. Ne kasvattavat kokoa, painoa, virrankulutusta ja hintaa |
| Piirilevy | yksipuolinen, jyrsitty, läpiladottavat osat | 2–4-kerroksinen tehdaslevy, pintaliitososat, juotosmaski ja pinnoitetut läpiviennit | johtimet voivat risteytä, maataso saadaan omaksi kerroksekseen, ja levy voidaan koota koneellisesti |
| Koko | levy 47 × 60 mm, kotelo noin 52 × 88 × 20 mm | levy murto-osan nykyisestä, laite selvästi ohuempi | korkeutta lisäävät nyt piikkirimat ja moduulien päällekkäisyys |
| Kotelo | 3D-tulostettu, ruuvikiinnitys, USB-C-aukko tiivistämättä | ruiskuvalettu, tiiviste saumoissa, tiivis liitin tai johdoton lataus | tasainen laatu, todellinen vedenkestävyys ja testattu IP-luokka |
| Ohjelmointi | ESP:n oma USB, kansi auki | testipisteet levyllä, ohjelmointi tuotannossa ennen kokoonpanoa | käyttäjä ei avaa laitetta |
| Kustannukset | moduulit ja yksittäiset osat vähittäishintaan | komponentit suurissa erissä halvemmalla, mutta kertaluonteiset kulut (piirilevyn suunnittelu, ruiskuvalumuotti, sertifioinnit) | kappalehinta laskee vasta suurilla määrillä |

Prototyypin ratkaisut eivät ole virheitä, vaan ne on valittu tätä vaihetta varten. Moduulien ansiosta levyn sai suunniteltua, jyrsittyä ja koottua itse, ja jokaisen osan pystyy vaihtamaan ja testaamaan erikseen.
