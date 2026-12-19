// Dopo aver tracciato il cavo il codice per portare il tagliaerba in una posizione ragionevole lontano dal cavo
// Questa parte del codice dovrebbe essere modificata per adattarsi alle esigenze del tuo giardino
void Special_Move_Into_Garden_Zone_X() {
    Serial.println(F("start mower code here"));
    Motor_Action_Stop_Motors();                                     // Stop the wheel motors
    delay(1500);
    GYRO_Heading_Locked = 0;                                        // Disattiva correzione direzionale
    if (CCW_Tracking_To_Start == 1) SetPins_ToTurnLeft();           // Gira a SX
    if (CW_Tracking_To_Start == 1) SetPins_ToTurnRight();           // Gira a DX
    Motor_Action_Go_Accel(1600);                                    // Tempo di rotazione (Regolare in modo che ruoti di 90° rispetto il cavo)
    Motor_Action_Stop_Motors();                                     // Ferma i motori
    delay(1000);
    Loop_Cycle_Mowing = 0;                                          // Rest Cicli Loop
    // Dopo la rotazione
    Get_GYRO_Reading();                                             // Leggi heading attuale
    targetHeading = Gyro_Heading;                                   // Imposta la direzione attuale come nuovo target
    pid_integral = 0;                                               // Reset integrale PID
    pid_lastError = 0;                                              // Reset derivata
    lastTime = millis();                                            // Reset tempo per deltaTime
    Compass_Heading_Locked = 0;
    delay(1000);
    }

// Adattare il tempo di retromarcia e quello di rotazione in modo che il robot si pozizioni perpendicolare al filo
void Special_Exit_From_Docking_Station() {
    lcd.clear();
    lcd.print(F("Uscita Garage"));
    delay(1500);
    SetPins_ToGoBackwards();                                        // Prepara i pin dei motori per andare all'indietro
    Serial.print(F("Left Wheel PWM:"));
    Serial.print(PWM_Slow_Speed_LH);
    Serial.print("|");
    Serial.print(F("Right Wheel PWM:"));
    Serial.println(PWM_Slow_Speed_RH);
    Motor_Action_Go_Accel(Mower_Reverse_Base);                     // Tempo di uscita dalla base   
    Motor_Action_Stop_Motors();                                    // Stop
    delay(1000);                                                   // Tempo di sosta
   
    if (CCW_Tracking_To_Start == 1) {                              // Uscita dal Garage in senso Antiorario
        Motor_Action_Stop_Motors();                                // Stop
        SetPins_ToTurnLeft();                                      // Prepara i motori a girare a Sinistra
        Motor_Action_Go_Accel(1200);                               // Gira le ruote
        Motor_Action_Stop_Motors();                                // Stop
        }

    if (CW_Tracking_To_Start == 1) {                               // Uscita dal Garage in senso Orario
        Motor_Action_Stop_Motors();                                // Stop
        SetPins_ToTurnRight();                                     // Prepara i motori a girare a Destra
        Motor_Action_Go_Accel(1200);                               // Gira le ruote
        Motor_Action_Stop_Motors();                                // Stop
        }

    delay(1000);
    SetPins_ToGoBackwards();                                       // Prepara i pin dei motori per andare all'indietro
    Motor_Action_Go_Accel(6800);                                   // Indietreggiamento perposizionarsi dentro il perimetro
    Motor_Action_Stop_Motors();                                    // Stop
    
    lcd.clear();                                                    // Pulisci LCD display
    lcd.print("Garage Libero");                                     // Scrivi sul LCD display      
    lcd.clear();

   //if (Wire_Detected == 0){                                         // Se il filo è spento considera il Tagliaerba nella base e non lo fa ucire
   // Mower_Parked = 1;
   // }
    Motor_Action_Stop_Motors();                                     // Stop
    delay(1000);                                                    // Tempo di sosta
}

// Avvia un algoritmo per ritrovare il filo dopo averlo perso nel tracciamento
void Specials_Find_Wire_Track() {

  Serial.println("");
  Serial.println(F("Lost Mower - find wire Track"));

  lcd.clear();
  lcd.print("Ricerca filo... ");

  // Stop immediato: questa è una funzione di recupero/sicurezza
  Motor_Action_Stop_Spin_Blades_Immediate();

  if (Safety_Delay(5)) return;

  Abort_Wire_Find = 0;

  for (int i = 0; i <= 1; i++) {

    if (Safety_Check_MPU_Immediate()) return;

    if (WIFI_Enabled == 1) Get_WIFI_Commands();

    Serial.print(F("Position Try = "));
    Serial.println(i);

    ADCMan.run();
    UpdateWireSensor();
    UpdateWireSensorRight();

    if (Safety_Delay(40)) return;

    ADCMan.run();
    UpdateWireSensor();
    UpdateWireSensorRight();

    if (Safety_Delay(40)) return;

    PrintBoundaryWireStatus();

    Wire_Find_Attempt = 0;

    // Se il tagliaerba è fuori dal filo, arretra per ritrovarlo
    if (inside == false) {

      Serial.println(F("Reversing to find the wire"));

      ADCMan.run();
      UpdateWireSensor();
      UpdateWireSensorRight();

      PrintBoundaryWireStatus();

      Motor_Action_Stop_Motors();

      Loop_Cycle_Mowing = 0;

      if ((WIFI_Enabled == 1) && (Manuel_Mode == 0)) {
        Get_WIFI_Commands();
      }

      if (Safety_Delay(2000)) return;

      SetPins_ToGoBackwards();

      if (Safety_Delay(100)) return;

      lcd.clear();
      lcd.print("Prova indietro...");
      lcd.setCursor(0, 1);
      lcd.print("Ricerca Filo");

      if (Safety_Delay(100)) return;

      // Finché il robot è fuori dal filo
      while ((inside != true) && (Wire_Find_Attempt < 100)) {

        if (Safety_Check_MPU_Immediate()) {
          Motor_Action_Stop_Motors();
          Motor_Action_Stop_Spin_Blades_Immediate();
          return;
        }

        Motor_Action_Max_Slow_Speed_3();

        // Lettura intensiva sensori filo
        for (int j = 0; j < 5; j++) {

          if (Safety_Check_MPU_Immediate()) {
            Motor_Action_Stop_Motors();
            Motor_Action_Stop_Spin_Blades_Immediate();
            return;
          }

          ADCMan.run();

          UpdateWireSensor2();
          UpdateWireSensorRight2();

          if (Safety_Delay(2)) return;
        }

        PrintBoundaryWireStatus();

        Serial.println("");

        if (WIFI_Enabled == 1) {
          Get_WIFI_Commands();
        }

        Wire_Find_Attempt++;

        Serial.print(F("No Wire Count Backwards:"));
        Serial.print(Wire_Find_Attempt);
        Serial.print(F("|"));
      }
    }

    Motor_Action_Stop_Motors();

    if (Safety_Delay(1000)) return;
  }
}
