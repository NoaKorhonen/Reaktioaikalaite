# 5. Kotelo

[← Takaisin](../../README.fi.md)

Kotelo on tekijän itse suunnittelema **SolidWorksissa** (opiskelijalisenssi) ja 3D-tulostettu (FDM). SolidWorks valittiin Siemens NX:n sijaan harjoituksen vuoksi, jotta kokemusta kertyy molemmista ohjelmista. Kannessa oleva metallinen jousiklipsi pitää laitteen vyötäröllä.

> **Tila 7.12.2026:** ensimmäinen prototyyppi tulostettiin ja koottiin 30.11.2026. Piirilevy ja kansi asettuvat paikoilleen, ja kaikki kannen ruuvit kiinnittyvät lämpöinsertteihin oikein. Kaksi asiaa on vielä avoinna: OLED ei ole kohdallaan ikkunassaan, ja napin painin jää puristukseen painettaessa. Korjaukset on mallinnettu (kotelo v7, kansi v5, painike v5) ja varmistetaan seuraavalla tulosteella. Ks. [Tunnetut ongelmat](#prototyypin-tunnetut-ongelmat).

| | |
|---|---|
| ![Valmis laite edestä, OLED päällä](../../images/07_syksy_2026/69_valmis_kotelo_edesta.jpg) | ![Valmis kotelo sivulta, metallinen vyöklipsi](../../images/07_syksy_2026/70_valmis_kotelo_sivulta_klipsi.jpg) |
| *Koottu prototyyppi edestä. Näytön teksti jatkuu ikkunan vasemman reunan taakse, mikä näyttää ikkunan kohdistusongelman (ks. [tunnetut ongelmat](#prototyypin-tunnetut-ongelmat)).* | *Sivuprofiili: kansi ruuveineen ja kanteen kiinnitetty metallinen jousiklipsi.* |

![Jyrsitty piirilevy kuparipuolelta, tulostettu kotelo ja kansi](../../images/07_syksy_2026/68_jyrsitty_levy_ja_tulostettu_kotelo.jpg)

*Tulostettu kotelo ja kansi sekä jyrsitty levy kuparipuolelta. Kotelossa näkyvät OLED-ikkuna, piirilevy- ja kulmatornit, väliseinä, summerin ääniaukot ja USB-C-aukko, kannessa klipsin kiinnityskohta.*

| | |
|---|---|
| Ulkomitat | **52,5 × 85 × 17,8 mm** (kotelo 14,0 mm + kansi) |
| Seinämä | 2,0 mm |
| Osat | kotelon pohjaosa, kansi, napin painin, metallinen vyöklipsi |
| Materiaali | PLA tai PETG (ruuvitorneihin mieluiten PETG, koska se viruu vähemmän) |
| Käyttöasento | kansi kehoa vasten, pitkä sivu vaakatasossa, näyttö ja nappi ulospäin |

## Konseptimallista omaan suunnitteluun

Lokakuussa tehtiin varhainen konseptimalli (pohja, kansi, saranoitu muoviklipsi, painin), jonka avulla käytiin läpi vaatimukset: kiinnitys, napin mekanismi, klipsi ja käyttöasento. Se on tallessa kansiossa [`hardware/cad/`](../../hardware/cad/README.md), ja tämän sivun kuvat ovat siitä. Mallia käytettiin vain ideapankkina. Lopullinen kotelo on tekijän itse alusta alkaen SolidWorksissa mallintama, ja sen lähtötietona on piirilevyn KiCad-STEP-vienti.

![Konseptimalli: OLED-ikkuna, napin kraateri, summerin ääniaukot](../../images/06_kotelo/58_kotelo_kansi_edesta.png)

*Konseptimalli lokakuulta 2026.*

## Kokoonpanomalli

1. **Piirilevyn 3D-malli KiCadista:** *Tiedosto → Vie → STEP*, origona ruudukon origo (levyn vasen yläkulma). Näin koordinaatit vastaavat KiCadia.
2. **Moduulit** (mikrokontrolleri, MPU, OLED) lisättiin 3D-malleina piikkirimojen päälle, jotta korkeudet ovat realistiset.
3. **Koko kokoonpano** (piirilevy, moduulit, kotelo, kansi, ruuvit, insertit, mutterit ja välikkeet) tarkistettiin törmäysten ja välysten osalta. Alla oleva kerrosrakenne perustuu tähän tarkistukseen.

![Piirilevy moduuleineen SolidWorksissa](../../images/06_kotelo/60_piirilevy_moduulit_3d.png)

### Mallien tarkistaminen
Netistä ladatut 3D-mallit eivät aina vastanneet oikeita osia, joten jokainen malli tarkistettiin mittaamalla (Measure). Esimerkiksi ladatussa ESP32-C3-mallissa rivien väli oli 18 mm oikean 15,24 mm:n sijaan, ja KiCadin summerimalli oli Ø 12 × 9,5 mm oikean Ø 13,8 × 7,5 mm:n sijaan. Mallit, jotka eivät vastanneet todellisuutta, piirrettiin uudelleen valmistajan mitoista tai piirilevyn jalanjäljestä.

SolidWorksissa STEP-tiedostot kannattaa avata *3D Interconnect* pois päältä (*Tools → Options → System Options → Import*). Muuten tuotuja osia ei voi muokata.

## Rakenne

- **Näyttöpuoli (kotelon pohjaosa):** OLED-ikkuna 1 mm:n ulospäin avautuvalla viisteellä ja kehys näytön ympärillä, napin syvennys sekä summerin ääniaukot.
- **Sisällä:** piirilevy USB-C-päässä ja akkutila toisessa päässä, välissä väliseinä ja rivat. Akkutila on 7,9 mm syvä 7,5 mm:n akulle.
- **Kansipuoli (kehoa vasten):** vyöklipsi, kanteen upotetut ruuvien kannat sekä kannen sisäpinnan taskut MPU:n ja OLEDin ruuvien kannoille ja muttereille sekä piikkirimojen päille.
- **Päätyseinä:** XIAO:n USB-C-aukko (9,44 × 3,6 mm) lataukseen ja ohjelmointiin koteloa avaamatta.

Piirilevyn keskipiste ei ole kotelon keskipiste (levy on toisessa päässä ja akku toisessa), mikä otettiin huomioon klipsin sijoittelussa.

## Kiinnitykset

### Kansi → kotelo: lämpöinsertit
Kansi kiinnitetään **5 × M2 × 8 ISO 7380** -ruuvilla **M2 × 4 × 3 -lämpöinsertteihin** viidessä tornissa: kolmessa piirilevytornissa ja kahdessa akkupään kulmatornissa. Piirilevy puristuu piirilevytornien ja kannen sisäpinnan välikkeiden väliin.

Ensimmäinen suunnitelma (lokakuu) oli läpipulttaus M2,5-ruuveilla ja pohjan ulkopinnan kuusiokulmataskuissa olevilla muttereilla. Se vaihdettiin lämpöinsertteihin, koska:
- kierre on messingissä, joten kotelon voi avata toistuvasti kuluttamatta muovia
- näyttöpuolella ei ole irtomuttereita eikä taskuja
- liitos on siistimpi ja ammattimaisempi

Jokainen insertti on porrastetun reiän pohjalla, joka toimii toistettavana syvyysrajoittimena. Insertti painetaan juotinkärjellä hitaasti pohjaan; sula muovi nousee ylös, ja mahdollinen reunus siistitään tornin päältä. Ruuvin pituus on valittu niin, että sen kärki jää insertin sisään ja kierreotetta on noin 2,8 mm.

**Tulos prototyypissä:** kaikki viisi ruuvia kiinnittyvät oikein, ja kansi sulkeutuu suunnitellusti.

### Moduulit → piirilevy
- OLED: 4 × M2 × 8 -nailonruuvi, välikkeet ja mutterit. Nailonia, koska levyn kuparipuoli on paljas.
- MPU: 2 × M3 × 8 -ruuvi, välikkeet ja mutterit. Yhden piikkirivin varassa roikkuva anturi värähtelisi kuin ulokepalkki ja häiritsisi mittausta.
- Kuparipuolen ruuvien kannat ja mutterit ovat kannen matalissa taskuissa.

## Nappi

Nappi on erillinen tulostettu painin, joka liikkuu kotelon ohjaustornissa ja lepää piirilevyn 6 × 6 mm:n painonapin päällä. Napin oma jousi palauttaa sen. Painimen ympärillä oleva syvennys estää vahingossa painamisen, kun laite on vyöllä. Ratkaisussa ei ole taipuvia muoviosia, jotka väsyisivät, eikä se vaadi muutoksia piirilevyyn.

| Versio | Laippa | Varsi | Huomiot |
|---|---|---|---|
| v4 | Ø 6,5 × 1,0 mm | Ø 4,0 mm | jäi puristukseen kytkimen ja ohjaustornin väliin: laippa oli paksumpi kuin todellinen tila |
| v5 | Ø 6,5 × 0,6 mm | Ø 3,9 × 4,12 mm, kokonaispituus 4,72 mm | laippaa ohennettu varren puolelta, nimellinen välys laipan ja tornin välillä 0,59 mm; ohjausreikä Ø 4,2 mm |

Painonapin liike on vain 0,25 mm, joten painimen pituudella on pieni toleranssi-ikkuna. FDM-tulostuksen mittaheitto on samaa suuruusluokkaa, minkä vuoksi painin iteroidaan testitulosteilla.

## Vyöklipsi

Klipsi on mittanauhasta otettu metallinen jousiklipsi (noin 2,5 €). Metalliklipsi valittiin tulostetun klipsin ja GoPro-tyyppisen kiinnityksen sijaan, koska materiaali on kestävä ja puristusvoima pysyy tasaisena. Se kiinnitetään kanteen M2 × 5 -ruuvilla lämpöinserttiin, jonka alla on pyöreä tukipala.

## Prototyypin tunnetut ongelmat

### 1. OLED ei ole kohdallaan ikkunassaan
Kootussa prototyypissä näyttö on siirtynyt ikkunaansa nähden. OLED on kiinni omilla ruuveillaan piirilevyssä, joten sen paikka koteloon nähden riippuu piirilevyn paikasta, moduulin omista toleransseista ja ikkunan paikasta.

Ikkunaa on iteroitu:
- Aiempi korjaus siirsi ikkunaa 2 mm napin suuntaan, mikä osoittautui vääräksi suunnaksi.
- **Kotelo v7:** ikkunan lähireuna on siirretty 2 mm akun suuntaan alkuperäisestä paikasta, ja kaukainen reuna jää väliseinän kohdalle, koska sen takana on akkutila. Ikkuna on nyt 14,0 × 23,4 mm. OLEDin aktiivinen alue näkyy kokonaan, korkeintaan noin yksi pikselirivi jää väliseinän reunan taakse. Kehys ei ole enää MPU:n päällä.

Seuraava vaihe: tulostetaan v7 ja tarkistetaan kohdistus oikeaa näyttöä vasten. Jos siirtymää jää, se mitataan kootusta laitteesta, ja ikkunan paikka korjataan mitatulla arvolla.

### 2. Napin painin jää puristukseen
Painin jää puristukseen painettaessa. Painimen v4:stä löydetty syy: laippa (1,0 mm) oli paksumpi kuin kytkimen ja ohjaustornin välinen todellinen tila, joten painin puristui niiden väliin. Painimen v5:ssä laippa on 0,6 mm ja suunniteltu välys 0,59 mm, ja kotelon v7 ohjaustornia on madallettu (2,22 → 1,62 mm).

Seuraava vaihe: tulostetaan painin v5 ja kotelo v7 ja testataan nappi. Jos painin jää edelleen kiinni, ohjausreikää suurennetaan (Ø 4,2 → 4,3 mm) ja painimen pituutta säädetään.

## Muut muutokset kotelossa v7 ja kannessa v5

- Piirilevytornit 7,8 → 7,2 mm viisteellä, piirilevy siirretty 0,6 mm näyttöpuolta kohti, jotta kannen alle jää tilaa.
- Kehyksen, väliseinän ja akkurivan yhteinen alapinta madallettu 1,5 mm:iin (oli 2,0).
- Summerin syvennys Ø 14,6 × 0,55 mm, ääniaukot auki.
- Kansi: välikkeet Ø 5,2 mm piirilevytornien kohdalla, viisi ruuvireikää Ø 2,8 mm, ISO 7380 -kannat noin 0,1 mm kannen pinnan alapuolella.

## Vedenkestävyys

Tavoitteena on roiske- ja hikiveden kestävyys puhelimen tapaan, jotta laitetta voi käyttää urheilukentällä kevyessä sateessa. Täysi vesitiiviys ei ole tavoite, eikä laitetta ole testattu minkään IP-luokan mukaan.

Latausaukkoa (USB-C) ja painimen rakoa ei tiivistetä tässä versiossa. Aukkoon voidaan myöhemmin lisätä erikseen ostettava tulppa ja napin päälle TPU-kalvo.
