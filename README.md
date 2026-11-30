# Pulse — 8×16 Sequencer

Browserbediening voor een ESP32-S3 met twee MCP4728-DAC's.

## Website openen

Na het inschakelen van GitHub Pages is de site beschikbaar op:

https://po1son-1vy.github.io/sequencerpws/

De site gebruikt de Web Serial API. Open hem op een computer in een Chromium-browser zoals Google Chrome of Microsoft Edge. USB-seriële toegang vereist een secure context, zoals HTTPS.

## GitHub Pages activeren

Ga naar **Settings → Pages** van deze repository en kies bij **Build and deployment → Source** voor **GitHub Actions**. De workflow in .github/workflows/pages.yml publiceert daarna automatisch de website vanaf de branch main.

## Gebruik

1. Sluit de ESP32-S3 via USB aan.
2. Open de website in Chrome of Edge.
3. Klik op **Verbinden met ESP32** en kies de juiste seriële poort.
4. Stel het 8×16-patroon en het tempo in.
5. Klik op Start.

## Let op

Dit is een eerste softwareprototype. Controleer eerst met een multimeter of oscilloscoop of de DAC-uitgangen, spanningsniveaus en signaalconditionering geschikt zijn. Sluit de uitgangen niet zonder controle aan op een vintage synthesizer. De huidige interface geeft één vaste CV-waarde per kanaal; de 16 stappen schakelen de gate aan of uit.
