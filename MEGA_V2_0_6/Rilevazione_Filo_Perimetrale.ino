void Check_Wire_In_Out() {
  // Verifica se il tagliaerba è dentro o fuori dal filo perimetrale

  if (Safety_Check_MPU_Immediate()) return;

  if (Perimeter_Wire_Enabled == 0) {
    Outside_Wire = 0;
    return;
  }

  if (Perimeter_Wire_Enabled == 1) {

    for (int i = 0; i < 4; i++) {
      if (Safety_Delay(5)) return;
      ADCMan.run();
      UpdateWireSensor();

      if (Safety_Delay(5)) return;
      ADCMan.run();
      UpdateWireSensor();

      if (Safety_Delay(5)) return;
      ADCMan.run();
      UpdateWireSensor();

      if (Safety_Delay(5)) return;
      PrintBoundaryWireStatus();
    }

    // Fuori dal filo
    if ((perimeter.isInside(0)) == 0) {
      Outside_Wire = 1;

      if (Mower_Running == 1) {
        Motor_Action_Stop_Motors();
      }

      Print_LCD_Wire();
      Outside_Wire_Count++;
    }

    // Dentro al filo
    if ((perimeter.isInside(0)) == 1) {
      Outside_Wire = 0;
      Outside_Wire_Count = 0;
      Wire_Refind_Tries = 0;
    }
  }

  if (Safety_Check_MPU_Immediate()) return;

  if (Outside_Wire_Count >= Outside_Wire_Count_Max) {

    if (Action_On_Over_Wire_Count_Max == 1) {
      Manouver_Hibernate_Mower();
      return;
    }

    if (Action_On_Over_Wire_Count_Max == 2) {
      Manouver_Outside_Wire_ReFind_Function();
      return;
    }

    if (Action_On_Over_Wire_Count_Max == 3) {

      lcd.clear();
      lcd.print("Trova Filo");
      lcd.setCursor(0, 1);
      lcd.print("Funzione Speciale");

      if (WIFI_Enabled == 1) Get_WIFI_Commands();
      if (Safety_Check_MPU_Immediate()) return;

      // In questa fase è meglio fermare le lame subito
      Motor_Action_Stop_Spin_Blades_Immediate();

      if (Safety_Delay(1000)) return;

      Outside_Wire_Count = 0;

      Specials_Find_Wire_Track();

      if (Safety_Check_MPU_Immediate()) return;

      if (WIFI_Enabled == 1) Get_WIFI_Commands();
      if (Safety_Check_MPU_Immediate()) return;

      SetPins_ToTurnRight();

      Motor_Action_Go_Accel(Mower_Turn_Delay_Max);

      if (Safety_Check_MPU_Immediate()) return;

      Motor_Action_Stop_Motors();

      UpdateWireSensor();
      PrintBoundaryWireStatus();

      if (Safety_Delay(1000)) return;

      UpdateWireSensor();
      ADCMan.run();
      PrintBoundaryWireStatus();

      Wire_Refind_Tries++;
      Loop_Cycle_Mowing = 0;

      if (Manuel_Mode == 0) Get_WIFI_Commands();

      Serial.println("");
      Serial.print("|Wire Refind Atempts:");
      Serial.print(Wire_Refind_Tries);
      Serial.print("|");
      Serial.println("");

      if (Wire_Refind_Tries > 4) {
        lcd.print("Filo Non Trovato");

        Motor_Action_Stop_Motors();
        Motor_Action_Stop_Spin_Blades_Immediate();
        Turn_Off_Relay();

        lcd.clear();

        if (Safety_Check_MPU_Immediate()) return;

        Manouver_Park_The_Mower();

        Serial.println("");
        Serial.println("Max refind tries exceeded - Parking the Mower");

        if (Safety_Delay(2000)) return;
      }
    }
  }
}


//Verificare che il cavo perimetrale sia acceso
//************************************************************************************
void TestforBoundaryWire() {
  // ==========================================================
  // FILO DISABILITATO DA MENU
  // ==========================================================
  if (Perimeter_Wire_Enabled == 0) {
    Serial.print(F("Wire:TEST|"));
    Wire_Detected = 1;
    Wire_Off      = 0;
    MAG_Now       = 0;
    return;
  }

  // ==========================================================
  // LETTURA FILO PERIMETRALE
  // ==========================================================
  int wireOnSamples = 0;
  int peakMag       = 0;

  for (int i = 0; i < WIRE_SAMPLES_TOTAL; i++) {
    ADCMan.run();
    delay(5);

    int mag = perimeter.getMagnitude(0);

    if (abs(mag) > abs(peakMag)) {
      peakMag = mag;
    }

    if (abs(mag) >= WIRE_MAG_THRESHOLD) {
      wireOnSamples++;
    }
  }
  MAG_Now = peakMag;

  // ==========================================================
  // LOGICA ANTI FALSI POSITIVI
  // ==========================================================

  bool wirePresentNow = (wireOnSamples >= WIRE_ON_MIN_SAMPLES);

  if (wirePresentNow) {
    Wire_Detected = 1;
    Wire_Off = 0;
    Print_LCD_Wire_ON();
  } 
  else {
    // Non dichiaro subito filo OFF.
    // Incremento solo il contatore di sospetto filo spento.
    Wire_Off++;

    if (Wire_Off >= WIRE_OFF_CONFIRM_CYCLES) {
      Wire_Detected = 0;
      Print_LCD_NO_Wire();
    } 
    else {
      // Stato ancora considerato valido per evitare false fermate
      Wire_Detected = 1;
      Print_LCD_Wire_ON();
    }
  }

  // ==========================================================
  // ARRESTO ROBOT SOLO DOPO CONFERMA REALE
  // ==========================================================
  if ((Wire_Off > Count_Wire_Off) &&
      (Mower_Docked == 0) &&
      (Mower_Parked == 0) &&
      (Wire_Check_Soft_Mode == false)) {

    Serial.println(F("Wire Test Failed - Trying Recovery"));

    bool recoveryOK = Recover_Wire_Off_By_Reversing();

    if (recoveryOK == true) {
      Serial.println(F("Wire Recovery OK - Continue"));
      return;
    }

    Serial.println(F("Wire Recovery Failed - Hibernating Mower"));
    Manouver_Hibernate_Mower();
  }

  // ==========================================================
  // DEBUG SERIALE
  // ==========================================================
  Serial.print(F("Wire:"));
  if (Wire_Detected == 0) Serial.print(F("OFF|"));
  else                    Serial.print(F("ON|"));

  Serial.print(F("MAG:"));
  Serial.print(MAG_Now);
  Serial.print(F("|"));
  Serial.print(F("SamplesON:"));
  Serial.print(wireOnSamples);
  Serial.print(F("|"));
  Serial.print(F("WireOff:"));
  Serial.print(Wire_Off);
  Serial.print(F("|"));
}


bool Recover_Wire_Off_By_Reversing() {

  Serial.println(F("Wire OFF - Recovery reverse start"));

  // Evita che durante la manovra il controllo filo mandi subito il robot in blocco
  Wire_Check_Soft_Mode = true;

  Motor_Action_Stop_Motors();
  delay(300);

  // Arretramento con rampa
  SetPins_ToGoBackwards();
  Motor_Action_Go_Accel(Mower_Reverse_Delay);

  Motor_Action_Stop_Motors();
  delay(300);

  // Reset parziale prima del controllo
  Wire_Off = 0;

  // Riattiva controllo normale
  Wire_Check_Soft_Mode = false;

  // Ricontrollo filo
  int wireOnSamples = 0;
  int peakMag       = 0;

  for (int i = 0; i < WIRE_SAMPLES_TOTAL; i++) {
    ADCMan.run();
    delay(5);

    int mag = perimeter.getMagnitude(0);

    if (abs(mag) > abs(peakMag)) {
      peakMag = mag;
    }

    if (abs(mag) >= WIRE_MAG_THRESHOLD) {
      wireOnSamples++;
    }
  }

  MAG_Now = peakMag;

  bool wirePresentNow = (wireOnSamples >= WIRE_ON_MIN_SAMPLES);

  Serial.print(F("Recovery Wire SamplesON:"));
  Serial.print(wireOnSamples);
  Serial.print(F("|MAG:"));
  Serial.print(MAG_Now);
  Serial.print(F("|"));

  if (wirePresentNow) {
    Wire_Detected = 1;
    Wire_Off = 0;
    Print_LCD_Wire_ON();

    Serial.println(F("Wire recovery OK"));
    return true;
  }

  Wire_Detected = 0;
  Print_LCD_NO_Wire();

  Serial.println(F("Wire recovery FAILED"));
  return false;
}


// Legge ogni 50 ms se perimeter.isInside è 0 (Fuori) o 1 (Dentro) sensore SX
void UpdateWireSensor() {
  if (millis() >= nextTime) {
    nextTime = millis() + 10;
    bool inNow = perimeter.isInside(0);
    if (inNow != inside) {
      counter++;
    }
    inside = inNow;
  }
}

// Legge ogni 50 ms se perimeter.isInside è 0 (Fuori) o 1 (Dentro) sensore DX
void UpdateWireSensorRight() {
  if (millis() >= nextTimeR) {
    nextTimeR = millis() + 10;
    bool inNow = perimeter.isInside(1);
    if (inNow != insideR) {
      counterR++;
    }
    insideR = inNow;
  }
}

// Lettura immediata se perimeter.isInside è 0 (Fuori) o 1 (Dentro) nella rotazione sul filo sensore SX
void UpdateWireSensor2() {
  bool inNow = perimeter.isInside(0);
  if (inNow != inside) {
    counter++;
  }
  inside = inNow;
}

// Lettura immediata se perimeter.isInside è 0 (Fuori) o 1 (Dentro) nella rotazione sul filo  sensore DX
void UpdateWireSensorRight2() {
  bool inNow = perimeter.isInside(1);
  if (inNow != insideR) {
    counterR++;
  }
  insideR = inNow;
}


void PrintBoundaryWireStatus() {

  Serial.print("IN/OUT:");
  Serial.print((perimeter.isInside(0)));
  Serial.print("|");
  Serial.print("Mag:");
  Serial.print((int)perimeter.getMagnitude(0));
  Serial.print("|");
  Serial.print("Smag:");
  Serial.print((int)perimeter.getSmoothMagnitude(0));
  Serial.print("|");
  Serial.print("Q:");
  Serial.print((perimeter.getFilterQuality(0)));
  Serial.print("|");
  }
