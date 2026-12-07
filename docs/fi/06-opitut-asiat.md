# 6. Opitut asiat

[← Takaisin](../../README.fi.md)

Tähän on koottu havainnot ja virheet, jotka tulivat vastaan suunnittelun aikana. Kuvat vaiheista löytyvät kansiosta [`images/`](../../images/).

## Kytkentäkaavio

- **Akun suojaus melkein ohittui.** Alkuperäisessä kaaviossa TP4056:n B− ja OUT− olivat molemmat GND-verkossa. Laite olisi toiminut, mutta levyn kupari olisi ohittanut suojapiirin transistorit. Opittu asia: moduulin padit, jotka näyttävät samalta (kaksi miinusta), eivät välttämättä ole samaa verkkoa. Korjauksena tehtiin oma BAT−-verkko. Sama asia tuli vastaan myöhemmin USB-pään IN−-padin kanssa.
- **Väärä symboli:** OLEDille valittiin aluksi 8-pinninen symboli, vaikka moduulissa on 4 pinniä.

  | | |
  |---|---|
  | ![Ennen: OLED 8-pinnisellä symbolilla](../../images/02_kytkentakaavio/11_mpu_oled_virhe_oled_8_pinnia.png) | ![Jälkeen: korjattu 4-pinniseksi](../../images/02_kytkentakaavio/12_mpu_oled_korjattu.png) |
  | *Ennen: OLED 8-pinnisellä symbolilla* | *Jälkeen: korjattu 4-pinniseksi* |

- **ERC-virheet virtapinneistä:** KiCad ei tiedä, että moduulin virtapinniin tulee jännite ulkoisesta lähteestä. PWR_FLAG-merkinnät poistivat virheet.

  ![ERC-virheet ennen PWR_FLAG-merkintöjä](../../images/02_kytkentakaavio/17_erc_virheet_pwr_flag.png)

- **Verkkojen nimet** kannattaa valita tehtävän mukaan (VBAT, BAT−), ei moduulin padimerkintöjen mukaan (OUT+, B−). Sama verkko kulkee monen osan kautta, ja nimen pitää kertoa sen merkitys.

## Pinnien vaihto (pin swapping)

Kaaviota piirtäessä pinnit valittiin vapaasti, mutta piirilevyllä selvisi, että ne aiheuttivat risteyksiä ja pitkiä kiertoja. ESP32:n GPIO-matriisin ansiosta I2C ja digitaalipinnit voi ohjata lähes mihin tahansa pinniin, joten pinnijärjestys muutettiin vastaamaan osien järjestystä levyllä. Muutos tehtiin kaavioon, piirilevyyn ja ohjelmaan. Rajoitukset pitää silti tarkistaa: ADC-kanavat, herätyspinnit, strapping-pinnit ja USB-pinnit. Samaa menetelmää käytettiin uudelleen, kun levy suunniteltiin uudelleen XIAO ESP32-C6:lle.

## Käyttöönotto ja vianetsintä

- **Moduulin jalanjäljen pinnijärjestys tarkistetaan oikeasta moduulista ja huomioiden, kummalta puolelta se asennetaan.** MPU:n jalanjälki oli peilikuva GY-521:n todellisesta pinnijärjestyksestä. Moduulin asentaminen toiselta puolelta peilaa järjestyksen uudelleen.
- **Jatkuvuusmittaus kaaviota vastaan ei löydä jalanjälkivirhettä.** Johtimet noudattivat kaaviota täydellisesti; virhe oli padien fyysisessä järjestyksessä. Mittaa moduulin painettuihin pinninimiin asti.
- **Virtaledi kertoo vain, että jännitettä on.** MPU:n ledi paloi suojadiodin kautta, vaikka anturin syöttö oli väärässä pinnissä.
- **Vianetsintä poissulkemalla:** OLED vastasi samalla väylällä, joten ohjelmisto ja väylä voitiin sulkea pois ennen kuin laitteistoon koskettiin.
- **Väylän lepotilan lukeminen on nopea oikosulkutesti.** SDA:n ja SCL:n pitää olla levossa molempien 1. SDA = 1, SCL = 0 osoitti suoraan, että SCL oli oikosulussa maahan, ilman yleismittaria.
- **Tinasillat tarkistetaan uudelleenjuotoksen jälkeen.** GY-521:ssä GND ja SCL ovat vierekkäiset pinnit.
- **Kloonit voivat poiketa alkuperäisestä.** MPU vastaa WHO_AM_I = 0x72 eikä 0x68, ja valmiit kirjastot voivat hylätä sen. Rekisterien lukeminen suoraan poistaa riippuvuuden.
- **Pinnit, joita ohjelma ei ohjaa, tarvitsevat määritellyn tilan.** Aktiivinen summeri soi latauksen ja ohjelman latauksen aikana, koska sen ohjauspinni kelluu. Alasvetovastus korjaa tämän seuraavassa versiossa.
- **Vaikeaa korjausta ei kannata pakottaa.** 0603-vastuksen vaihto TP4056-moduuliin ei onnistunut käsin. Siirtyminen mikrokontrollerikorttiin, jossa on sopiva sisäänrakennettu laturi, oli siistimpi ratkaisu kuin moduulin korjaamisen jatkaminen.

## Jalanjäljet ja mitat

- **TP4056-moduuli ei noudata 2,54 mm:n jakoa.** Muut moduulit (ESP, MPU ja OLED) sopivat suoraan, koska ne käyttävät vakiopiikkirimoja. TP4056:n padit taas ovat eri valmistajilla eri kohdissa. Tähän moduuliin tarvittiin oma jalanjälki, joka tehtiin kuvan ja viivaimen avulla.
- **Lähteiden tieto pitää tarkistaa.** Ensimmäinen arvioitu TP4056-padijärjestys oli peilikuva. Se huomattiin vertaamalla jalanjälkeä moduulin kuvaan ennen kuin mitään jyrsittiin. Väärällä järjestyksellä akku olisi kytkeytynyt väärin päin.
- **Paperitesti löysi virheen, jota CAD ei löytänyt.** USB-pään padit olivat 0,4 mm liian kaukana toisistaan. CAD-kokoonpano vertasi levyä netistä ladattuun malliin, mutta vain paperitesti vertasi levyä oikeaan moduuliin.
- **Netistä ladatut 3D-mallit voivat olla epätarkkoja.** ESP-mallin rivien väli oli 18 mm oikean 15,24 mm:n sijaan, ja KiCadin summerimalli oli eri kokoinen kuin ostettu summeri. Mallit tarkistetaan mittaamalla ennen kuin niihin luotetaan.
- Moduulien jalanjäljet näyttävät vain piikkirimat, joten moduulin todellinen koko pitää piirtää apuviivoiksi.

## Piirilevy ja kuparitäyttö

- **Nimiöverkkojen etuliite:** KiCad lisää nimiöillä nimetyille verkoille etuliitteen "/". Ilman sitä verkkoluokan sääntö ei osu oikeaan verkkoon.
- **Ruudukon origo:** tarkka sijoittelu *Sijoita suhteessa* -toiminnolla (Shift+P) toimii vain, jos origo on oikeassa kohdassa.

  | | |
  |---|---|
  | ![Väärä origo J1:n kulmassa](../../images/05_piirilevy/53_vaara_origo_J1_sivun_kulmassa.png) | ![Oikea origo levyn vasemmassa yläkulmassa](../../images/05_piirilevy/52_ruudukon_origo.png) |
  | *Väärä origo J1:n kulmassa* | *Oikea origo levyn vasemmassa yläkulmassa* |

- **Johdotusjärjestys:** ensin vedetty pitkä BAT+-johdin kiersi OLEDin ympäri ja muodosti "muurin", joka esti muita reittejä. Ratsulangat kannattaa katsoa ensin ja miettiä, voiko osia siirtää tai kääntää.
- **Saarekkeet kuparitäytössä:** kun johdin sulkee kanavan, osa GND-padeista jää irti muusta maasta. Saarekkeet syntyivät usein silmukoista, joissa verkko palasi samaan ESP:n liittimeen. Ne korjattiin siirtämällä johtimia ja osia. Muutama korjausidea, kuten J6:n siirto oikealle ja summerin kääntö, oli omia.
- **Komponentin sisäinen kytkentä siltana:** napin samannumeroiset jalat ovat sisäisesti yhteydessä, joten nappi toimii siltana ilman hyppylankaa. Ratkaisu pitää perustella ja tarkistaa yleismittarilla.
- **Jalanjäljen päivitys kirjastosta** luo padit uudelleen, jolloin DRC:n poissulut pitää tehdä uudelleen.

## Mekaniikka

- **Uloke-moduuli värähtelee.** MPU yhden piikkirivin varassa on kuin ulokepalkki, ja kiihtyvyysanturi mittaa myös oman värähtelynsä. Kiinnitys molemmista päistä on mittauksen kannalta tärkeä, ei vain mekaaninen asia.
- **Ruuviliitos pitää puristuksella, ei reiän tiukkuudella.** Väljä reikä on konetekniikassa normaali käytäntö (esim. M3-ruuville 3,2 mm). Moduulin tarkan paikan määrää juotettu piikkirima.
- **Jyrsityn levyn alapinta on paljasta kuparia.** Kaikki, mikä koskettaa sitä (mutterit, aluslevyt, tornit), pitää suunnitella sen mukaan.
- **Oikea osa mitataan ennen kuin sen tila lukitaan.** Akun paksuudeksi arvioitiin ensin noin 6 mm; todellinen paksuus on 7,5 mm. Suunniteltu 2 mm:n vaahtomuovi ei mahtunut.
- **Lyhytliikkeinen kytkin jättää pienen toleranssi-ikkunan.** Painonappi liikkuu vain 0,25 mm, mikä on suunnilleen FDM-tulostuksen mittaheiton suuruinen. Painimen laippa, tornin korkeus ja kytkimen korkeus muodostavat toleranssiketjun, ja ensimmäinen painin jäi puristukseen. Tällaiset osat kannattaa iteroida nopeilla testitulosteilla.
- **Korjauksen suunta tarkistetaan.** Yksi OLED-ikkunan korjaus siirsi ikkunaa väärään suuntaan. Korjaus kannattaa kirjata suhteessa osan nimettyyn pintaan ja tarkistaa kokoonpanossa ennen tulostusta.
- **Lämpöinsertit mutterien sijaan.** Insertit antoivat siistimmän rakenteen ja kierteen, joka kestää toistuvat avaukset. Porrastettu reikä toimii toistettavana syvyysrajoittimena insertin painamisessa.

## Työtapa

- **Testaa ennen kuin juotat.** Ensimmäistä levyä käytettiin sovitukseen ja mittauksiin juottamatta moduuleja. Ohjelmisto testattiin vaihe vaiheelta kootulla levyllä erillisillä testiohjelmilla (T01–T04) ennen varsinaista mittausohjelmaa.
- **Iteroi versioittain.** Uutta levyä ei tehty pelkän yhden korjauksen takia. MPU:n virhe korjattiin olemassa olevalle levylle, ja havainnot kerätään seuraavaan versioon.
- **Tunnista, milloin pysähtyä.** Ladatun TP4056-mallin korjaaminen SolidWorksissa vei tunteja ilman tulosta. Kotelon kannalta riittävä tarkkuus oli jo saavutettu, joten työ siirrettiin toiseen tapaan.
