// Reaktioaikalaite – ohjelman V1 (Wokwi-simulaatio, 25.9.2026)
// Reaction time device – firmware V1 (Wokwi simulation, 2026-09-25)
//
// HUOM / NOTE: simulaation pinnit, eivät piirilevyn versio B:n pinnit.
// Simulation pinout, NOT the PCB rev B pinout. See firmware/README.md.
//   simulaatio / simulation:  SDA 4, SCL 5, BTN 3, BUZ 6
//   piirilevy / PCB rev B:    SDA 2, SCL 4, BTN 0, BUZ 1, BAT_ADC 3
//
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <math.h>

// --- Pinnit ---
const int BUTTON_PIN = 3;
const int BUZZER_PIN = 6;

// --- Näyttö ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// --- Anturi ---
Adafruit_MPU6050 mpu;

// --- Tilat (tilakone) ---
enum Tila { POIS, VALMIS, VALMISTAUTUU, ODOTTAA, MITTAA };
Tila tila = POIS;

// --- Ajastukset ---
const unsigned long LONG_PRESS_MS = 2000;
const unsigned long SHORT_PRESS_MAX = 500;
const unsigned long VALMISTAUTUMISAIKA = 8000;  // painallus -> valmiit (8s)
const unsigned long VIIVE_MIN = 2500;           // valmiit -> lähtö, alaraja (2.5s)
const unsigned long VIIVE_MAX = 4000;           // valmiit -> lähtö, yläraja (4s)

// --- Liikekynnys (SÄÄDETTÄVÄ) ---
const float KYNNYS = 3.0;   // m/s^2 poikkeama lepotasosta = liike

// --- Napin seuranta ---
bool buttonWasPressed = false;
bool longPressHandled = false;
unsigned long pressStartTime = 0;

// --- Mittauksen ajastukset ---
unsigned long valmistautumisAlku = 0;
unsigned long odotusAlku = 0;
unsigned long odotusKesto = 0;
unsigned long lahtoHetki = 0;

// --- Anturi ---
float lepotaso = 9.81;   // mitataan setupissa

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  Wire.begin(4, 5);

  if (!mpu.begin()) {
    Serial.println("MPU6050 ei loytynyt!");
    while (1) delay(10);
  }

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED ei loytynyt!");
    while (1) delay(10);
  }

  randomSeed(analogRead(0));

  // Mittaa lepotaso (anturi paikallaan)
  lepotaso = lueKokonaiskiihtyvyys();

  naytaTeksti("Laite POIS", "Pida nappia 2s");
  Serial.println("Valmis. Laite POIS-tilassa.");
}

void loop() {
  bool buttonIsPressed = (digitalRead(BUTTON_PIN) == LOW);

  // --- Napin painalluksen alku ---
  if (buttonIsPressed && !buttonWasPressed) {
    pressStartTime = millis();
    longPressHandled = false;
  }

  // --- Pitkä painallus (virtakytkin) ---
  if (buttonIsPressed && !longPressHandled) {
    unsigned long heldFor = millis() - pressStartTime;
    if (heldFor >= LONG_PRESS_MS) {
      if (tila == POIS) {
        tila = VALMIS;
        naytaTeksti("VALMIS", "Paina: aloita");
        Serial.println("Laite PAALLA (VALMIS)");
      } else {
        tila = POIS;
        naytaTeksti("Laite POIS", "Pida nappia 2s");
        Serial.println("Laite POIS");
      }
      longPressHandled = true;
    }
  }

  // --- Lyhyt painallus (napin vapautus) ---
  if (!buttonIsPressed && buttonWasPressed) {
    unsigned long heldFor = millis() - pressStartTime;
    if (!longPressHandled && heldFor < SHORT_PRESS_MAX) {
      if (tila == VALMIS) {
        aloitaValmistautuminen();
      }
    }
  }

  buttonWasPressed = buttonIsPressed;

  // --- VALMISTAUTUU-tila: odota 8s, sitten valmiit-ääni ---
  if (tila == VALMISTAUTUU) {
    if (millis() - valmistautumisAlku >= VALMISTAUTUMISAIKA) {
      annaValmiitKomento();
    }
  }

  // --- ODOTTAA-tila: odota satunnainen viive, sitten lähtö ---
  if (tila == ODOTTAA) {
    if (millis() - odotusAlku >= odotusKesto) {
      annaLahtosignaali();
    }
  }

  // --- MITTAA-tila: valvo liikettä ---
  if (tila == MITTAA) {
    float kiihtyvyys = lueKokonaiskiihtyvyys();
    float ero = fabs(kiihtyvyys - lepotaso);
    if (ero > KYNNYS) {
      // Liike tunnistettu!
      unsigned long reaktioaika = millis() - lahtoHetki;
      naytaTulos(reaktioaika);
      Serial.print("Reaktioaika: ");
      Serial.print(reaktioaika);
      Serial.println(" ms");
      tila = VALMIS;
    }
  }

  delay(5);
}

// --- Sekvenssin vaiheet ---

void aloitaValmistautuminen() {
  kuittausPiip();
  valmistautumisAlku = millis();
  tila = VALMISTAUTUU;
  naytaTeksti("Valmistaudu...", "8s asettua");
  Serial.println("Valmistautuminen alkoi (8s)");
}

void annaValmiitKomento() {
  valmiitAani();
  odotusKesto = random(VIIVE_MIN, VIIVE_MAX + 1);
  odotusAlku = millis();
  tila = ODOTTAA;
  naytaTeksti("VALMIIT", "");
  Serial.print("Valmiit! Viive: ");
  Serial.print(odotusKesto);
  Serial.println(" ms");
}

void annaLahtosignaali() {
  lahtoHetki = millis();   // AJANOTON NOLLAPISTE
  lahtoAani();
  naytaTeksti("LAHDE!", "");
  tila = MITTAA;
  Serial.println("LAHTO! Ajanotto alkoi.");
}

// --- Anturi ---
float lueKokonaiskiihtyvyys() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  float x = a.acceleration.x;
  float y = a.acceleration.y;
  float z = a.acceleration.z;
  return sqrt(x*x + y*y + z*z);
}

// --- Äänimerkit ---
void kuittausPiip() {
  tone(BUZZER_PIN, 1500, 50);
}
void valmiitAani() {
  tone(BUZZER_PIN, 1000, 300);
}
void lahtoAani() {
  tone(BUZZER_PIN, 800, 200);
}

// --- Näyttö ---
void naytaTeksti(String rivi1, String rivi2) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(rivi1);
  display.println(rivi2);
  display.display();
}

void naytaTulos(unsigned long ms) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Reaktioaika:");
  display.setTextSize(2);
  display.setCursor(0, 20);
  display.print(ms);
  display.println(" ms");
  display.display();
}

