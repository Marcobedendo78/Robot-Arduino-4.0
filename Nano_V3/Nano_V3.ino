//////////////////////////////////////////////////////////////////////////////////////////////////////
// Robot tagliaerba Arduino                                                                         //
// Versione modificata da Bedendo Marco                                                             //
// Sketch NANO_V3                                                                                   //
//                                                                                                  //
// Questa versione gestisce la lettura dei sensori analogici e invia i dati al MEGA via seriale.    //
//                                                                                                  //
// 🔧 Funzioni principali:                                                                          //
// - Lettura corrente di carica batteria (ACS712 5A su A1)                                          //
// - Lettura tensione batteria (A2 con partitore modificato 75kΩ / 7.5kΩ)                           //
// - Lettura sensore pioggia (A3)                                                                   //
// - Lettura corrente motori ruote (ACS712 5A su A6)                                                //
// - Lettura corrente motore lama (ACS712 30A su A7)                                                //
//                                                                                                  //
// 📡 Comunicazione con Arduino MEGA:                                                               //
// I valori vengono trasmessi in formato RAW via SoftwareSerial:                                    //
// - 'Q' → corrente carica                                                                          //
// - 'J' → tensione batteria                                                                        //
// - 'W' → sensore pioggia                                                                          //
// - 'S' → corrente ruote                                                                           //
// - 'E' → corrente lama                                                                            //
//                                                                                                  //
// ⚠️ Note tecniche:                                                                               //
// - I valori inviati sono RAW (ADC 0–1023) per maggiore stabilità lato MEGA                        //
// - Il calcolo in ampere viene eseguito nel MEGA                                                   //
// - Sensibilità ACS712:                                                                            //
//      5A  → 185 mV/A                                                                              //
//      30A → 66 mV/A                                                                               //
// - Offset ACS712: circa 2.5V (da calibrare se necessario)                                         //
//                                                                                                  //
// Questa versione introduce il monitoraggio dell’assorbimento della lama per permettere            //
// al MEGA di regolare dinamicamente il PWM e ottimizzare i consumi.                                //
//                                                                                                  //
// Versione: NANO_V3                                                                                //
//////////////////////////////////////////////////////////////////////////////////////////////////////
#include <SoftwareSerial.h>

SoftwareSerial mySerial(10, 11);  // RX, TX

// Amp Sensor Variables.
int RawValueAmp = 0;
int RawValueVolt = 0;
int RawWheelAmp = 0;
int RawCutAmp = 0;
int Raining = 5;
int Charging = 0;

// Trasmissione dei valori grezzi del sensore ad Arduino MEGA
float AmpsTX;
float VoltsTX;
float WheelAmpsTX;
float CutAmpsTX;
bool Test;
int Wheel_Blocked;
float AmpLimit = 0.5;

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);
  Test = 0;

  pinMode(A1, INPUT);    // Amp Charge
  pinMode(A2, INPUT);    // Volt Sensor
  pinMode(A3, INPUT);    // Rain Sensor
  pinMode(A6, INPUT);    // Wheel Amp
  pinMode(A7, INPUT);    // Cut Amp

  if (Test == 1) {
    RawValueAmp = 510;
    RawValueVolt = 500;
    RawWheelAmp = 510;
    RawCutAmp = 510;
  }
}

void Calculate_Volt_Amp() {

  // Calcola il valore dell'amplificatore dai perni di ricarica
  int mVperAmp = 185;     // 66 per sensore 30A - 100 per sensore 20A - 185 per sensore 5A
  int ACSoffset = 2500;
  double VoltageAmp = 0;

  VoltageAmp = (RawValueAmp / 1024.0) * 5000;   // Gets you mV
  AmpsTX = ((VoltageAmp - ACSoffset) / mVperAmp);

  VoltageAmp = (RawWheelAmp / 1024.0) * 5000;   // Gets you mV
  WheelAmpsTX = ((VoltageAmp - ACSoffset) / mVperAmp);

  // Calcola il valore dell'assorbimento lama con ACS712 30A
  int mVperAmpCut = 66;     // 66 per sensore 30A
  VoltageAmp = (RawCutAmp / 1024.0) * 5000;     // Gets you mV
  CutAmpsTX = ((VoltageAmp - ACSoffset) / mVperAmpCut);

  // Evita piccoli negativi dovuti al rumore
  if (CutAmpsTX < 0.0) CutAmpsTX = 0.0;

  // Calcola il valore del sensore di tensione dalla batteria
  float vout = 0.0;
  float R1 = 75000;      // Resistore da 75kΩ per lipo 8s in origine era 30kΩ
  float R2 = 7500;       // Resistore originale da 7.5kΩ
  vout = (RawValueVolt * 5.0) / 1024.0;
  VoltsTX = vout / (R2 / (R1 + R2));
}

void TX_Volts() {
  mySerial.print(VoltsTX);
  mySerial.println("J");   // Voltage
  Serial.print("VoltsTX = ");
  Serial.print(VoltsTX);
  Serial.print("|");
}

void TX_Raw_Value_Volts() {
  mySerial.print(RawValueVolt);
  mySerial.println("J");
}

void TX_Charge() {
  mySerial.print(Charging);
  mySerial.println("Q");   // Charge
}

void TX_Raw_Value_Charge() {
  mySerial.print(RawValueAmp);
  mySerial.println("Q");
}

void TX_Raining() {
  mySerial.print(Raining);
  mySerial.println("W");   // Rain
}

void TX_Wheel_Blocked() {
  mySerial.print(RawWheelAmp);
  mySerial.println("S");   // Wheel amps
}

void TX_Cut_Amp() {
  mySerial.print(RawCutAmp);
  mySerial.println("E");   // Blade amps
}

void loop() {

  // Legge i valori del sensore del numero grezzo di amp e volt
  if (Test == 0) {
    RawValueAmp = analogRead(A1);
    RawValueVolt = analogRead(A2);
    Raining = analogRead(A3);
    RawWheelAmp = analogRead(A6);
    RawCutAmp = analogRead(A7);
  }

  if (Test == 1) {
    RawValueAmp = RawValueAmp + 1;
    if (RawValueAmp > 550) RawValueAmp = 500;

    RawValueVolt = RawValueVolt + 1;
    if (RawValueVolt > 550) RawValueVolt = 500;

    RawWheelAmp = RawWheelAmp + 1;
    if (RawWheelAmp > 550) RawWheelAmp = 500;

    RawCutAmp = RawCutAmp + 1;
    if (RawCutAmp > 550) RawCutAmp = 500;
  }

  Serial.print("VoltsTX Raw = ");
  Serial.print(RawValueVolt);
  Serial.print("|");

  Serial.print("AmpsTX Raw = ");
  Serial.print(RawValueAmp);
  Serial.print("|");

  Serial.print("Wheel Raw = ");
  Serial.print(RawWheelAmp);
  Serial.print("|");

  Serial.print("Cut Raw = ");
  Serial.print(RawCutAmp);
  Serial.print("|");

  Calculate_Volt_Amp();

  Serial.print("VoltsTX = ");
  Serial.print(VoltsTX);
  Serial.print("|");

  if (AmpsTX < 0.4) Charging = 0;
  if (AmpsTX > 0.4) Charging = 4;

  Serial.print("Charging = ");
  Serial.print(Charging);
  Serial.print("|");

  Serial.print("AmpsTX = ");
  Serial.print(AmpsTX);
  Serial.print("|");

  Serial.print("Rain Sensor Raw = ");
  Serial.print(Raining);
  Serial.print("|");

  if (Raining < 100) Raining = 0;
  if (Raining >= 100) Raining = 1;

  Serial.print("Raining = ");
  Serial.print(Raining);
  Serial.print("|");

  Serial.print("Wheel Amps = ");
  Serial.print(WheelAmpsTX);
  Serial.print("|");

  Serial.print("Cut Amps = ");
  Serial.print(CutAmpsTX);
  Serial.print("|");

  if (WheelAmpsTX > AmpLimit) {
    Serial.print("!! Wheel Blocked !!|");
    Wheel_Blocked = 4;
  }

  if (WheelAmpsTX <= AmpLimit) {
    Wheel_Blocked = 0;
  }

  Serial.println("");

  // TX_Charge();
  TX_Raw_Value_Charge();
  delay(5);

  // TX_Volts();
  TX_Raw_Value_Volts();
  delay(5);

  TX_Raining();
  delay(5);

  TX_Wheel_Blocked();
  delay(5);

  TX_Cut_Amp();
  delay(5);
}