# Mijn sequencer

Dit is de code voor mijn profielwerkstuk. Met de website kan ik een ritme instellen en dit via een ESP32-S3 naar een synthesizer sturen.

## Website

De website staat online en is hier te openen:

**[Open mijn sequencer](https://po1son-1vy.github.io/sequencerpws/)**

Open de website op een computer met Chrome of Edge. Om verbinding te maken moet de ESP32 met USB aangesloten zijn.

## Bestanden

- `index.html`: de website.
- `esp32_s3_sequencer.ino`: het Arduino-programma voor de ESP32-S3.

## Wat heb je nodig?

- Een ESP32-S3-N16R8.
- Twee MCP4728-DAC-modules.
- De Arduino-bibliotheek `Adafruit MCP4728`.
- Een USB-kabel.

De pinnen en DAC-adressen die ik nu in het programma gebruik staan in het Arduino-bestand. Controleer of deze overeenkomen met jouw aansluitingen.

## Let op

Dit is nog een prototype. Sluit de uitgangen niet rechtstreeks aan op de MS-20 voordat de extra schakelingen voor de CV- en gate-signalen zijn gebouwd en de spanningen zijn nagemeten. De DAC's leveren met de huidige instellingen maximaal 4,096 V en de ESP32-gate-uitgangen werken op 3,3 V.
