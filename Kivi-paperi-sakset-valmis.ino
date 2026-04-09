#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x20,16,2);

// spesiaalimerkit
byte ae[] = { //ä-kirjain
  B01010,
  B00000,
  B01110,
  B00001,
  B01111,
  B10001,
  B01111,
  B00000,
};

byte sideeyes[] = {
  B00000,
  B11111,
  B00001,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
};

const uint8_t red = 5;
const uint8_t green = 6;
const uint8_t blue = 3;

const uint8_t sw1 = 8;    // kivi
const uint8_t sw2 = 9;    // paperi
const uint8_t sw3 = 10;   // sakset
const uint8_t sw4 = 11;   // start

String valintaTeksti = String("");
String vastausTeksti = String("");

int valinta = 0;       // pelaajan valinta
int vastaus = 0;       // arduinon valinta
int pelit = 0;         // pelattujen pelien määrä
int wins = 0;          // voitettujen pelien määrä
int loses = 0;         // hävittyjen pelien määrä
int ties = 0;          // tasapelit
int loppu = 0;         // while loopin lopetuskäsky
int nappi = 0;         // switch-casee varten painettu nappi

void setup() {
  // tähän tulee alustukset
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(blue, OUTPUT);

  pinMode(sw1, INPUT_PULLUP);
  pinMode(sw2, INPUT_PULLUP);
  pinMode(sw3, INPUT_PULLUP);
  pinMode(sw4, INPUT_PULLUP);

  digitalWrite(sw1, HIGH);
  digitalWrite(sw2, HIGH);
  digitalWrite(sw3, HIGH);
  digitalWrite(sw4, HIGH);

 // valotoiminto, mikä halutaan alkuun
  lcd.init(); 
  lcd.createChar(0, ae);
  lcd.createChar(1, sideeyes);

  lcd.backlight();
  lcd.print("Kivi-paperi-sakset!");
  digitalWrite(red, 0);
  digitalWrite(green, 0);
  digitalWrite(blue, 255);

  Serial.begin(9600);
}

void loop() {
  digitalWrite(red, 0);
  digitalWrite(green, 0);
  digitalWrite(blue, 255);
  switch(nappi){
    case 0: //alkuvalikko
      while(nappi == 0){
          lcd.scrollDisplayLeft();
          delay(200);
          lcd.setCursor(0,0);
          lcd.print("Kivi-paperi-sakset!");
          lcd.setCursor(0,1);
          lcd.print("Peli: START | Tilastot: KIVI");
        if(digitalRead(sw4) == LOW){
          nappi = 4; // peli
        }
        if(digitalRead(sw1) == LOW){
          nappi = 1; // tilastot
        }
      }
      lcd.clear();
      lcd.setCursor(0,0);
      break;
    case 4: // peli
      loppu = 0;
        while(loppu != 1){
          digitalWrite(red, 0);
          digitalWrite(green, 0);
          digitalWrite(blue, 255);
          valinta = 0;
          lcd.print("Valmiina?");
          delay(2000);
          lcd.clear();
          lcd.print("Kivi, paperi ");
          lcd.setCursor(0,1);
          lcd.print("vai sakset?");
          pelit = pelit+1;

          // pelaajan valinta: kivi(1), paperi(2) vai sakset(3)?
          while( valinta == 0){
            if(digitalRead(sw1) == LOW){
              valinta = 1;
              valintaTeksti = String("kivi");// kivi
            }
            if(digitalRead(sw2) == LOW){
              valinta = 2;
              valintaTeksti = String("paperi");// paperi
            }
            if(digitalRead(sw3) == LOW){
              valinta = 3;
              valintaTeksti = String("sakset");// sakset
            }
          }
          // arduino arpoo oman vastauksensa
          vastaus = random(1,4);
          if(vastaus==1){
            vastausTeksti = String("kivi"); // kivi
          }
          if(vastaus==2){
            vastausTeksti = String("paperi"); // paperi
          }
          if(vastaus==3){
            vastausTeksti = String("sakset"); // sakset
          }

          // valintojen näyttö
          lcd.clear();
          lcd.setCursor(0,0);
          lcd.print("Pelaaja: ");
          lcd.print(valintaTeksti);
          delay(1000);
          lcd.setCursor(0,1);
          lcd.print("Arduino: ");
          lcd.print(vastausTeksti);
          delay(750);
          lcd.clear();
          // tuloksen määrittäminen
          // vertailu
          // voittajan ilmoitus (näyttö + ledit)
          if(valinta == vastaus){
            ties += 1;
            digitalWrite(red, 255);
            digitalWrite(green, 255);
            digitalWrite(blue, 255);
            lcd.setCursor(0,0);
            lcd.print("Tasapeli");
            lcd.setCursor(0,1);
            lcd.print("Uudestaan!!!");
            delay(3000);
            lcd.clear();
          }
          else if((valinta == 1 && vastaus == 3)||(valinta == 2 && vastaus == 1)||(valinta == 3 && vastaus == 2)){
            wins += 1;
            digitalWrite(red, 0);
            digitalWrite(green, 255);
            digitalWrite(blue, 0);
            lcd.setCursor(0,0);
            lcd.print("Voitit... (");
            lcd.write(byte(1));
            lcd.print("_");
            lcd.write(byte(1));
            lcd.print(")");
            lcd.setCursor(0,1);
            lcd.print("tosi kiva juttu");
            delay(3000);
            lcd.clear();
            loppu = 1;
          }
          else{
            loses += 1;
            digitalWrite(red, 255);
            digitalWrite(green, 0);
            digitalWrite(blue, 0);            
            lcd.setCursor(0,0);
            lcd.print("H");
            lcd.write(byte(0));
            lcd.print("visit! (^o^)");
            lcd.setCursor(0,1);
            lcd.print("HEHEHEHEHE");
            delay(3000);
            lcd.clear();
            loppu = 1;
            }
          }  
      nappi = 0;
      break;
      digitalWrite(red, 250);
      digitalWrite(green, 0);
      digitalWrite(blue, 250);

      lcd.setCursor(0,0);
      lcd.print("Pelatut pelit: ");
      lcd.setCursor(0,1);
      lcd.print(pelit);
      delay(3000);
      lcd.clear();
    case 1: // tilastot

      lcd.setCursor(0,0);
      lcd.print("Voitetut pelit:");
      lcd.setCursor(0,1);
      lcd.print(wins);
      delay(3000);
      lcd.clear();

      lcd.setCursor(0,0);
      lcd.print("H");
      lcd.write(byte(0));
      lcd.print("vityt pelit:");
      lcd.setCursor(0,1);
      lcd.print(loses);
      delay(3000);
      lcd.clear();

      lcd.setCursor(0,0);
      lcd.print("Tasapelit:");
      lcd.setCursor(0,1);
      lcd.print(ties);
      delay(3000);
      lcd.clear();

      Serial.print("Pelit: ");
      Serial.println(pelit);
      Serial.print("Voitot: ");
      Serial.println(wins);
      Serial.print("Häviöt: ");
      Serial.println(loses);
      Serial.print("Tasapelit: ");
      Serial.println(ties);
      Serial.print("\n");

      nappi = 0;
      lcd.setCursor(0,0);
      break; 
  }
}
