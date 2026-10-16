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
- kotelon vyökiinnike
- 100 nF:n kondensaattori BAT_ADC:n ja GND:n välille tasaamaan lukemaa (valinnainen)

## Prototyyppi vs. tuotantoversio

Nykyinen laite on prototyyppi, jonka ratkaisut on valittu opiskelijan resursseilla tehtävän yksipuolisen jyrsityn levyn ehdoilla. Tuotantoversiossa ylimääräiset komponentit ja turhat kulut karsittaisiin pois.

Prototyypin kompromisseja, jotka muuttuisivat tuotantoversiossa:
- napin sisäistä kytkentää käytetään siltana, koska yksipuolisella levyllä johtimet eivät voi risteytä. Kaksikerroksisella levyllä jalat yhdistettäisiin kuparilla.
- valmiit moduulit piikkirimoilla nostavat laitteen korkeutta.
- jyrsitty levy ilman juotosmaskia ja läpivientipinnoitusta.
- 3D-tulostettu kotelo ilman sertifioitua tiivistystä.

*TODO: Mitä muuttuisi ja miksi? Esimerkiksi moduulit vs. omat piirit, levyn kerrosmäärä ja komponenttityyppi, kotelon valmistustapa, koko ja kustannukset.*
