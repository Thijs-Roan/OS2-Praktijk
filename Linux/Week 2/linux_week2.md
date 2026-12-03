# Opdracht: Automatisch Foto's Organiseren met een Linux Shell Script

Wij schrijven `foto_organiseer.sh` omdat een fotomap na een jaar niet meer te
doorzoeken is. Het script zet foto's in submappen op maand of week en
controleert na elke kopie of het bestand is aangekomen.

## Gebruik

```bash
./foto_organiseer.sh "random fotos" maand
./foto_organiseer.sh "random fotos" week
```

De eerste parameter is de map met foto's, de tweede kiest maand of week. Bij
maand komen er mappen als `2024-01`, bij week mappen als `week-03`. Het
weeknummer komt van `date +%V`, dat is de ISO week.

## Parametercontrole

Het script stopt als er geen twee parameters zijn. Bestaat de map niet, dan komt
er ook een melding. Is de tweede parameter geen maand of week, dan noemt de
melding wat er wel mag.

![Foutmeldingen bij ontbrekende of foute parameters](images/w2-1.png)

Hierboven staan de drie gevallen.

## Verplaatsen

Per foto haalt het script de wijzigingsdatum op met `stat`. `date` maakt daar
`2024-07` van, of `week-28` met `%V`. Daarna kopieert `cp -p` het bestand naar
de submap, met de datum erbij.

Wij nemen de wijzigingsdatum en niet de aanmaakdatum. Linux slaat geen
betrouwbare aanmaakdatum op, op ext4 staat `%W` meestal op 0. De opdracht noemt
de wijzigingsdatum ook.

![Sorteren op maand](images/w2-2.png)

![Sorteren op week](images/w2-3.png)

Staat er al een bestand met dezelfde naam, dan kijkt het script eerst naar de
inhoud. Is die gelijk, dan gaat het origineel weg als dubbel. Is die anders, dan
komt er `_1` achter de naam. Zo overschrijft het script niets.

## Hashcontrole

Na het kopiëren vergelijkt het script de md5 van het origineel met de md5 van de
kopie. Zijn ze gelijk, dan pas gaat het origineel weg. Daarom kopiëren wij en
verplaatsen wij niet met `mv`. Bij `mv` is achteraf niet te zien of alles is
aangekomen.

![Dubbel bestand wordt opgeruimd](images/w2-4.png)

## Foutafhandeling

Mislukt het kopiëren, dan blijft het origineel staan en gaat de halve kopie weg.
Het script sluit af met exitcode 1, zodat een ander script kan zien dat er iets
misging.

![Kopieerfout, origineel blijft staan](images/w2-5.png)

## Testen

De foto's uit de opdracht hebben allemaal dezelfde datum. Met
`touch -t 202401151200` zetten wij andere datums op kopieën. Daarna draaien wij
beide modi en controleren wij met `find` hoe de mappen eruitzien.

Een tweede run doet niets, want de map is dan leeg.
