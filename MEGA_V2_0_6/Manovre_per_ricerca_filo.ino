void Manouver_Find_Wire_Track() {

  Serial.println(F("Find Wire Track Function Activated"));
  lcd.clear();
  lcd.print("Ricerca Filo...  ");

  if (Safety_Delay(5)) return;

  Abort_Wire_Find = 0;
  No_Wire_Found_Fwd = 0;
  No_Wire_Found_Bck = 0;

  Mower_Running = 0;

  TestforBoundaryWire();

  Loop_Cycle_Mowing = 0;
  int cycle = 0;

  for (int i = 0; i <= 1; i++) {

    if (Safety_Check_MPU_Immediate()) return;

    if (Mower_Parked == 0) {

      if (WIFI_Enabled == 1) Get_WIFI_Commands();

      Serial.print(F("Position Try = "));
      Serial.println(i);

      ADCMan.run();
      UpdateWireSensor();

      if (Safety_Delay(20)) return;

      ADCMan.run();
      UpdateWireSensor();

      if (Safety_Delay(20)) return;

      Serial.println(F("before if loops start"));
      PrintBoundaryWireStatus();

      // Se il mower è fuori dal filo, torna indietro
      if ((inside == false) && (Abort_Wire_Find == 0)) {

        ADCMan.run();
        UpdateWireSensor();
        PrintBoundaryWireStatus();

        Motor_Action_Stop_Motors();

        if (Safety_Delay(2000)) return;

        SetPins_ToGoBackwards();

        if (Safety_Delay(100)) return;

        lcd.clear();
        lcd.print("Prova Indietro...");
        lcd.setCursor(0, 1);
        lcd.print("Ricerca filo");

        if (Safety_Delay(100)) return;

        cycle = 0;

        while ((inside != true) &&
               (Abort_Wire_Find == 0) &&
               (No_Wire_Found_Bck == 0)) {

          if (Safety_Check_MPU_Immediate()) return;

          Loop_Cycle_Mowing = 222;
          cycle++;

          Motor_Action_Max_Slow_Speed_2();

          for (int j = 0; j < 5; j++) {
            if (Safety_Check_MPU_Immediate()) return;

            ADCMan.run();
            UpdateWireSensor2();

            if (Safety_Delay(2)) return;
          }

          PrintBoundaryWireStatus();
          Serial.println("");

          if ((WIFI_Enabled == 1) && (Manuel_Mode == 0)) Get_WIFI_Commands();

          if (Mower_Parked == 1) {
            Serial.println("Abort Wire Find");
            Abort_Wire_Find = 1;
          }

          if (cycle > Max_Cycle_Wire_Find_Back) {
            No_Wire_Found_Bck = 1;
            Serial.println("Max Backward Cycles reached");
          }
        }

        Motor_Action_Stop_Motors();

        if (Safety_Delay(2000)) return;
      }

      // Se il mower è dentro al filo, avanza fino al bordo
      if ((inside == true) &&
          (Abort_Wire_Find == 0) &&
          (No_Wire_Found_Fwd == 0)) {

        ADCMan.run();
        UpdateWireSensor();

        Serial.println(F("CODE POSITION - MOTOR FORWARDS LOOP: If statements"));
        PrintBoundaryWireStatus();

        Motor_Action_Stop_Motors();

        if (Safety_Delay(500)) return;

        SetPins_ToGoForwards();
        Get_GYRO_Reading();
        // Reset blocco direzione gyro prima del tratto avanti
        GYRO_Heading_Locked = 0;
        pid_integral = 0;
        pid_lastError = 0;

        if (Safety_Delay(100)) return;

        lcd.clear();
        lcd.print("Prova Avanti...");
        lcd.setCursor(0, 1);
        lcd.print("Ricerca Filo");

        if (Safety_Delay(100)) return;

        cycle = 0;

        while ((inside != false) &&
               (No_Wire_Found_Fwd == 0) &&
               (Mower_Parked == 0)) {

          if (Safety_Check_MPU_Immediate()) return;

          Loop_Cycle_Mowing = 111;
          cycle++;

          lcd.setCursor(0, 1);
          lcd.print("Traccia -> Filo ");

          // Mantiene la direzione SOLO durante l'avanzamento di ricerca filo
          if ((GYRO_Enabled == 1) && (Compass_Heading_Hold_Enabled == 1)) {
            Controllo_PID_Gyro2(Gyro_Heading);
          }
          else {
            Motor_Action_Max_Slow_Speed();
          }

          for (int j = 0; j < 5; j++) {
            if (Safety_Check_MPU_Immediate()) return;

            ADCMan.run();
            UpdateWireSensor2();

            if (Safety_Delay(2)) return;
          }

          Check_Bumper();

          PrintBoundaryWireStatus();
          Serial.println("");

          if ((WIFI_Enabled == 1) && (Manuel_Mode == 0)) Get_WIFI_Commands();

          if (Mower_Parked == 1) {
            Serial.println("Abort Wire Find");
            Abort_Wire_Find = 1;
          }

          if (Bumper == true) {
            Motor_Action_Stop_Motors();

            SetPins_ToGoBackwards();
            Motor_Action_Go_Accel(Mower_Reverse_Delay);

            if (Safety_Check_MPU_Immediate()) return;

            Motor_Action_Stop_Motors();

            Compass_Turn_Mower_To_Home_Direction();

            Bumper = false;

            if (Safety_Delay(2000)) return;

            cycle = Max_Cycle_Wire_Find;
          }

          if (cycle > Max_Cycle_Wire_Find) {
            No_Wire_Found_Fwd = 1;
            Serial.println("Max Forward Cycles reached");
          }
        }

        Motor_Action_Stop_Motors();
        
        // Sblocca la direzione dopo il tratto avanti
        GYRO_Heading_Locked = 0;
        pid_integral = 0;
        pid_lastError = 0;

        if (Safety_Delay(2000)) return;
      }

      Motor_Action_Stop_Motors();

      if (Safety_Delay(100)) return;
    }
  }

  // Imposta i pin per tracciare verso la base
  if ((Mower_Track_To_Charge == 1) && (Mower_Parked == 0)) {

    if (Safety_Check_MPU_Immediate()) return;

    lcd.setCursor(0, 1);
    lcd.print("Traccia -> Filo ");

    if (Safety_Delay(500)) return;

    if (CW_Tracking_To_Charge == 1) {
      SetPins_ToTurnRight();
      Serial.println(F("CW Tracking to Charger"));
    }

    if (CCW_Tracking_To_Charge == 1) {
      SetPins_ToTurnLeft();
      Serial.println(F("CCW Tracking to Charger"));
    }
  }

  // Imposta i pin per tracciare uscita base
  if ((Mower_Track_To_Exit == 1) && (Mower_Parked == 0)) {

    if (Safety_Check_MPU_Immediate()) return;

    lcd.setCursor(0, 1);
    lcd.print("Traccia-> Uscita");

    if (Safety_Delay(500)) return;

    if (CW_Tracking_To_Start == 1) {
      SetPins_ToTurnRight();
      Serial.println(F("CW Tracking to Exit"));
    }

    if (CCW_Tracking_To_Start == 1) {
      SetPins_ToTurnLeft();
      Serial.println(F("CCW Tracking to Exit"));
    }
  }

  if (Safety_Delay(20)) return;

  ADCMan.run();
  UpdateWireSensor();

  ADCMan.run();
  PrintBoundaryWireStatus();

  if (Safety_Delay(1000)) return;

  int Spin_Attempts = 0;
  int WIFI_Check_Up = 0;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" Gira sul Filo  ");

  while ((inside == false) &&
         (Abort_Wire_Find == 0) &&
         (No_Wire_Found_Fwd == 0) &&
         (Mower_Parked == 0) &&
         (Spin_Attempts < Max_Spin_Attempts)) {

    if (Safety_Check_MPU_Immediate()) return;

    while ((inside != true) &&
           (Spin_Attempts < Max_Spin_Attempts)) {

      if (Safety_Check_MPU_Immediate()) return;

      Serial.print(F("Spin Attempts"));
      Serial.print(Spin_Attempts);

      lcd.setCursor(0, 1);
      lcd.print(Spin_Attempts);

      Motor_Action_Max_Slow_Speed_2();

      for (int j = 0; j < 5; j++) {
        if (Safety_Check_MPU_Immediate()) return;

        ADCMan.run();
        UpdateWireSensor2();

        if (Safety_Delay(2)) return;
      }

      PrintBoundaryWireStatus();

      Spin_Attempts++;
      WIFI_Check_Up++;

      if (WIFI_Check_Up == 20) {
        if ((WIFI_Enabled == 1) && (Manuel_Mode == 0)) Get_WIFI_Commands();
        WIFI_Check_Up = 0;
      }
    }

    Motor_Action_Stop_Motors();

    if (Safety_Delay(2000)) return;

    // Se è ancora fuori, arretra leggermente
    if ((inside == false) && (Abort_Wire_Find == 0)) {

      ADCMan.run();
      UpdateWireSensor();
      PrintBoundaryWireStatus();

      Motor_Action_Stop_Motors();

      if (Safety_Delay(500)) return;

      SetPins_ToGoBackwards();

      if (Safety_Delay(100)) return;

      lcd.clear();
      lcd.print("Va Indietro...");

      if (Safety_Delay(100)) return;

      Motor_Action_Max_Slow_Speed_2();

      if (Safety_Delay(200)) return;

      Motor_Action_Stop_Motors();

      if (Safety_Delay(2000)) return;
    }
  }

  Motor_Action_Stop_Motors();

  if ((Abort_Wire_Find == 0) && (Spin_Attempts < Max_Spin_Attempts)) {

    Serial.println(F("Track Wire Function Complete - ON WIRE??"));

    lcd.clear();
    lcd.print("Filo Trovato....");

    if (Safety_Delay(2000)) return;

    SetPins_ToGoForwards();

    if (Safety_Delay(100)) return;

    lcd.clear();
    lcd.setCursor(0, 1);
    lcd.print("Traccia -> Filo ");
    lcd.clear();
  }

  if ((Abort_Wire_Find == 1) || (Spin_Attempts >= Max_Spin_Attempts)) {

    Serial.println("Wire Find Aborted");

    lcd.clear();
    lcd.print("Trova Filo ABORT");

    if (Safety_Delay(1000)) return;

    Abort_Wire_Find = 0;

    SetPins_ToGoForwards();

    if (Safety_Check_MPU_Immediate()) return;

    Manouver_Park_The_Mower();
  }

  if (No_Wire_Found_Fwd == 1) {
    Serial.println(F("Re-starting wire find"));
    Wire_Find_Retry_Count++;

    if (Wire_Find_Retry_Count <= Max_Wire_Find_Retry) {
      Serial.print(F("Wire Find Retry Count: "));
      Serial.println(Wire_Find_Retry_Count);

      No_Wire_Found_Fwd = 0;
      No_Wire_Found_Bck = 0;
      Abort_Wire_Find = 0;

      GYRO_Heading_Locked = 0;
      pid_integral = 0;
      pid_lastError = 0;

      Motor_Action_Stop_Motors();

      if (Safety_Delay(1000)) return;
        Manouver_Find_Wire_Track();
        return;
     }

    Serial.println(F("Wire Find Retry Limit Reached"));
    Wire_Find_Retry_Count = 0;
    lcd.clear();
    lcd.print("Filo non trovato");

    if (Safety_Delay(1000)) return;
    Manouver_Park_The_Mower();
    return;
  }
}
