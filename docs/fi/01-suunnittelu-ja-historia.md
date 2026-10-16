# 1. Suunnittelun lähtökohdat ja historia

[← Takaisin](../../README.fi.md)

## Tavoite

Tavoitteena on harjoituskäyttöön tarkoitettu laite, joka mittaa pikajuoksun lähdön reaktioajan ilman erillistä lähettäjää tai ajanottojärjestelmää. Laitteen pitää olla:

- kevyt, ohut ja niin pieni, että se voidaan kiinnittää juoksijaan
- akkukäyttöinen ja USB-C:llä ladattava
- roiske- ja hikiveden kestävä (ei täysin vesitiivis, vaan puhelimen tapaan kestävä harjoituksiin kentällä kevyessä sateessa)
- helppo käyttää yhdellä napilla

Tavoite on saada toimiva prototyyppi portfolioon vuoden 2026 loppuun mennessä.

## Aikajana

| Ajankohta | Vaihe |
|---|---|
| 8.9. | Idea: lantiolle kiinnitettävä klipsimäinen laite (inspiraationa juoksun väliaikatransponderit), joka antaa lähtömerkin ja mittaa liikkeellelähdön IMU-anturilla. Alustaksi harkittiin aluksi XIAO ESP32C3 -kehityskorttia. |
| 15.–25.9. | Kytkentä ja ohjelma testattiin Wokwi-simulaattorissa (ESP32-C3, MPU6050, OLED, nappi, summeri). Ohjelman V1-logiikka valmistui. |
| 22.–28.9. | Komponenttivalinnat (Super Mini, OLED, TP4056, summeri). Ensimmäinen suunnitelma oli koota laite reikälevyille ja tehdä kotelo laatikkomallien pohjalta. |
| 29.9.–5.10. | Harkittiin valmiin avoimen lähdekoodin piirilevyn (ESPokeWalker, 4-kerroksinen, pyöreä Ø 48 mm) tilaamista koottuna PCBWaylta. Tarjousta pyydettiin, mutta polusta luovuttiin. |
| 5.–9.10. | Päätös suunnitella oma yksipuolinen piirilevy KiCadissa ja jyrsiä se koululla. Kytkentäkaavio, jalanjäljet ja sijoittelu. |
| 11.–12.10. | Johdotus ja kuparitäyttö, pinnijärjestyksen optimointi, akun suojauksen korjaus (BAT−), oma TP4056-jalanjälki. |
| 12.–14.10. | **Versio A jyrsitty**, sovitustesti onnistui. Versioon B lisättiin MPU:n kiinnitysreiät. |
| 15.–16.10. | TP4056:n tukipadit, paperitesti ja padien korjaus. Piirilevyn 3D-malli vietiin SolidWorksiin ja kotelon kokoonpano aloitettiin. |

## Kiinnityskohta

Kiinnityskohdiksi harkittiin rannetta, rintaa sekä lantiota tai alaselkää. Lantio tai alaselkä valittiin, koska se on lähellä kehon painopistettä: signaali on selkein suhteessa käyttömukavuuteen, ja kiinnitys pysyy luotettavasti paikallaan. Ranteen liike ei kerro koko kehon liikkeellelähdöstä yhtä luotettavasti.

Lantiolta mitattu reaktioaika ei ole sama kuin virallisten ajanottojärjestelmien lähtötelineisiin perustuva reaktioaika, koska lantio liikkuu myöhemmin kuin jalat painavat telineitä. Laite soveltuu siksi oman kehityksen seuraamiseen, ei virallisten tulosten vertailuun.

## Vaiheet

### 1. Simulointi (Wokwi)
Toiminta testattiin ensin Wokwi-simulaattorissa ESP32-C3:lla ja Arduino-ympäristössä. Simuloinnissa tehtiin nappi, näyttö, anturi ja koko mittaussekvenssi. Ajastukset muuttuivat testauksessa: alkuperäinen 1,0–2,5 s:n viive ei riittänyt lähtöasentoon asettumiseen, joten sekvenssiin lisättiin 8 s:n valmistautumisaika ja "valmiit"-merkin jälkeinen satunnainen viive pidennettiin 2,5–4 sekuntiin. Katso [Ohjelmisto](../../firmware/README.md).

### 2. Näytön valinta
Nokia 5110 -näytön sijaan valittiin 0,96" SSD1306 OLED, koska se on pienempi ja ohuempi ja koska se jakaa saman I2C-väylän MPU6050:n kanssa. Näin näyttö ei vie ylimääräisiä pinnejä.

### 3. Reikälevy, valmis piirilevy vai oma?
Ensimmäinen suunnitelma oli koota moduulit reikälevyille. Se olisi kuitenkin tehnyt laitteesta paksun ja vaikeasti kiinnitettävän.

Seuraavaksi harkittiin valmiin avoimen lähdekoodin piirilevysuunnitelman tilaamista koottuna (ESPokeWalker, PCBWay). Se perustui pintaliitoskomponentteihin ja omaan ESP32-C3-piiriin, ja levy oli 4-kerroksinen. Sen [osaluettelo](../../hardware/bom/archive/BOM_PCBWay_Community.csv) on tallennettu vertailun vuoksi.

Lopulta päädyttiin suunnittelemaan oma piirilevy, koska:
- koulun professori oli tehnyt oman levynsä koulun laitteilla ja arvioi, että myös tämä levy onnistuu niillä
- levyn ei tarvitse olla 4-kerroksinen (koulun laitteilla ei voi tehdä 4-kerroksista levyä)
- valmiiden moduulien käyttö (ESP32-C3 Super Mini, GY-521, OLED, TP4056) tekee levystä niin yksinkertaisen, että se onnistuu **yksipuolisena**
- oma levy saa olla minkä muotoinen tahansa, joten se voidaan mitoittaa suoraan koteloon sopivaksi
- oman levyn suunnittelu ja valmistus opettaa enemmän ja on vahvempi portfoliotyö kuin valmiin levyn tilaaminen

### 4. Kotelon ja levyn mitoitus
Paksuustavoite oli noin 15 mm käyttömukavuuden vuoksi. Akun pinoaminen levyn alle olisi tehnyt laitteesta noin 22 mm paksun, joten akku sijoitettiin levyn viereen ja koteloa pidennettiin. Noin 8–9 cm:n pituus todettiin vielä sopivaksi.

### 5. Piirilevyn suunnittelu ja valmistus
Kytkentäkaavio ja piirilevy suunniteltiin KiCadissa. Se oli ensimmäinen KiCad-projekti. Professorin ohje koulun jyrsimelle: muita käytännön rajoitteita ei ole, mutta johtimet eivät saa olla alle 0,5 mm. Katso [Piirilevy](03-piirilevy.md).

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
| TP4056:n R_PROG 1,2 kΩ → 5,1 kΩ | latausvirta noin 1000 mA → noin 235 mA, sopiva 300 mAh akulle |
| Akun miinus omaan verkkoon (BAT−) | muuten akun suojapiiri olisi ohitettu ([kytkentäkaavio](02-kytkentakaavio.md#akun-suojaus-ja-bat-verkko)) |
| Pinnijärjestys johdotuksen ehdoilla | ESP32-C3:n GPIO-matriisi sallii I2C:n ja digitaalipinnien vapaan valinnan |
| Ei antennin keepout-aluetta tässä versiossa | nykyinen versio ei käytä radiota; keepout olisi katkaissut maayhteyden |
| MPU:lle M3-kiinnitysreiät (versio B) | yhden piikkirivin varassa roikkuva anturi värähtelee ja häiritsee mittausta |
| USB-C-aukkoa ei tiivistetä tässä versiossa | tulppa voidaan lisätä myöhemmin |
