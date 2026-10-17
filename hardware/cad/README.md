# CAD

Kotelon ja kokoonpanon 3D-mallit / Enclosure and assembly 3D models.

| Tiedosto / File | Sisältö / Contents |
|---|---|
| [`reaktioaikalaite_kokoonpano.stl`](reaktioaikalaite_kokoonpano.stl) | koko kotelokokoonpano, GitHub näyttää pyöriteltävänä mallina / full enclosure assembly, viewable in the browser on GitHub |
| [`reaktioaikalaite_kokoonpano.step`](reaktioaikalaite_kokoonpano.step) | sama STEP-kokoonpanona, jokainen osa nimettynä komponenttina (pohja, kansi, vyöklipsi, painin, akku, ruuvit, mutterit, välikkeet) / same as a STEP assembly with every part as a named component |

Kokoonpanossa ei ole piirilevyä. Osat on mallinnettu piirilevyn KiCad-STEP-viennin koordinaatistoon, joten ne asettuvat paikoilleen, kun molemmat tuodaan samaan kokoonpanoon origoon. / The assembly does not include the PCB. The parts are modelled in the coordinate system of the KiCad PCB STEP export, so they line up when both are inserted into the same assembly at the origin.

Tulostusta varten osat (pohja, kansi, vyöklipsi, painin) viedään SolidWorksista erikseen STL-tiedostoina. / For printing, the parts (base, lid, belt clip, plunger) are exported from SolidWorks as separate STL files.
