void Manouver_Find_Wire_Track_Exit() {

  Wire_Check_Soft_Mode = true;
  Wire_Off = 0;

  Serial.println(F("Find Wire Track Exit Function Activated"));
  lcd.clear();
  lcd.print("Ricerca Filo...");

  if (Safety_Delay(5)) goto safety_exit;

  Abort_Wire_Find = 0;
  No_Wire_Found_Fwd = 0;
  No_Wire_Found_Bck = 0;

  Mower_Running = 0;

  TestforBoundaryWire();

  Loop_Cycle_Mowing = 0;
  int cycle = 0;

  for (int i = 0; i <= 1; i++) {

    if (Safety_Check_MPU_Immediate()) goto safety_exit;

    if (Mower_Parked == 0) {

      if (WIFI_Enabled == 1) Get_WIFI_Commands();

      Serial.print(F("Position Try = "));
      Serial.println(i);

      ADCMan.run();
      UpdateWireSensor();

      if (Safety_Delay(20)) goto safety_exit;

      ADCMan.run();
      UpdateWireSensor();

      if (Safety_Delay(20)) goto safety_exit;

      Serial.println(F("before if loops start"));
      PrintBoundaryWireStatus();

      // Se il mower è fuori dal filo, torna indietro
      if ((inside == false) && (Abort_Wire_Find == 0)) {

        ADCMan.run();
        UpdateWireSensor();
        PrintBoundaryWireStatus();

        Motor_Action_Stop_Motors();

        if (Safety_Delay(2000)) goto safety_exit;

        SetPins_ToGoBackwards();

        if (Safety_Delay(100)) goto safety_exit;

        lcd.clear();
        lcd.print("Prova Indietro...");
        lcd.setCursor(0, 1);
        lcd.print("Ricerca filo");

        if (Safety_Delay(100)) goto safety_exit;

        cycle = 0;

        while ((inside != true) &&
               (Abort_Wire_Find == 0) &&
               (No_Wire_Found_Bck == 0)) {

          if (Safety_Check_MPU_Immediate()) goto safety_exit;

          Loop_Cycle_Mowing = 222;
          cycle++;

          Motor_Action_Max_Slow_Speed_2();

          for (int j = 0; j < 5; j++) {
            if (Safety_Check_MPU_Immediate()) goto safety_exit;

            ADCMan.run();
            UpdateWireSensor2();

            if (Safety_Delay(2)) goto safety_exit;
          }

          PrintBoundaryWireStatus();
          Serial.println("");

          if ((WIFI_Enabled == 1) && (Manuel_Mode == 0)) Get_WIFI_Commands();

          if (Mower_Parked == 1) {
            Serial.println(F("Abort Wire Find"));
            Abort_Wire_Find = 1;
          }

          if (cycle > Max_Cycle_Wire_Find_Back) {
            No_Wire_Found_Bck = 1;
            Serial.println(F("Max Backward Cycles reached"));
          }
        }

        Motor_Action_Stop_Motors();

        if (Safety_Delay(2000)) goto safety_exit;
      }

      // Se il mower è dentro al filo, avanza fino al bordo
      if ((inside == true) &&
          (Abort_Wire_Find == 0) &&
          (No_Wire_Found_Fwd == 0)) {

        ADCMan.run();
        UpdateWireSensor();

        Serial.println(F("CODE POSITION - MOTOR FORWARDS LOOP"));
        PrintBoundaryWireStatus();

        Motor_Action_Stop_Motors();

        if (Safety_Delay(500)) goto safety_exit;

        SetPins_ToGoForwards();
        Get_GYRO_Reading();
        // Reset direzione gyro prima del tratto avanti
        GYRO_Heading_Locked = 0;
        pid_integral = 0;
        pid_lastError = 0;

        if (Safety_Delay(100)) goto safety_exit;

        lcd.clear();
        lcd.print("Prova Avanti...");
        lcd.setCursor(0, 1);
        lcd.print("Ricerca Filo");

        if (Safety_Delay(100)) goto safety_exit;

        cycle = 0;

        while ((inside != false) &&
               (No_Wire_Found_Fwd == 0) &&
               (Mower_Parked == 0)) {

          if (Safety_Check_MPU_Immediate()) goto safety_exit;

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
            if (Safety_Check_MPU_Immediate()) goto safety_exit;

            ADCMan.run();
            UpdateWireSensor2();

            if (Safety_Delay(2)) goto safety_exit;
          }

          Check_Bumper();

          PrintBoundaryWireStatus();
          Serial.println("");

          if ((WIFI_Enabled == 1) && (Manuel_Mode == 0)) Get_WIFI_Commands();

          if (Mower_Parked == 1) {
            Serial.println(F("Abort Wire Find"));
            Abort_Wire_Find = 1;
          }

          if (Bumper == true) {
            Motor_Action_Stop_Motors();

            SetPins_ToGoBackwards();
            Motor_Action_Go_Accel(Mower_Reverse_Delay);

            if (Safety_Check_MPU_Immediate()) goto safety_exit;

            Motor_Action_Stop_Motors();

            Bumper = false;

            if (Safety_Delay(2000)) goto safety_exit;

            cycle = Max_Cycle_Wire_Find;
          }

          if (cycle > Max_Cycle_Wire_Find) {
            No_Wire_Found_Fwd = 1;
            Serial.println(F("Max Forward Cycles reached"));
          }
        }

        Motor_Action_Stop_Motors();
        
        // Sblocca la direzione dopo il tratto avanti
        GYRO_Heading_Locked = 0;
        pid_integral = 0;
        pid_lastError = 0;

        if (Safety_Delay(2000)) goto safety_exit;
      }

      Motor_Action_Stop_Motors();

      if (Safety_Delay(100)) goto safety_exit;
    }
  }

  // Imposta i pin per tracciare uscita base
  if ((Mower_Track_To_Exit == 1) && (Mower_Parked == 0)) {

    if (Safety_Check_MPU_Immediate()) goto safety_exit;

    lcd.setCursor(0, 1);
    lcd.print("Traccia-> Uscita");

    if (Safety_Delay(500)) goto safety_exit;

    if (CW_Tracking_To_Start == 1) {
      SetPins_ToTurnRight();
      Serial.println(F("CW Tracking to Exit"));
    }

    if (CCW_Tracking_To_Start == 1) {
      SetPins_ToTurnLeft();
      Serial.println(F("CCW Tracking to Exit"));
    }
  }

  if (Safety_Delay(20)) goto safety_exit;

  ADCMan.run();
  UpdateWireSensor();

  ADCMan.run();
  PrintBoundaryWireStatus();

  if (Safety_Delay(1000)) goto safety_exit;

  int Spin_Attempts_Exit = 0;
  int WIFI_Check_Up = 0;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" Gira sul Filo  ");

  while ((inside == false) &&
         (Abort_Wire_Find == 0) &&
         (No_Wire_Found_Fwd == 0) &&
         (Mower_Parked == 0) &&
         (Spin_Attempts_Exit < Max_Spin_Attempts_Exit)) {

    if (Safety_Check_MPU_Immediate()) goto safety_exit;

    while ((inside != true) &&
           (Spin_Attempts_Exit < Max_Spin_Attempts_Exit)) {

      if (Safety_Check_MPU_Immediate()) goto safety_exit;

      Serial.print(F("Spin Attempts_Exit "));
      Serial.println(Spin_Attempts_Exit);

      lcd.setCursor(0, 1);
      lcd.print(Spin_Attempts_Exit);

      Motor_Action_Max_Slow_Speed_3();

      for (int j = 0; j < 5; j++) {
        if (Safety_Check_MPU_Immediate()) goto safety_exit;

        ADCMan.run();
        UpdateWireSensor2();

        if (Safety_Delay(2)) goto safety_exit;
      }

      PrintBoundaryWireStatus();

      Spin_Attempts_Exit++;
      WIFI_Check_Up++;

      if (WIFI_Check_Up >= 20) {
        if ((WIFI_Enabled == 1) && (Manuel_Mode == 0)) Get_WIFI_Commands();
        WIFI_Check_Up = 0;
      }
    }

    Motor_Action_Stop_Motors();

    if (Safety_Delay(2000)) goto safety_exit;
  }

  Motor_Action_Stop_Motors();

  if ((Abort_Wire_Find == 0) &&
      (Spin_Attempts_Exit < Max_Spin_Attempts_Exit)) {

    Serial.println(F("Track Wire Exit Complete - ON WIRE??"));

    lcd.clear();
    lcd.print("Filo Trovato....");

    if (Safety_Delay(2000)) goto safety_exit;

    SetPins_ToGoForwards();

    if (Safety_Delay(100)) goto safety_exit;

    lcd.clear();
    lcd.setCursor(0, 1);
    lcd.print("Traccia -> Filo ");
    lcd.clear();
  }

  if (No_Wire_Found_Fwd == 1) {
    Serial.println(F("Re-starting wire find"));
    SetPins_ToGoForwards();
  }

safety_exit:

  Motor_Action_Stop_Motors();
  
  // Reset sicurezza gyro
  GYRO_Heading_Locked = 0;
  pid_integral = 0;
  pid_lastError = 0;

  if (Mower_Error == 1) {
    Motor_Action_Stop_Motors();
    Motor_Action_Stop_Spin_Blades_Immediate();
    Turn_Off_Relay();
  }

  Wire_Check_Soft_Mode = false;
  Wire_Off = 0;
}
