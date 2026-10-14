# 7. Jatkokehitys

[← Takaisin](../../README.fi.md)

## Monilaiteversio

Useampi laite voidaan yhdistää toisiinsa langattomasti (ESP32-C3:ssa on Bluetooth). Silloin laitteet antavat lähtömerkin samanaikaisesti ja mittaavat jokaisen juoksijan reaktioajan samasta lähdöstä. Parhaimmillaan laitetta voisi käyttää jopa kilpailutilanteissa.

Monilaiteversiossa laite tarvitsisi lisää käyttöliittymää, esimerkiksi:
- Bluetooth-yhteyden muodostamisen laitteiden välille
- reaktioaika- ja sijoitusdatan selaamisen ja analysoinnin

## Ylimääräiset napit prototyyppivaiheessa

Prototypointiin käytettävässä alustalevyssä on varattu kolme nappia, vaikka sovellus käyttää vain yhtä. Ylimääräiset napit jätetään varalle mahdollisia lisäominaisuuksia, kuten edellä kuvattua monilaiteversiota, varten. Jos toimintoja lisätään, uutta levykierrosta ei tarvita.

## Prototyyppi vs. tuotantoversio

Nykyinen laite on prototyyppi, ja siinä on tietoisesti varaa kehitykselle. Kaupallisessa versiossa:
- ylimääräiset komponentit ja turhat kulut karsittaisiin pois

*TODO: Mitä muuta muuttuisi? Esimerkiksi moduulit vs. omat piirit, levyn kerrosmäärä ja komponenttityyppi, kotelon valmistustapa, koko ja kustannukset.*
