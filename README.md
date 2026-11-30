# Mijn sequencer — 8 kanalen × 16 stappen

Een eerste browsersequencer voor een ESP32-S3-N16R8 en twee MCP4728-DAC's.

## Bestanden

- index.html — websitebediening.
- esp32_s3_sequencer.ino — Arduino-sketch voor de ESP32-S3.
- .github/workflows/pages.yml — publicatie via GitHub Pages.

## Toonhoogte voor de Korg MS-20

De website laat per kanaal een noot kiezen van C2 tot en met C5. De toon wordt omgerekend naar een DAC-code volgens Hz/V: als de frequentie een octaaf hoger wordt, verdubbelt de bijbehorende spanning. De formule is:

V(n) / V(C2) = 2^((n - C2) / 12)

De instelling 'DAC-waarde voor C2' is een kalibratiewaarde. De standaardwaarde 511 is een startpunt, geen gegarandeerde stemkalibratie. De uiteindelijke toonhoogte moet worden gecontroleerd met de echte uitgangselektronica en de MS-20.

De MCP4728's worden in de ESP32-sketch ingesteld op de interne 2,048V-referentie met 2x versterking. Daardoor is het DAC-bereik maximaal 4,096V. Voor de MS-20 CV-ingang (0 tot +8V) is een externe buffer/versterker nodig die de spanning naar het juiste bereik schaalt. Kalibreer de schakeling voordat je de synthesizer aansluit.

Let op: de Korg MS-20 is monofonisch. Acht CV-kanalen betekenen dus niet dat hij acht onafhankelijke noten tegelijk kan spelen. De acht uitgangen zijn afzonderlijke sequencerkanalen; voor een praktijktest op de MS-20 gebruik je één passende CV/gate-route.

## Hardwareaandachtspunten

- Controleer de I2C-adressen van de twee DAC-modules (standaard in deze sketch: 0x60 en 0x61).
- De SDA/SCL-pinnen (GPIO 8 en 9) en gate-pinnen zijn voorbeelden. Controleer de pinout van jouw ESP32-S3-board.
- De gate-uitgangen zijn 3,3V logica. Sluit ze niet rechtstreeks aan op MS-20-triggeringangen: de MS-20 gebruikt triggerverbindingen met andere elektrische niveaus/polariteit. Gebruik geschikte transistor- of signaalconditionering.
- Test eerst met een multimeter of oscilloscoop.

## Website publiceren

De GitHub Actions-workflow publiceert de site naar GitHub Pages. In de repository moet bij Settings → Pages → Build and deployment → Source de optie GitHub Actions zijn geselecteerd.

Website: https://po1son-1vy.github.io/sequencerpws/
