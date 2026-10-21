#include <Servo.h>

// --- CONFIGURATION ---
Servo roueGauche;
Servo roueDroite;

// Capteur AVANT
const int trigPinAv = 2;
const int echoPinAv = 3;

// Capteur GAUCHE (Nouveau)
const int trigPinGa = 5;
const int echoPinGa = 6;

// LED Batterie
const int ledPin = 4;

void setup() {
  roueGauche.attach(9);
  roueDroite.attach(10);

  pinMode(trigPinAv, OUTPUT); pinMode(echoPinAv, INPUT);
  pinMode(trigPinGa, OUTPUT); pinMode(echoPinGa, INPUT);
  pinMode(ledPin, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  // 1. VÉRIFICATION BATTERIE
  long voltage = lireVcc(); // Mesure la tension interne en millivolts

  // Si la tension interne chute sous 4.7V (batterie faible) -> Allumer LED
  if (voltage < 4700) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }

  // 2. LECTURE DES CAPTEURS
  int distAvant = mesurerDistance(trigPinAv, echoPinAv);
  int distGauche = mesurerDistance(trigPinGa, echoPinGa);

  // 3. PILOTAGE DU ROBOT

  if (distAvant < 20) {
    // --- OBSTACLE DEVANT ! ---
    // On s'arrête et on recule un peu
    arret();
    delay(200);
    reculer();
    delay(500);
    tournerDroite(); // On fait demi-tour
    delay(600);
  }
  else if (distGauche < 15) {
    // --- MUR TROP PRÈS À GAUCHE ! ---
    // On corrige la trajectoire vers la droite sans s'arrêter
    correctionDroite();
    delay(300);
  }
  else {
    // --- VOIE LIBRE ---
    avancerVite();
  }
}

// --- LES FONCTIONS DE MOUVEMENT ---

void avancerVite() {
  roueGauche.write(180); // Max Vitesse
  roueDroite.write(0);   // Max Vitesse
}

void correctionDroite() {
  // On ralentit la roue droite pour tourner doucement à droite
  roueGauche.write(180);
  roueDroite.write(60);  // Ralentit un peu
}

void reculer() {
  roueGauche.write(0);
  roueDroite.write(180);
}

void tournerDroite() {
  roueGauche.write(180);
  roueDroite.write(180);
}

void arret() {
  roueGauche.write(90);
  roueDroite.write(90);
}

// Fonction pour mesurer la distance (valable pour les deux capteurs)
int mesurerDistance(int trig, int echo) {
  digitalWrite(trig, LOW); delayMicroseconds(2);
  digitalWrite(trig, HIGH); delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duree = pulseIn(echo, HIGH, 20000); // Timeout court pour aller plus vite
  if (duree == 0) return 999;
  return duree * 0.034 / 2;
}

// Fonction complexe pour lire le voltage interne de l'Arduino
long lireVcc() {
  // Lit la référence interne 1.1V par rapport à AVcc
  #if defined(__AVR_ATmega32U4__) || defined(__AVR_ATmega1280__) || defined(__AVR_ATmega2560__)
    ADMUX = _BV(REFS0) | _BV(MUX4) | _BV(MUX3) | _BV(MUX2) | _BV(MUX1);
  #elif defined (__AVR_ATtiny24__) || defined(__AVR_ATtiny44__) || defined(__AVR_ATtiny84__)
    ADMUX = _BV(MUX5) | _BV(MUX0);
  #elif defined (__AVR_ATtiny25__) || defined(__AVR_ATtiny45__) || defined(__AVR_ATtiny85__)
    ADMUX = _BV(MUX3) | _BV(MUX2);
  #else
    ADMUX = _BV(REFS0) | _BV(MUX3) | _BV(MUX2) | _BV(MUX1);
  #endif
  delay(2); // Pause pour stabilisation
  ADCSRA |= _BV(ADSC); // Convertir
  while (bit_is_set(ADCSRA, ADSC));
  uint8_t low  = ADCL;
  uint8_t high = ADCH;
  long result = (high << 8) | low;
  result = 1125300L / result; // Calculer Vcc en millivolts
  return result;
}
