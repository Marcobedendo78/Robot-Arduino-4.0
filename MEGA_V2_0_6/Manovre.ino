// Le manovre sono un insieme di funzioni di movimento o azioni motorie che vengono chiamate regolarmente
// e.g. Turn the mower around

// Sposta il tosaerba in avanti nel giardino e attiva le funzioni della bussola se abilitate
void Manouver_Mow_The_Grass() {

  // --- variabili statiche per lo stato del run per la rampa di accelerazione ---
  static int  lastCycle = -1;
  static bool ramp_done_this_run = false;

  Motor_Action_Spin_Blades();
  SetPins_ToGoForwards();

  // Nuovo run rilevato
  if (Loop_Cycle_Mowing == 0) {
    CalibraGyroZ();
    ramp_done_this_run = false;
    Spiral_PID_Reset_Required = true;
  }

  // Rampa di accelerazione non bloccante
  if (!ramp_done_this_run) {
    if (!Motor_Action_SoftStart_IsActive()) {
      Motor_Action_SoftStart_To_Mow(RAMP_TIME_MS);
    } else {
      Motor_Action_SoftStart_To_Mow(0);
      if (!Motor_Action_SoftStart_IsActive()) {
        ramp_done_this_run = true;
      }
    }

    // Finché la rampa è attiva, non toccare i PWM altrove
    if (!ramp_done_this_run) {
      lastCycle = Loop_Cycle_Mowing;
      Loop_Cycle_Mowing++;
      return;
    }
  }

  // ----- DA QUI IN POI: controllo normale -----

  Loop_Cycle_Mowing++;

  Serial.print(F("Loop:"));
  Serial.print(Loop_Cycle_Mowing);
  Serial.print(F("|"));
  lcd.setCursor(14, 1);
  delay(1);

  // =====================================================
  // PRIMI CICLI
  // =====================================================
  if (Loop_Cycle_Mowing < 3) {
    Serial.print(F("C-Lock:OFF"));
    Serial.print(F("|"));

    if (Pattern_Mow == 2) {
      Print_LCD_Spiral();
      Serial.print(F("Spiral:ON"));
      Serial.print(F("|"));
      Pattern_Mow_Spirals();
    } 
    else {
      Print_LCD_Mowing();
      if ((Compass_Heading_Hold_Enabled == 1) && (GYRO_Enabled == 1)) {
        Controllo_PID_Gyro(Gyro_Heading);
      } else {
        Motor_Action_Go_Full_Speed();
      }
    }
  }

  // =====================================================
  // CICLO 3
  // =====================================================
  if (Loop_Cycle_Mowing == 3) {

    if (Pattern_Mow == 0) {
      if ((Compass_Heading_Hold_Enabled == 1) && (GYRO_Enabled == 1)) {
        Controllo_PID_Gyro(Gyro_Heading);
        GYRO_Heading_Locked = 0;
      } else {
        Serial.print(F("C-Lock:OFF"));
        Serial.print(F("|"));
        Print_LCD_Compass_Mowing();
        Motor_Action_Go_Full_Speed();
        Serial.println(F("Gyro non attivato"));
        Compass_Heading_Locked = 0;
      }
    }

    if (Pattern_Mow == 1) {
      Print_LCD_Parallel();
      Serial.print(F("Parallel:ON"));
      Serial.print(F("|"));
      if ((Compass_Heading_Hold_Enabled == 1) && (GYRO_Enabled == 1)) {
        Controllo_PID_Gyro(Gyro_Heading);
        GYRO_Heading_Locked = 0;
      } else {
        Motor_Action_Go_Full_Speed();
        Serial.println(F("Gyro non attivato"));
      }
    }

    if (Pattern_Mow == 2) {
      Compass_Heading_Locked = 0;
      GYRO_Heading_Locked = 0;
      Print_LCD_Spiral();
      Serial.print(F("Spiral:ON"));
      Serial.print(F("|"));

      // La spirale usa il suo PID interno
      Spiral_PID_Reset_Required = true;
      Pattern_Mow_Spirals();
    }
  }

  // =====================================================
  // CICLI SUCCESSIVI
  // =====================================================
  if (Loop_Cycle_Mowing > 3) {

    if (Pattern_Mow == 0) {
      if (Compass_Heading_Locked == 0) {
        lcd.setCursor(0, 1);
        Serial.print(F("C-Lock:OFF"));
        Serial.print(F("|"));
        lcd.print("Falciatura     ");
        Motor_Action_Go_Full_Speed();
        Compass_Steering_Status = 0;
      }
      if ((Compass_Heading_Hold_Enabled == 1) && (GYRO_Enabled == 1)) {
        if ((Loop_Cycle_Mowing % 2) == 0) {
          Print_LCD_Compass_Mowing();
          Serial.print(F("C-Lock:ON_"));
          Serial.print(F("|"));
          Controllo_PID_Gyro(Gyro_Heading);
          GYRO_Heading_Locked = 0;
        }
      }
    }

    if (Pattern_Mow == 1) {
      Pattern_Mow_Parallel();
    }

    if (Pattern_Mow == 2) {
      Pattern_Mow_Spirals();
    }
  }

  // =====================================================
  // LIMITE CICLI
  // =====================================================
  int Max_Cycles_Active;
  if (Pattern_Mow != 2) Max_Cycles_Active = Max_Cycles_Straight;
  if ((Pattern_Mow == 2) && (Spiral_Mow == 3)) Max_Cycles_Active = Max_Cycles_Straight;
  if ((Pattern_Mow == 2) && (Spiral_Mow < 3)) Max_Cycles_Active = Spiral_Exit_Cycles;

  if (Loop_Cycle_Mowing > Max_Cycles_Active) {
    Serial.println("");
    Serial.println(F("Loop Cycle at Max"));
    Serial.println("");

    Motor_Action_Stop_Spin_Blades();
    Manouver_Turn_Around();

    // Dopo la rotazione
    Get_GYRO_Reading();
    targetHeading = Gyro_Heading;
    pid_integral = 0;
    pid_lastError = 0;
    lastTime = millis();

    Loop_Cycle_Mowing = 0;
    Spiral_PID_Reset_Required = true;
    lcd.clear();
  }
}
 

// Turn Around definisce come deve reagire il tagliaerba quando viene attivato un cavo o un sensore sonar.
// Ora con il taglio a spirale si decide anche la logica di quale forma a spirale sarà la prossima
void Manouver_Turn_Around() {
  Wire_Check_Soft_Mode = true;
  Wire_Off = 0;
  Motor_Action_Stop_Motors();

  if (Outside_Wire == 1)  Serial.println(F("Il tagliaerba è fuori dal cavo"));
  if (Wheel_Blocked == 4) Serial.println(F("Le ruote del tagliaerba sono inceppate"));

  if (Safety_Delay(1000)) return;
  GYRO_Heading_Locked = 0;

  // Backup
  SetPins_ToGoBackwards();
  Motor_Action_Go_Accel(Mower_Reverse_Delay);
  if (Safety_Check_MPU_Immediate()) return;

  Motor_Action_Stop_Motors();
  if (Safety_Delay(1000)) return;

  if (Perimeter_Wire_Enabled == 1) {
    Check_Wire_In_Out();

    if (Outside_Wire == 1) {
      for (int i = 0; i < 5; i++) {
        if (Safety_Check_MPU_Immediate()) return;
        Safety_Delay(10);
        ADCMan.run();
        UpdateWireSensor();
        Safety_Delay(10);
        ADCMan.run();
        UpdateWireSensor();
        Safety_Delay(10);
        PrintBoundaryWireStatus();
      }

      UpdateWireSensor();
      Check_Wire_In_Out();

      if (Outside_Wire == 1) {
        SetPins_ToGoBackwards();
        Motor_Action_Go_Accel(600);
        if (Safety_Check_MPU_Immediate()) return;

        Motor_Action_Stop_Motors();
        if (Safety_Delay(1000)) return;

        UpdateWireSensor();
        Check_Wire_In_Out();
      }
    }
  }

  // Rotazione
  if ((Loop_Cycle_Mowing % 2) == 0) {
    SetPins_ToTurnRight();
  } else {
    SetPins_ToTurnLeft();
  }

  Motor_Action_Go_Accel(random(Mower_Turn_Delay_Min, Mower_Turn_Delay_Max));
  if (Safety_Check_MPU_Immediate()) return;

  if (Pattern_Mow == 2) {
    Spiral_Mow++;
    if (Spiral_Mow > 3) Spiral_Mow = 1;
  }

  Motor_Action_Stop_Motors();
  if (Safety_Delay(1000)) return;

  Reset_After_Turn();
  if (Safety_Delay(500)) return;

  Wire_Check_Soft_Mode = false;
  Wire_Off = 0;
}

// Turn Around definisce come deve reagire il tagliaerba quando viene attivato un sensore sonar.
void Manouver_Turn_Around_Sonar() {
  Wire_Check_Soft_Mode = true;
  Wire_Off = 0;
  Motor_Action_Stop_Motors();

  if (Safety_Delay(500)) return;

  GYRO_Heading_Locked = 0;

  SetPins_ToGoBackwards();
  Motor_Action_Go_Accel(Mower_Reverse_Delay);
  if (Safety_Check_MPU_Immediate()) return;

  Motor_Action_Stop_Motors();
  if (Safety_Delay(1000)) return;

  if (distance2 < maxdistancesonar && distance3 < maxdistancesonar) {
    int scelta = random(0, 2);

    if (scelta == 0) {
      lcd.setCursor(0, 1);
      lcd.print("Rnd: DX -->   ");
      SetPins_ToTurnRight();
    } else {
      lcd.setCursor(0, 1);
      lcd.print("Rnd: <-- SX   ");
      SetPins_ToTurnLeft();
    }

    Motor_Action_Go_Accel(Mower_Turn_Delay_Min);
    if (Safety_Check_MPU_Immediate()) return;

    Motor_Action_Stop_Motors();
    if (Safety_Delay(1000)) return;
  }
  else if (distance2 < maxdistancesonar) {
    lcd.setCursor(0, 1);
    lcd.print("Gira a DX --> ");
    SetPins_ToTurnRight();

    Motor_Action_Go_Accel(Mower_Turn_Delay_Min);
    if (Safety_Check_MPU_Immediate()) return;

    Motor_Action_Stop_Motors();
    if (Safety_Delay(1000)) return;
  }
  else if (distance3 < maxdistancesonar) {
    lcd.setCursor(0, 1);
    lcd.print("<-- Gira a SX ");
    SetPins_ToTurnLeft();

    Motor_Action_Go_Accel(Mower_Turn_Delay_Min);
    if (Safety_Check_MPU_Immediate()) return;

    Motor_Action_Stop_Motors();
    Check_Sonar_Sensors();

    if (Safety_Delay(1000)) return;
  }

  Motor_Action_Stop_Motors();
  if (Safety_Delay(500)) return;

  if (Pattern_Mow == 2) {
    Spiral_Mow++;
    if (Spiral_Mow > 3) Spiral_Mow = 1;
  }

  Reset_After_Turn();
  if (Safety_Delay(500)) return;

  Wire_Check_Soft_Mode = false;
  Wire_Off = 0;
}




void Manouver_Manuel_Mode() {
  Mower_Docked          = 0;
  Mower_Parked          = 0;
  Mower_Running         = 0;
  Mower_Parked_Low_Batt = 0;
  Mower_Track_To_Exit   = 0;
  Mower_Track_To_Charge = 0;
  Mower_Error           = 0;
  Manuel_Mode           = 1;
  Loop_Cycle_Mowing     = 0;
  Motor_Action_Stop_Motors();
  Motor_Action_Stop_Spin_Blades();
  StopLidarMotor();                                       // Ferma il motore del LIDAR
  //if (WIFI_Enabled == 1) Get_WIFI_Commands();
  
}


void Manouver_Start_Mower() {
  bool Was_Docked = Mower_Docked;

  MPU_Tip_Hits          = 0;
  MPU_Tip_Error         = 0;
  MPU_Stop_Cause        = 0;
  MPU_Pitch_Filtered    = 0;
  MPU_Roll_Filtered     = 0;
  Last_MPU_Safety_Check = 0;

  GYRO_Heading_Locked   = 0;                                        // Disattiva correzione direzionale
  Mower_Docked          = 0;
  Mower_Parked          = 0;
  Mower_Running         = 1;
  Mower_Parked_Low_Batt = 0;
  Mower_Track_To_Charge = 0;
  Rain_Hit_Detected     = 0;
  Mower_Error           = 0;
  Loop_Cycle_Mowing     = 0;
  Manuel_Mode           = 0;
  Wire_Refind_Tries     = 0;
  Turn_On_Relay();
  if (Was_Docked == 1) Buzzer_Running();
    if (WIFI_Enabled == 1) Get_WIFI_Commands();
  // Dopo la rotazione
    Get_GYRO_Reading();                                             // Leggi heading attuale
    targetHeading = Gyro_Heading;                                   // Imposta la direzione attuale come nuovo target
    pid_integral        = 0;                                        // Reset integrale PID
    pid_lastError       = 0;                                        // Reset derivata
    lastTime = millis();                                            // Reset tempo per deltaTime
    Error_Buzzer_Played = false;
  }

void Manouver_Mower_Exit_Dock() {

  Buzzer_Running();

  Mower_Docked          = 0;
  Mower_Parked          = 0;
  Mower_Running         = 0;
  Mower_Parked_Low_Batt = 0;
  Rain_Hit_Detected     = 0;
  Mower_Error           = 0;
  Manuel_Mode           = 0;
  Tracking_Wire         = 0;  
  if (WIFI_Enabled == 1) Get_WIFI_Commands();
  }

void Manouver_Dock_The_Mower() {
  Mower_Docked          = 1;
  Mower_Parked          = 0;
  Mower_Running         = 0;
  Mower_Parked_Low_Batt = 0;
  Mower_Track_To_Exit   = 0;
  Mower_Track_To_Charge = 0;
  Mower_Error           = 0;
  Loop_Cycle_Mowing     = 0;
  Manuel_Mode           = 0;
  Motor_Action_Stop_Motors();
  Motor_Action_Stop_Spin_Blades();
  Turn_Off_Relay();
  Print_LCD_Info_Docked();
  Charge_Detected_MEGA = 0;
  if (WIFI_Enabled == 1) Get_WIFI_Commands();
  
  //Setup Alarms 
  Alarm_Timed_Mow_ON = 0;                                           // Turns off the 1 hr Alarm
 
}

// Il tagliaerba è una posizione parcheggiata e necessita di ricarica manuale
void Manouver_Park_The_Mower_Low_Batt() {
  
  Mower_Docked          = 0;
  Mower_Parked          = 0;
  Mower_Running         = 0;
  Mower_Parked_Low_Batt = 1;
  Mower_Track_To_Charge = 0;
  Mower_Error           = 0;
  Loop_Cycle_Mowing     = 0;
  Manuel_Mode           = 0;
  Motor_Action_Stop_Motors();
  Motor_Action_Stop_Spin_Blades();
  StopLidarMotor();                                       // Ferma il motore del LIDAR

}


// Il tagliaerba è in una posizione parcheggiata o in pausa pronto per il riavvio
void Manouver_Park_The_Mower() {

  // Se era in ricerca filo, annullo quella modalità
  if (Tracking_Wire == 1 || Mower_Track_To_Exit == 1 || Mower_Track_To_Charge == 1) {
    Serial.println(F("Annullamento ricerca filo o tracking in corso"));
    Tracking_Wire = 0;
    Mower_Track_To_Exit = 0;
    Mower_Track_To_Charge = 0;
  }

  Mower_Docked          = 0;
  Mower_Parked          = 1;
  Mower_Running         = 0;
  Mower_Parked_Low_Batt = 0;
  Mower_Error           = 0;
  Loop_Cycle_Mowing     = 0;
  Manuel_Mode           = 0;

  // Reset sicurezza MPU
  MPU_Tip_Hits          = 0;
  MPU_Tip_Error         = 0;
  MPU_Stop_Cause        = 0;
  MPU_Pitch_Filtered    = 0;
  MPU_Roll_Filtered     = 0;

  Error_Buzzer_Played   = false;

  Motor_Action_Stop_Motors();
  Motor_Action_Stop_Spin_Blades();
  Turn_Off_Relay();
  StopLidarMotor();  // Ferma il motore del LIDAR

  if (WIFI_Enabled == 1) Get_WIFI_Commands();

  Alarm_Timed_Mow_ON = 0; // Disattiva l’allarme 1h

  // Mostra stato sul display con riga superiore vuota
  lcd.clear();
  lcd.setCursor(0, 1);
  lcd.print("  Parcheggiato  ");
}


void Manouver_Hibernate_Mower() {

  Mower_Docked          = 0;
  Mower_Parked          = 1;                     // Prima era 0   03/08/2022                                
  Mower_Running         = 0;
  Mower_Parked_Low_Batt = 0;
  Mower_Track_To_Charge = 0;
  Tracking_Wire         = 0;
  Mower_Track_To_Exit   = 0;
  Mower_Error           = 0;                     // Prima era 1    03/08/2022
  Loop_Cycle_Mowing     = 0;
  Manuel_Mode           = 0;
  Motor_Action_Stop_Motors();
  Motor_Action_Stop_Spin_Blades();
  Turn_Off_Relay();
  StopLidarMotor();                                       // Ferma il motore del LIDAR
  }

// Il rasaerba viene inviato alla stazione di ricarica dopo il rilevamento di bassi voltaggi o l'inserimento di una chiave a membrana.
void Manouver_Go_To_Charging_Station() {
  Mower_Docked          = 0;
  Mower_Parked          = 0;
  Mower_Running         = 0;
  Mower_Parked_Low_Batt = 0;
  Mower_Track_To_Charge = 1;
  Tracking_Wire         = 1;
  Mower_Track_To_Exit   = 0;
  Mower_Error           = 0;
  Loop_Cycle_Mowing     = 0;
  Manuel_Mode           = 0;
  No_Wire_Found_Fwd     = 0;
  No_Wire_Found_Bck     = 0;

  Read_Serial1_Nano();
  Manage_Alarms();

  if (WIFI_Enabled == 1) Get_WIFI_Commands();
  if (Safety_Delay(5)) return;

  Motor_Action_Stop_Spin_Blades_Immediate();
  Motor_Action_Stop_Motors();

  if (Safety_Delay(2000)) return;

  Turn_On_Relay();

  if (Safety_Delay(500)) return;

  if (WIFI_Enabled == 1) Get_WIFI_Commands();

  if ((Compass_Activate == 1) && (Mower_Parked == 0)) {
    Compass_Turn_Mower_To_Home_Direction();
    if (Safety_Check_MPU_Immediate()) return;
  }

  if (WIFI_Enabled == 1) Get_WIFI_Commands();

  if (Mower_Parked == 0) {
    Manouver_Find_Wire_Track();
    if (Safety_Check_MPU_Immediate()) return;
  }

  if (WIFI_Enabled == 1) Get_WIFI_Commands();

  if ((Mower_Parked == 0) && (No_Wire_Found_Fwd == 0)) {
    Track_Perimeter_Wire_To_Dock();
    if (Safety_Check_MPU_Immediate()) return;
  }

  if (WIFI_Enabled == 1) Get_WIFI_Commands();

  if (No_Wire_Found_Fwd == 1) {
    Serial.println(F("Filo non trovato - parcheggio per sicurezza"));
    Manouver_Park_The_Mower();
    return;
  }
}

// Il rasaerba viene inviato alla stazione di ricarica dopo il rilevamento di bassi voltaggi o l'inserimento di una chiave a membrana se gira attorno ad un'aiuola.
void Manouver_Go_To_Charging_Station_2() {
  Mower_Docked          = 0;
  Mower_Parked          = 0;
  Mower_Running         = 0;
  Mower_Parked_Low_Batt = 0;
  Mower_Track_To_Charge = 1;
  Tracking_Wire         = 1;
  Mower_Track_To_Exit   = 0;
  Mower_Error           = 0;
  Loop_Cycle_Mowing     = 0;
  Manuel_Mode           = 0;
  No_Wire_Found_Fwd     = 0;
  No_Wire_Found_Bck     = 0;

  Read_Serial1_Nano();
  Manage_Alarms();

  if (WIFI_Enabled == 1) Get_WIFI_Commands();
  if (Safety_Delay(5)) return;

  Motor_Action_Stop_Spin_Blades_Immediate();
  Motor_Action_Stop_Motors();

  if (Safety_Delay(2000)) return;

  Turn_On_Relay();

  if (Safety_Delay(500)) return;

  if (WIFI_Enabled == 1) Get_WIFI_Commands();

  if (Mower_Parked == 0) {
    Manouver_Find_Wire_Track();
    if (Safety_Check_MPU_Immediate()) return;
  }

  if (WIFI_Enabled == 1) Get_WIFI_Commands();

  if ((Mower_Parked == 0) && (No_Wire_Found_Fwd == 0)) {
    Track_Perimeter_Wire_To_Dock();
    if (Safety_Check_MPU_Immediate()) return;
  }

  if (WIFI_Enabled == 1) Get_WIFI_Commands();

  if (No_Wire_Found_Fwd == 1) {
    Serial.println(F("Filo non trovato - parcheggio per sicurezza"));
    Manouver_Park_The_Mower();
    return;
  }
}

  
void Manouver_Exit_To_Zone_X() {
  // Zona 1 o Zona 2 e le iterazioni del filo sono impostate dai pulsanti
  // Questi valori vengono poi utilizzati nelle funzioni successive
  Turn_On_Relay();

  if (Safety_Delay(1000)) return;

  Manouver_Mower_Exit_Dock();

  Special_Exit_From_Docking_Station();

  if (Safety_Check_MPU_Immediate()) return;

  if (Perimeter_Wire_Enabled == 1) {
    Wire_Check_Soft_Mode = true;
    Wire_Off = 0;
    Mower_Track_To_Exit = 1;

    if (Safety_Delay(300)) return;
    TestforBoundaryWire();

    if (Safety_Delay(100)) return;
    TestforBoundaryWire();

    if (Wire_Detected == 0) {
      for (int i = 0; i < 3; i++) {
        if (Safety_Delay(200)) return;

        TestforBoundaryWire();

        if (Wire_Detected == 1) {
          break;
        }
      }
    }

    if (Wire_Detected == 1) {

      if (WIFI_Enabled == 1) Get_WIFI_Commands();

      Manouver_Find_Wire_Track_Exit();
      if (Safety_Check_MPU_Immediate()) return;

      if (WIFI_Enabled == 1) Get_WIFI_Commands();

      if (Mower_Parked == 0) {
        Track_Wire_From_Dock_to_Zone_X();
        if (Safety_Check_MPU_Immediate()) return;
      }

      if (WIFI_Enabled == 1) Get_WIFI_Commands();

      if (Mower_Parked == 0) {
        Special_Move_Into_Garden_Zone_X();
        if (Safety_Check_MPU_Immediate()) return;
      }

      if (WIFI_Enabled == 1) Get_WIFI_Commands();

      if (Mower_Parked == 0) {
        Manouver_Start_Mower();
      }

      if (WIFI_Enabled == 1) Get_WIFI_Commands();

      if (Mower_Parked == 1) {
        Manouver_Park_The_Mower();
      }
    }
    else {
      Serial.println("");
      Serial.println(F("Perimeter Wire non rilevato"));
      Manouver_Park_The_Mower();
    }

    Wire_Check_Soft_Mode = false;
    Wire_Off = 0;
  }

  if (Perimeter_Wire_Enabled == 0) {
    Serial.println("");
    Serial.println(F("Filo perimetrale disabilitato nelle impostazioni"));
    Manouver_Park_The_Mower();
  }
}



// Funzione per ritrovare il cavo se il rasaerba perde il cavo durante il taglio
// 3 al di fuori del filo attiva questa funzione. La funzione sonar e filo viene quindi utilizzata per ritrovare il filo.
void Manouver_Outside_Wire_ReFind_Function() {

  Motor_Action_Stop_Spin_Blades_Immediate();

  lcd.clear();
  lcd.print("Cercando il Filo");
  lcd.setCursor(0, 1);
  lcd.print("Filo di Nuovo...");

  ADCMan.run();
  UpdateWireSensor();

  if (Safety_Delay(40)) return;

  PrintBoundaryWireStatus();

  ADCMan.run();
  UpdateWireSensor();

  if (Safety_Delay(40)) return;

  PrintBoundaryWireStatus();

  while (inside == false) {

    if (Safety_Check_MPU_Immediate()) {
      Motor_Action_Stop_Motors();
      Motor_Action_Stop_Spin_Blades_Immediate();
      return;
    }

    ADCMan.run();
    UpdateWireSensor();
    PrintBoundaryWireStatus();

    if (Safety_Delay(500)) return;

    distance_blockage = PingSonarX(trigPin1, echoPin1, 1, 1, 1, 4, 0);

    if (Safety_Delay(500)) return;

    Serial.print(F("Distance measured from sonar :"));
    Serial.println(distance_blockage);

    if (distance_blockage > 400) {

      while ((inside == false) && (distance_blockage > 400)) {

        if (Safety_Check_MPU_Immediate()) {
          Motor_Action_Stop_Motors();
          Motor_Action_Stop_Spin_Blades_Immediate();
          return;
        }

        SetPins_ToGoForwards();
        Motor_Action_Go_Full_Speed();

        if (Safety_Delay(500)) return;

        ADCMan.run();
        UpdateWireSensor();
        PrintBoundaryWireStatus();

        distance_blockage = PingSonarX(trigPin1, echoPin1, 1, 1, 1, 4, 0);

        if (Safety_Delay(10)) return;

        Check_Wire_In_Out();
      }

      Motor_Action_Stop_Motors();

      ADCMan.run();
      UpdateWireSensor();
      PrintBoundaryWireStatus();
    }

    while (distance_blockage < 300) {

      if (Safety_Check_MPU_Immediate()) {
        Motor_Action_Stop_Motors();
        Motor_Action_Stop_Spin_Blades_Immediate();
        return;
      }

      SetPins_ToTurnLeft();

      if (Safety_Delay(200)) return;

      Motor_Action_Turn_Speed();

      if (Safety_Delay(100)) return;

      distance_blockage = PingSonarX(trigPin1, echoPin1, 1, 1, 1, 4, 0);

      if (Safety_Delay(10)) return;
    }

    Motor_Action_Stop_Motors();

    ADCMan.run();
    UpdateWireSensor();
    PrintBoundaryWireStatus();
  }

  Serial.println(F("Mower is now back inside the wire......?"));

  lcd.clear();
  lcd.print("Falciatura Ora");
  lcd.setCursor(0, 1);
  lcd.print("Dentro il Filo?");

  Outside_Wire_Count = 0;
}