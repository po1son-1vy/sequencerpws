/*
  Dit is het Arduino-programma voor mijn sequencer.
  Ik gebruik een ESP32-S3 en twee MCP4728-DAC's.

  De website stuurt deze commando's via USB:
  CFG = instellingen (tempo, toonhoogtes en stappen)
  START = beginnen met afspelen
  STOP = stoppen

  Let op:
  - De DAC's kunnen in deze instelling maximaal 4,096 V uitsturen.
    Voor de MS-20 is nog een extra schakeling nodig om de spanning
    naar het juiste bereik te brengen.
  - De gate-pinnen van de ESP32 zijn 3,3 V. Sluit deze niet direct
    aan op de MS-20. Hiervoor is ook een aanpassingsschakeling nodig.
  - Controleer de pinnen op je eigen ESP32-S3-bord.
*/

#include <Wire.h>
#include <Adafruit_MCP4728.h>

static const int SDA_PIN = 8;
static const int SCL_PIN = 9;
static const uint8_t DAC1_ADDR = 0x60;
static const uint8_t DAC2_ADDR = 0x61;

// Dit zijn de pinnen die ik nu voor de 8 gate-uitgangen gebruik.
static const int GATE_PINS[8] = {4, 5, 6, 7, 15, 16, 17, 18};

Adafruit_MCP4728 dac1;
Adafruit_MCP4728 dac2;

uint16_t cvValue[8] = {0,0,0,0,0,0,0,0};
uint16_t patternMask[8] = {0,0,0,0,0,0,0,0};
float bpm = 120.0f;
bool running = false;
uint8_t currentStep = 0;
unsigned long nextStepMicros = 0;
String inputLine;

void setCV(uint8_t channel, uint16_t value) {
  value = constrain(value, 0, 4095);

  // Ik stel de DAC in op een bereik van 0 tot 4,096 V.
  // De extra elektronica moet dit later aanpassen voor de MS-20.
  if (channel < 4) {
    dac1.setChannelValue((MCP4728_channel_t)channel, value,
                         MCP4728_VREF_INTERNAL, MCP4728_GAIN_2X);
  } else {
    dac2.setChannelValue((MCP4728_channel_t)(channel - 4), value,
                         MCP4728_VREF_INTERNAL, MCP4728_GAIN_2X);
  }
}

// Zet alle gate-uitgangen uit.
void allGatesLow() {
  for (int i = 0; i < 8; i++) digitalWrite(GATE_PINS[i], LOW);
}

// Kijk per kanaal of de huidige stap aan staat en stuur de uitgangen aan.
void outputStep() {
  for (int ch = 0; ch < 8; ch++) {
    const bool active = (patternMask[ch] & (1u << currentStep)) != 0;
    digitalWrite(GATE_PINS[ch], active ? HIGH : LOW);
    setCV(ch, cvValue[ch]);
  }

  Serial.print("STEP,");
  Serial.println(currentStep + 1);
}

// Haal de instellingen uit het bericht dat de website heeft gestuurd.
void parseConfig(const String &line) {
  // Het bericht bestaat uit tempo, 8 CV-waarden en 8 patroonwaarden.
  const int EXPECTED = 18;
  String fields[EXPECTED];
  int count = 0;
  int start = 0;

  while (count < EXPECTED) {
    int comma = line.indexOf(',', start);
    if (comma < 0) {
      fields[count++] = line.substring(start);
      break;
    }
    fields[count++] = line.substring(start, comma);
    start = comma + 1;
  }

  if (count != EXPECTED || fields[0] != "CFG") {
    Serial.println("ERR,BAD_CONFIG");
    return;
  }

  const float newBpm = fields[1].toFloat();
  if (newBpm < 30.0f || newBpm > 300.0f) {
    Serial.println("ERR,BPM_RANGE_30_300");
    return;
  }

  bpm = newBpm;
  for (int i = 0; i < 8; i++) {
    cvValue[i] = (uint16_t)constrain(fields[2 + i].toInt(), 0, 4095);
    patternMask[i] = (uint16_t)constrain(fields[10 + i].toInt(), 0, 65535);
    setCV(i, cvValue[i]);
  }

  Serial.println("OK,CONFIG");
}

// Controleer welk commando er vanaf de website binnenkomt.
void handleLine(String line) {
  line.trim();

  if (line == "START") {
    running = true;
    currentStep = 0;
    nextStepMicros = micros();
    Serial.println("OK,START");
  } else if (line == "STOP") {
    running = false;
    allGatesLow();
    Serial.println("OK,STOP");
  } else if (line.startsWith("CFG,")) {
    parseConfig(line);
  } else if (line == "PING") {
    Serial.println("PONG");
  } else {
    Serial.println("ERR,UNKNOWN_COMMAND");
  }
}

// Dit wordt één keer uitgevoerd als de ESP32 opstart.
void setup() {
  Serial.begin(115200);
  const unsigned long waitStart = millis();
  while (!Serial && millis() - waitStart < 2500) delay(10);

  for (int i = 0; i < 8; i++) {
    pinMode(GATE_PINS[i], OUTPUT);
    digitalWrite(GATE_PINS[i], LOW);
  }

  Wire.begin(SDA_PIN, SCL_PIN);
  const bool dac1Ok = dac1.begin(DAC1_ADDR, &Wire);
  const bool dac2Ok = dac2.begin(DAC2_ADDR, &Wire);

  if (!dac1Ok || !dac2Ok) {
    Serial.println("ERR,DAC_NOT_FOUND_CHECK_I2C_ADDRESSES_AND_WIRING");
  } else {
    for (int i = 0; i < 8; i++) setCV(i, 0);
    Serial.println("READY,ESP32S3,2xMCP4728,MS20_HZV");
  }
}

// Dit blijft steeds herhalen zolang de ESP32 aan staat.
void loop() {
  while (Serial.available()) {
    const char c = (char)Serial.read();
    if (c == '\n') {
      handleLine(inputLine);
      inputLine = "";
    } else if (c != '\r') {
      if (inputLine.length() < 500) inputLine += c;
      else inputLine = "";
    }
  }

  if (running) {
    const unsigned long now = micros();
    if ((long)(now - nextStepMicros) >= 0) {
      outputStep();
      currentStep = (currentStep + 1) % 16;

      // Een stap is een zestiende noot: er zijn 4 stappen per kwartnoot.
      const unsigned long stepInterval =
          (unsigned long)(60000000.0f / (bpm * 4.0f));
      nextStepMicros += stepInterval;
    }
  }
}
