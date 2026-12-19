// Quelle Anton CNC Youtube
#include <FastLED.h>
#include <ESP8266WiFi.h> // WLAN-Bibliothek hinzufügen

#define LED_PIN     D4        // Datenpin für WS2812-Ring
#define NUM_LEDS    12        // Anzahl LEDs im Ring
#define MAX_BRIGHTNESS 128    // Maximale Helligkeit auf 128 begrenzt
#define LED_TYPE    WS2812
#define COLOR_ORDER GRB
CRGB leds[NUM_LEDS];

// Encoder Pins
#define ENCODER_CLK D6        // GPIO12
#define ENCODER_DT  D5        // GPIO14
#define ENCODER_SW  D7        // GPIO13

int pos = 0;                  // Position für Leucht-LED(s)
int mode = 0;                 // Modus 0 = Startmodus: Alle LEDs weiß
int currentBrightness = 80;   // Start-Helligkeit 80

void updateLeds() {
  fill_solid(leds, NUM_LEDS, CRGB::Black);

  switch(mode) {
    case 0: // Alle LEDs weiß (Helligkeit wird im loop geregelt)
      fill_solid(leds, NUM_LEDS, CRGB::White);
      break;
    case 1: // Eine LED weiß
      leds[pos] = CRGB::White;
      break;
    case 2: // Zwei benachbarte LEDs weiß
      leds[pos] = CRGB::White;
      leds[(pos + 1) % NUM_LEDS] = CRGB::White;
      break;
    case 3: // Drei benachbarte LEDs weiß
      leds[pos] = CRGB::White;
      leds[(pos + 1) % NUM_LEDS] = CRGB::White;
      leds[(pos + 2) % NUM_LEDS] = CRGB::White;
      break;

  }
  FastLED.show();
}

void setup() {
  //Serial.begin(115200);
  //delay(500);
  //Serial.println("Start Ringlicht-Programm (Start in Modus 0: Alle LEDs weiß)");

  // WLAN deaktivieren
  WiFi.mode(WIFI_OFF);
  WiFi.forceSleepBegin();
  delay(10); // Kurze Pause zur Aktivierung des WLAN-Schlafmodus
  //Serial.println("WLAN deaktiviert!");

  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(currentBrightness);

  pinMode(ENCODER_CLK, INPUT_PULLUP);
  pinMode(ENCODER_DT, INPUT_PULLUP);
  pinMode(ENCODER_SW, INPUT_PULLUP);

  // Sicherstellung der Initialisierung des Startmodus
  mode = 0;                // Modus 3 setzen
  fill_solid(leds, NUM_LEDS, CRGB::White);  // Alle LEDs weiß setzen
  FastLED.show();          // Erste Aktualisierung der LEDs
  delay(10);               // Kleine Verzögerung zur Stabilisierung
  updateLeds();            // Erneut LEDs aktualisieren
}

void loop() {
  static int lastClk = HIGH;
  static int lastSwState = HIGH;
  int newClk = digitalRead(ENCODER_CLK);
  int swState = digitalRead(ENCODER_SW);

  // Moduswechsel bei Tastendruck
  if (lastSwState == HIGH && swState == LOW) {
    mode = (mode + 1) % 4;
    Serial.print("Switch gedrueckt, Modus gewechselt auf: ");
    Serial.println(mode);
    updateLeds();
    delay(200); // Entprellung
  }
  lastSwState = swState;

  // Encoder-Auswertung je nach Modus
  switch(mode) {
    case 0: // Helligkeitsmodus
      if (lastClk != newClk && newClk == LOW) {
        if (digitalRead(ENCODER_DT) != newClk) {
          currentBrightness = min(currentBrightness + 5, MAX_BRIGHTNESS); // Begrenzung auf MAX_BRIGHTNESS
        } else {
          currentBrightness = max(currentBrightness - 5, 0);
        }
        //Serial.print("Helligkeit: ");
        //Serial.println(currentBrightness);
        FastLED.setBrightness(currentBrightness);
        updateLeds();
      }
      break;

    case 1: // Einzel-LED
    case 2: // Zwei benachbarte LEDs
    case 3: // Drei benachbarte LEDs
      if (lastClk != newClk && newClk == LOW) {
        if (digitalRead(ENCODER_DT) != newClk) {
          pos = (pos + 1) % NUM_LEDS;
          //Serial.print("Encoder rechts gedreht, Position: ");
          //Serial.println(pos);
        } else {
          pos = (pos - 1 + NUM_LEDS) % NUM_LEDS;
          //Serial.print("Encoder links gedreht, Position: ");
          //Serial.println(pos);
        }
        updateLeds();
      }
      break;
  }
  lastClk = newClk;
}
