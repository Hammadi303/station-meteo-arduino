// ============================================================
//  Station Météo Intelligente - Arduino Uno
//  Capteurs : DHT22, BMP280, LDR
//  Sortie   : LCD 16x2 (I2C), Carte SD, Port Série
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Adafruit_BMP280.h>
#include <SD.h>
#include <SPI.h>

// ---- Définition des broches ----
#define DHT_PIN       2        // Broche DATA du DHT22
#define DHT_TYPE      DHT22    // Type de capteur
#define LDR_PIN       A0       // Broche analogique pour LDR
#define SD_CS_PIN     10       // Chip Select carte SD

// ---- Paramètres de configuration ----
#define INTERVALLE_MS 2000     // Intervalle entre mesures (ms)
#define LDR_R_OHMS    10000   // Résistance pont diviseur (10 kΩ)
#define FICHIER_CSV   "meteo.csv"

// ---- Objets capteurs ----
DHT           dht(DHT_PIN, DHT_TYPE);
Adafruit_BMP280 bmp;                     // I2C par défaut (0x76)
LiquidCrystal_I2C lcd(0x27, 16, 2);     // Adresse I2C 0x27

// ---- Variables globales ----
float temperature  = 0.0;
float humidite     = 0.0;
float pression     = 0.0;
int   luminosite   = 0;
unsigned long derniereMesure = 0;
unsigned long compteur = 0;
bool sdDisponible = false;

// ---- Prototypes ----
void lireCapteurs();
void afficherLCD();
void envoyerSerie();
void enregistrerSD();
int calcLuminositePercent(int valeurADC);

// ============================================================
void setup() {
  Serial.begin(9600);
  Serial.println(F("=== Station Meteo Intelligente ==="));
  Serial.println(F("timestamp,temperature,humidite,pression,luminosite"));

  // Initialisation LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print(F("Station Meteo"));
  lcd.setCursor(0, 1);
  lcd.print(F("Initialisation.."));
  delay(1500);

  // Initialisation DHT22
  dht.begin();

  // Initialisation BMP280
  if (!bmp.begin(0x76)) {
    if (!bmp.begin(0x77)) {
      Serial.println(F("ERREUR: BMP280 introuvable!"));
      lcd.clear();
      lcd.print(F("ERR: BMP280"));
      delay(2000);
    }
  }
  bmp.setSampling(
    Adafruit_BMP280::MODE_NORMAL,
    Adafruit_BMP280::SAMPLING_X2,
    Adafruit_BMP280::SAMPLING_X16,
    Adafruit_BMP280::FILTER_X16,
    Adafruit_BMP280::STANDBY_MS_500
  );

  // Initialisation carte SD
  if (SD.begin(SD_CS_PIN)) {
    sdDisponible = true;
    // Écriture entête CSV si fichier nouveau
    if (!SD.exists(FICHIER_CSV)) {
      File f = SD.open(FICHIER_CSV, FILE_WRITE);
      if (f) {
        f.println(F("timestamp,temp_C,hum_pct,pres_hPa,lux_pct"));
        f.close();
      }
    }
    Serial.println(F("INFO: Carte SD OK"));
  } else {
    Serial.println(F("INFO: Pas de carte SD - mode serie uniquement"));
  }

  lcd.clear();
  lcd.print(F("Pret!"));
  delay(800);
  lcd.clear();
}

// ============================================================
void loop() {
  unsigned long maintenant = millis();

  if (maintenant - derniereMesure >= INTERVALLE_MS) {
    derniereMesure = maintenant;
    compteur++;

    lireCapteurs();
    afficherLCD();
    envoyerSerie();

    if (sdDisponible) {
      enregistrerSD();
    }
  }
}

// ============================================================
// Lecture des trois capteurs
// ============================================================
void lireCapteurs() {
  // --- DHT22 ---
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (!isnan(t)) temperature = t;
  else Serial.println(F("WARN: Lecture DHT22 echouee"));

  if (!isnan(h)) humidite = h;

  // --- BMP280 ---
  pression = bmp.readPressure() / 100.0F; // Pa → hPa

  // --- LDR (pont diviseur de tension) ---
  int valeurADC = analogRead(LDR_PIN);
  luminosite = calcLuminositePercent(valeurADC);
}

// ============================================================
// Conversion ADC → pourcentage luminosité
// ============================================================
int calcLuminositePercent(int valeurADC) {
  // ADC 0..1023 : 0 = obscurité totale, 1023 = lumière max
  return map(valeurADC, 0, 1023, 0, 100);
}

// ============================================================
// Affichage sur LCD 16x2
// ============================================================
void afficherLCD() {
  static bool page = false;
  page = !page; // Alternance entre deux écrans

  lcd.clear();

  if (!page) {
    // Écran 1 : Température & Humidité
    lcd.setCursor(0, 0);
    lcd.print(F("T:"));
    lcd.print(temperature, 1);
    lcd.print(F("C  H:"));
    lcd.print((int)humidite);
    lcd.print(F("%"));

    lcd.setCursor(0, 1);
    lcd.print(F("P:"));
    lcd.print((int)pression);
    lcd.print(F("hPa"));
  } else {
    // Écran 2 : Pression & Luminosité
    lcd.setCursor(0, 0);
    lcd.print(F("Pression:"));
    lcd.print((int)pression);
    lcd.print(F("hPa"));

    lcd.setCursor(0, 1);
    lcd.print(F("Luminosite: "));
    lcd.print(luminosite);
    lcd.print(F("%"));
  }
}

// ============================================================
// Envoi des données sur le port série (CSV)
// ============================================================
void envoyerSerie() {
  Serial.print(compteur);
  Serial.print(F(","));
  Serial.print(temperature, 2);
  Serial.print(F(","));
  Serial.print(humidite, 2);
  Serial.print(F(","));
  Serial.print(pression, 2);
  Serial.print(F(","));
  Serial.println(luminosite);
}

// ============================================================
// Enregistrement sur carte SD
// ============================================================
void enregistrerSD() {
  File fichier = SD.open(FICHIER_CSV, FILE_WRITE);
  if (fichier) {
    fichier.print(compteur);
    fichier.print(F(","));
    fichier.print(temperature, 2);
    fichier.print(F(","));
    fichier.print(humidite, 2);
    fichier.print(F(","));
    fichier.print(pression, 2);
    fichier.print(F(","));
    fichier.println(luminosite);
    fichier.close();
  } else {
    Serial.println(F("ERREUR: Impossible d'ecrire sur SD"));
  }
}
