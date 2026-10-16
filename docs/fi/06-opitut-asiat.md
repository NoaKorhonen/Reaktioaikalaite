# 6. Opitut asiat

[← Takaisin](../../README.fi.md)

Tähän on koottu havainnot ja virheet, jotka tulivat vastaan suunnittelun aikana. Kuvat vaiheista löytyvät kansiosta [`images/`](../../images/).

## Kytkentäkaavio

- **Akun suojaus melkein ohittui.** Alkuperäisessä kaaviossa TP4056:n B− ja OUT− olivat molemmat GND-verkossa. Laite olisi toiminut, mutta levyn kupari olisi ohittanut suojapiirin transistorit. Opittu asia: moduulin padit, jotka näyttävät samalta (kaksi miinusta), eivät välttämättä ole samaa verkkoa. Korjauksena tehtiin oma BAT−-verkko. Sama asia tuli vastaan myöhemmin USB-pään IN−-padin kanssa.
- **Väärä symboli:** OLEDille valittiin aluksi 8-pinninen symboli, vaikka moduulissa on 4 pinniä.
- **ERC-virheet virtapinneistä:** KiCad ei tiedä, että moduulin virtapinniin tulee jännite ulkoisesta lähteestä. PWR_FLAG-merkinnät poistivat virheet.
- **Verkkojen nimet** kannattaa valita tehtävän mukaan (VBAT, BAT−), ei moduulin padimerkintöjen mukaan (OUT+, B−). Sama verkko kulkee monen osan kautta, ja nimen pitää kertoa sen merkitys.

## Pinnien vaihto (pin swapping)

Kaaviota piirtäessä pinnit valittiin vapaasti, mutta piirilevyllä selvisi, että ne aiheuttivat risteyksiä ja pitkiä kiertoja. ESP32-C3:n GPIO-matriisin ansiosta I2C ja digitaalipinnit voi ohjata lähes mihin tahansa pinniin, joten pinnijärjestys muutettiin vastaamaan osien järjestystä levyllä. Muutos tehtiin kaavioon, piirilevyyn ja ohjelmaan. Rajoitukset pitää silti tarkistaa: ADC-kanavat, herätyspinnit, strapping-pinnit ja USB-pinnit.

## Jalanjäljet ja mitat

- **TP4056-moduuli ei noudata 2,54 mm:n jakoa.** Muut moduulit (ESP, MPU ja OLED) sopivat suoraan, koska ne käyttävät vakiopiikkirimoja. TP4056:n padit taas ovat eri valmistajilla eri kohdissa. Tähän moduuliin tarvittiin oma jalanjälki, joka tehtiin kuvan ja viivaimen avulla.
- **Myös avustajan antama tieto voi olla väärin.** Clauden ensimmäinen TP4056-padijärjestys oli peilikuva. Se huomattiin vertaamalla jalanjälkeä moduulin kuvaan ennen kuin mitään jyrsittiin. Väärällä järjestyksellä akku olisi kytkeytynyt väärin päin.
- **Paperitesti löysi virheen, jota CAD ei löytänyt.** USB-pään padit olivat 0,4 mm liian kaukana toisistaan. CAD-kokoonpano vertasi levyä netistä ladattuun malliin, mutta vain paperitesti vertasi levyä oikeaan moduuliin.
- **Netistä ladatut 3D-mallit voivat olla epätarkkoja.** ESP-mallin rivien väli oli 18 mm oikean 15,24 mm:n sijaan, ja KiCadin summerimalli oli eri kokoinen kuin ostettu summeri. Mallit tarkistetaan mittaamalla ennen kuin niihin luotetaan.
- Moduulien jalanjäljet näyttävät vain piikkirimat, joten moduulin todellinen koko pitää piirtää apuviivoiksi.

## Piirilevy ja kuparitäyttö

- **Nimiöverkkojen etuliite:** KiCad lisää nimiöillä nimetyille verkoille etuliitteen "/". Ilman sitä verkkoluokan sääntö ei osu oikeaan verkkoon.
- **Ruudukon origo:** tarkka sijoittelu *Sijoita suhteessa* -toiminnolla (Shift+P) toimii vain, jos origo on oikeassa kohdassa.
- **Johdotusjärjestys:** ensin vedetty pitkä BAT+-johdin kiersi OLEDin ympäri ja muodosti "muurin", joka esti muita reittejä. Ratsulangat kannattaa katsoa ensin ja miettiä, voiko osia siirtää tai kääntää.
- **Saarekkeet kuparitäytössä:** kun johdin sulkee kanavan, osa GND-padeista jää irti muusta maasta. Saarekkeet syntyivät usein silmukoista, joissa verkko palasi samaan ESP:n liittimeen. Ne korjattiin siirtämällä johtimia ja osia. Muutama korjausidea, kuten J6:n siirto oikealle ja summerin kääntö, oli omia.
- **Komponentin sisäinen kytkentä siltana:** napin samannumeroiset jalat ovat sisäisesti yhteydessä, joten nappi toimii siltana ilman hyppylankaa. Ratkaisu pitää perustella ja tarkistaa yleismittarilla.
- **Jalanjäljen päivitys kirjastosta** luo padit uudelleen, jolloin DRC:n poissulut pitää tehdä uudelleen.

## Mekaniikka

- **Uloke-moduuli värähtelee.** MPU yhden piikkirivin varassa on kuin ulokepalkki, ja kiihtyvyysanturi mittaa myös oman värähtelynsä. Kiinnitys molemmista päistä on mittauksen kannalta tärkeä, ei vain mekaaninen asia.
- **Ruuviliitos pitää puristuksella, ei reiän tiukkuudella.** Väljä reikä on konetekniikassa normaali käytäntö (esim. M3-ruuville 3,2 mm). Moduulin tarkan paikan määrää juotettu piikkirima.
- **Jyrsityn levyn alapinta on paljasta kuparia.** Kaikki, mikä koskettaa sitä (mutterit, aluslevyt, tornit), pitää suunnitella sen mukaan.

## Työtapa

- **Testaa ennen kuin juotat.** Versiota A käytettiin sovitukseen ja mittauksiin juottamatta moduuleja, jotta samat moduulit voidaan siirtää versioon B. Ohjelma testataan koekytkentälevyllä.
- **Iteroi versioittain.** Uutta levyä ei tehty pelkän yhden korjauksen takia, vaan havainnot kerättiin, ja versioon B tehtiin kaikki korjaukset kerralla.
- **Tunnista, milloin pysähtyä.** TP4056-mallin korjaaminen SolidWorksissa vei tunteja ilman tulosta. Kotelon kannalta riittävä tarkkuus oli jo saavutettu, joten työ siirrettiin toiseen tapaan (skriptillä generoitu malli).
