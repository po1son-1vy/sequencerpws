# Mijn sequencer

Dit is de website en de ESP32-code voor mijn profielwerkstuk. Het idee is om met een laptop een ritme te maken en dat via een ESP32-S3 naar een analoge synthesizer te sturen.

Ik gebruik een raster met 8 kanalen en 16 stappen. De website stuurt de instellingen via USB naar de ESP32. De ESP32 regelt de gate-signalen en stuurt de toonhoogtewaarden naar twee MCP4728-DAC's.

## De bestanden

- `index.html`: dit is de website die ik op mijn laptop open.
- `esp32_s3_sequencer.ino`: dit is het Arduino-programma voor de ESP32.
- `.github/workflows/pages.yml`: hiermee wordt de website naar GitHub Pages gepubliceerd.

## Wat de website kan

- Per kanaal 16 stappen aan- en uitzetten.
- Het tempo instellen.
- Per kanaal een toon kiezen van C2 tot C5.
- De ESP32 via USB verbinden en starten of stoppen.

De website gebruikt JavaScript om met de ESP32 te communiceren. Dit werkt in Chrome of Edge, omdat deze browsers Web Serial ondersteunen.

## Waarom twee MCP4728-DAC's?

De ESP32-S3 heeft zelf geen DAC. Daarom gebruik ik twee MCP4728's. Een MCP4728 heeft vier analoge uitgangen, dus met twee stuks krijg ik acht CV-uitgangen. De DAC's hebben 12-bit resolutie, wat betekent dat ze 4096 verschillende waarden kunnen maken.

De ESP32 praat met de DAC's via I2C. Daarvoor zijn twee draden nodig: SDA voor de data en SCL voor de klok. De twee DAC's krijgen elk een eigen adres, zodat de ESP32 ze uit elkaar kan houden.

## Toonhoogte en de Korg MS-20

De Korg MS-20 gebruikt Hz/V. Dat betekent dat de spanning verdubbelt als de toon een octaaf hoger wordt. De website rekent de gekozen noot daarom om naar een DAC-waarde. Als referentie gebruik ik C2.

De waarde bij C2 kan op de website worden aangepast. Dit is nodig omdat de echte spanning en toonhoogte nog moeten worden afgesteld met de gebouwde elektronica en de MS-20. De standaardwaarde is dus alleen een beginwaarde.

## Aansluitingen die nu in het programma staan

- GPIO 8: SDA
- GPIO 9: SCL
- DAC-adres 0x60: eerste MCP4728
- DAC-adres 0x61: tweede MCP4728
- GPIO 4, 5, 6, 7, 15, 16, 17 en 18: gate-uitgangen

Dit zijn de pinnen die ik nu in de code heb ingevuld. Controleer wel of ze op mijn ESP32-S3-bord beschikbaar zijn en pas ze aan als dat nodig is.

## Wat nog belangrijk is

Dit is nog een prototype en ik heb de hele schakeling nog niet getest met de synthesizer.

De MCP4728 staat in het programma ingesteld op maximaal 4,096 V. Voor het CV-bereik van de MS-20 is nog een extra schakeling nodig om de spanning goed aan te passen. De gate-uitgangen van de ESP32 zijn 3,3 V en moeten ook aangepast worden voordat ze op de MS-20 worden aangesloten. Eerst meten met een multimeter of oscilloscoop dus.

De website heeft op dit moment één toonhoogte per kanaal. De 16 stappen zetten de gate aan of uit. Een andere toonhoogte per stap en aparte triggeruitgangen moeten nog worden toegevoegd. Ook is de MS-20 monofonisch, dus hij speelt niet acht verschillende noten tegelijk.

## Website

De website staat hier:

https://po1son-1vy.github.io/sequencerpws/
