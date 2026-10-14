# 1. Suunnittelun lähtökohdat ja historia

[← Takaisin](../../README.fi.md)

## Tavoite

Tavoitteena on harjoituskäyttöön tarkoitettu laite, joka mittaa pikajuoksun lähdön reaktioajan ilman erillistä lähettäjää tai ajanottojärjestelmää. Laitteen pitää olla:

- kevyt ja niin pieni, että se voidaan kiinnittää juoksijaan
- akkukäyttöinen ja USB:llä ladattava
- roiske- ja hikiveden kestävä (ei täysin vesitiivis, vaan puhelimen tapaan kestävä harjoituksiin kentällä kevyessä sateessa)
- helppo käyttää yhdellä napilla

## Kiinnityskohta

Kiinnityskohdiksi harkittiin rannetta, rintaa sekä lantiota tai alaselkää. Lantio tai alaselkä valittiin, koska siinä signaali on selkein suhteessa käyttömukavuuteen. Ranteen liike ei kerro koko kehon liikkeellelähdöstä yhtä luotettavasti.

## Vaiheet

### 1. Simulointi (Wokwi)
Toiminta testattiin ensin Wokwi-simulaattorissa ESP32-C3:lla ja Arduino-ympäristössä. Simuloinnissa lukittiin pinnijärjestys: MPU6050 SDA → GPIO4, SCL → GPIO5, nappi → GPIO3 ja summeri → GPIO6.

### 2. Näytön valinta
Nokia 5110 -näytön sijaan valittiin 0,96" SSD1306 OLED, koska se on pienempi ja ohuempi ja koska se jakaa saman I2C-väylän MPU6050:n kanssa. Näin näyttö ei vie ylimääräisiä pinnejä.

### 3. Valmis piirilevy vai oma?
Harkinnassa oli valmiin avoimen lähdekoodin piirilevysuunnitelman tilaaminen (ESPokeWalker-pohjainen, PCBWay). Se perustui pintaliitoskomponentteihin ja omaan ESP32-C3-piiriin. Sen [osaluettelo](../../hardware/bom/archive/BOM_PCBWay_Community.csv) on tallennettu vertailun vuoksi.

Lopulta päädyttiin suunnittelemaan oma piirilevy, koska:
- koulun professori oli tehnyt oman levynsä koulun laitteilla ja arvioi, että myös tämä levy onnistuu niillä
- levyn ei tarvitse olla 4-kerroksinen (koulun laitteilla ei voi tehdä 4-kerroksista levyä)
- valmiiden moduulien käyttö (ESP32-C3 Super Mini, GY-521, OLED, TP4056) tekee levystä niin yksinkertaisen, että se onnistuu **yksipuolisena**
- oma levy saa olla minkä muotoinen tahansa, joten se voidaan mitoittaa suoraan koteloon sopivaksi

Myös aiempi pintaliitosversion komponenttitilaus hylättiin, kun suunnitelma muuttui moduulipohjaiseksi.

### 4. Kotelon ja levyn mitoitus
Alkuperäinen tavoite oli kotelo, jonka sisämitat ovat noin 73 × 50 mm. Akun pinoaminen levyn alle olisi tehnyt laitteesta noin 22 mm paksun, mikä on liikaa. Siksi akku sijoitettiin levyn viereen ja koteloa pidennettiin. Noin 8 cm pituus todettiin vielä sopivaksi.

### 5. Piirilevyn suunnittelu ja valmistus
Kytkentäkaavio ja piirilevy suunniteltiin KiCadissa. Se oli ensimmäinen KiCad-projekti. Professorin ohje koulun jyrsimelle: muita käytännön rajoitteita ei ole, mutta johtimet eivät saa olla alle 0,5 mm. Suunnittelu aloitettiin kytkentäkaaviosta. Levyn versio A jyrsittiin lokakuussa 2026. Katso [Piirilevy](03-piirilevy.md).

## Keskeiset päätökset

| Päätös | Perustelu |
|---|---|
| Kiinnitys lantiolle tai alaselkään | selkein signaali suhteessa käyttömukavuuteen |
| Summeri värinämoottorin sijaan | toimii myös ryhmälähtöjen lähettäjänä |
| SSD1306 OLED | pieni ja ohut, jakaa I2C-väylän anturin kanssa |
| Oma yksipuolinen jyrsitty levy | moduulit tekevät piiristä yksinkertaisen, levyn voi mitoittaa koteloon |
| Suorakulmainen levy 47 × 60 mm | levyä pidennettiin 58 → 60 mm, jotta summeri mahtuu suoraan levylle |
| Akku levyn vieressä | pinottuna laite olisi ollut noin 22 mm paksu |
| Päälle/pois napilla ja syvä lepotila | ei erillistä virtakytkintä; moduulien virtaledit poistetaan virrankulutuksen pienentämiseksi |
| Akku LP752030, 300 mAh | suojapiirillinen LiPo; suojapiiritön drooniakku hylättiin |
| TP4056:n R_PROG → 5,1 kΩ | latausvirta noin 235 mA sopii 300 mAh akulle (moduulin oletus on liian suuri) |
