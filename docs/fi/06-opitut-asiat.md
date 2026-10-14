# 6. Opitut asiat

[← Takaisin](../../README.fi.md)

Tähän on koottu havainnot ja virheet, jotka tulivat vastaan suunnittelun aikana. Kuvat vaiheista löytyvät kansiosta [`images/`](../../images/).

## Kytkentäkaavio

- **Väärä symboli:** OLEDille valittiin aluksi 8-pinninen symboli, vaikka moduulissa on 4 pinniä. Virhe korjattiin vaihtamalla symboli.
- **ERC-virheet virtapinneistä:** KiCad ei tiedä, että moduulin virtapinniin tulee jännite ulkoisesta lähteestä. Virhe poistui, kun virtaverkkoihin lisättiin PWR_FLAG-merkinnät.
- **OLEDin pinnijärjestys** vaihtelee valmistajan mukaan. Se pitää tarkistaa fyysisestä moduulista eikä luottaa symboliin.

## Jalanjäljet

- Osalle komponenteista valittiin aluksi vahingossa väärät jalanjäljet. Ne korjattiin, ja jalanjäljet tarkistettiin listana ennen piirilevylle siirtymistä.
- Moduulien jalanjäljet näyttävät vain piikkirimat. Moduulin todellinen koko pitää piirtää apuviivoiksi, muuten päällekkäisyydet eivät näy.

## Piirilevy

- **Nimiöverkkojen etuliite:** KiCad lisää nimiöillä nimetyille verkoille etuliitteen "/". Ilman sitä verkkoluokan sääntö ei osu oikeaan verkkoon.
- **Ruudukon origo:** Tarkka sijoittelu onnistuu *Sijoita suhteessa* -toiminnolla (Shift+P), mutta vain jos ruudukon origo on oikeassa kohdassa. Väärä origo siirsi osia väärin.
- **Varoalueet (courtyard):** DRC tunnistaa varoalueiden päällekkäisyydet ja varoalueen menemisen levyn reunan yli. Näiden takia ESP siirrettiin 0,5 mm ja vastussarakkeiden väli kasvatettiin 3,5 mm:iin.
- **Johdotusjärjestys:** Ensin vedetty pitkä virtajohdin voi sulkea reitit kaikilta muilta johtimilta. Ratsulangat kannattaa katsoa ensin ja miettiä, voiko osia siirtää tai kääntää risteysten vähentämiseksi.
- **Kiinnitysreiät kaksoiskäytössä:** OLEDin kiinnitysreiät kiinnittävät samalla levyn yläosan koteloon.

## Suunnittelu yleisesti

- Levyn koko kannattaa sitoa koteloon. Levyä pidennettiin 2 mm, jotta summeri mahtui suoraan levylle. Erillistä johdotettua summeria ei siis tarvittu, mikä on käytössä mukavampi ja näyttää siistimmältä.
- Valmiiden moduulien käyttö yksinkertaisti levyn niin paljon, että se voitiin tehdä yksipuolisena ja jyrsiä itse.
