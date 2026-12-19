//  Stampa una visualizzazione del tracciamento del filo nel monitor seriale
void PrintWirePosition() {
  int PrintMAG_Now = MAG_Now / Scale;
  int PrintInMax  = InMax  / Scale;
  int PrintInMid  = InMid  / Scale;
  int PrintInMin  = InMin  / Scale;
  int PrintOutMin = OutMin / Scale;
  int PrintOutMid = OutMid / Scale;
  int PrintOutMax = OutMax / Scale;

  for (int i = PrintInMax; i <= PrintOutMax; i++) {
    if (i == PrintInMax)  Serial.print(F("|"));
    if (i == PrintInMid)  Serial.print(F("|"));
    if (i == PrintInMin)  Serial.print(F("|"));
    if (i == PrintOutMin) Serial.print(F("|"));
    if (i == PrintOutMid) Serial.print(F("|"));
    if (i == PrintOutMax) Serial.print(F("|"));
    if (i == PrintMAG_Now) Serial.print(F("X"));
    if (i == 0) Serial.print(F("0"));
    else Serial.print(F("."));
  }

  Serial.print(F("|MAG_Now:"));
  Serial.print(MAG_Now);
  Serial.print(F("|"));
}


// Funzione per seguire il filo per un periodo di tempo specifico
void Track_Wire_From_Dock_to_Zone_X() {

  if (Safety_Delay(100)) return;

  ADCMan.run();

  lcd.setCursor(0, 0);
  lcd.print("Uscita Garage x");
  lcd.setCursor(2, 1);

  if (Exit_Zone == 1) lcd.print(" Zona1");
  if (Exit_Zone == 2) lcd.print(" Zona2");
  if (Exit_Zone == 3) lcd.print(" Zona3");

  if (Safety_Delay(1000)) return;

  if (Blade_Override == 1) {
    Motor_Action_Spin_Blades();
    if (Safety_Check_MPU_Immediate()) return;
  }

  Tracking_Turn_Right = 0;
  Tracking_Turn_Left  = 0;

  Serial.print(F("P = "));
  Serial.print(P);
  Serial.print(F(" / D = "));
  Serial.print(D);
  Serial.println(F(""));

  Tracking_Wire = 1;
  Mower_Running = 0;

  MAG_Now   = 0;
  MAG_Start = 0;
  MAG_Error = 0;
  MAG_Goal  = 0;

  int Dock_Cycles = 0;

  if (Safety_Delay(500)) return;

  if (WIFI_Enabled == 1) Get_WIFI_Commands();

  if (Safety_Delay(5)) return;

  lcd.setCursor(10, 1);
  lcd.print("0");

  for (I = 0; I < Track_Wire_Itterations; I++) {

    if (Safety_Check_MPU_Immediate()) {
      Motor_Action_Stop_Motors();
      Motor_Action_Stop_Spin_Blades_Immediate();
      Tracking_Wire = 0;
      Loop_Cycle_Mowing = 0;
      return;
    }

    if (Mower_Parked == 0) {

      if (Safety_Delay(5)) return;

      ADCMan.run();

      int magL = perimeter.getMagnitude(0);
      int magR = perimeter.getMagnitude(1);

      if (magL > 100)  magL = 100;
      if (magL < -100) magL = -100;
      if (magR > 100)  magR = 100;
      if (magR < -100) magR = -100;

      MAG_Now   = (magL + magR) / 2;
      MAG_Error = (magL - magR);

      UpdateWireSensor();
      UpdateWireSensorRight();

      bool bothOut = (!inside && !insideR);
      bool bothIn  = ( inside &&  insideR);

      if (Safety_Delay(5)) return;

      PrintWirePosition();

      // =======================
      // CCW verso zona uscita
      // =======================
      if (CCW_Tracking_To_Start == 1) {

        if (MAG_Error > MAG_Error_Deadband) {

          PWM_Left  = PWM_TrackSpeed_RH;
          PWM_Right = PWM_TrackSpeed_RH - (MAG_Error * P);

          if (PWM_Right > PWM_TrackSpeed_RH) PWM_Right = PWM_TrackSpeed_RH;

          if (PWM_Right >= 0) {
            SetPins_ToGoForwards();
            lcd.setCursor(15, 1);
            lcd.print(" ");
          }

          if (Boost_Turn == 1) {
            if ((PWM_Right < Min_Track_PWM) || bothIn) {
              Serial.print(F("XX"));
              SetPins_ToTurnRight();
              Motor_Action_Go_Track_Speed();

              if (Safety_Delay(Hard_Track_Turn_Delay)) return;

              SetPins_ToGoForwards();
            }
          }

          if (PWM_Right < 0) {
            PWM_Right = (-1 * PWM_Right) + 20;
            if (PWM_Right > PWM_TrackSpeed_RH) PWM_Right = PWM_TrackSpeed_RH;
            if (PWM_Right >= 0) SetPins_ToTurnRight();

            if (Safety_Delay(5)) return;

            lcd.setCursor(15, 1);
            lcd.print(">");
          }

          Motor_Action_Dynamic_PWM_Steering();

          Serial.print(F(" Turn Right "));

          Tracking_Turn_Left = 0;
          Tracking_Turn_Right++;

          if (Tracking_Turn_Right > Max_Tracking_Turn_Right) {
            Motor_Action_Stop_Motors();

            lcd.clear();
            lcd.print("Ruota DX");
            lcd.setCursor(0, 1);
            lcd.print("Tracking_Turn_Right");

            if (Safety_Delay(1180)) return;

            lcd.clear();

            Tracking_Restart_Blocked_Path();
            if (Safety_Check_MPU_Immediate()) return;
          }
        }

        else if (MAG_Error < -MAG_Error_Deadband) {

          PWM_Right = PWM_TrackSpeed_LH;
          PWM_Left  = PWM_TrackSpeed_LH + (MAG_Error * P);

          if (PWM_Left > PWM_TrackSpeed_LH) PWM_Left = PWM_TrackSpeed_LH;

          if (PWM_Left >= 0) {
            SetPins_ToGoForwards();
            lcd.setCursor(0, 1);
            lcd.print(" ");
          }

          if (Boost_Turn == 1) {
            if ((PWM_Left < Min_Track_PWM) || bothOut) {
              Serial.print(F("XX"));
              SetPins_ToTurnLeft();
              Motor_Action_Go_Track_Speed();

              if (Safety_Delay(Hard_Track_Turn_Delay)) return;

              SetPins_ToGoForwards();
            }
          }

          if (PWM_Left < 0) {
            PWM_Left = (-1 * PWM_Left) + 20;
            if (PWM_Left > PWM_TrackSpeed_LH) PWM_Left = PWM_TrackSpeed_LH;

            SetPins_ToTurnLeft();

            if (Safety_Delay(5)) return;

            lcd.setCursor(0, 1);
            lcd.print("<");
          }

          Motor_Action_Dynamic_PWM_Steering();

          Serial.print(F(" Turn Left "));

          Tracking_Turn_Right = 0;
          Tracking_Turn_Left++;

          if (Tracking_Turn_Left > Max_Tracking_Turn_Left) {
            Motor_Action_Stop_Motors();

            lcd.clear();
            lcd.print("Ruota SX");
            lcd.setCursor(0, 1);
            lcd.print("Tracking_Turn_Left");

            if (Safety_Delay(1180)) return;

            lcd.clear();

            Tracking_Restart_Blocked_Path();
            if (Safety_Check_MPU_Immediate()) return;
          }
        }

        else {
          PWM_Left  = PWM_TrackSpeed_LH;
          PWM_Right = PWM_TrackSpeed_RH;

          SetPins_ToGoForwards();
          Motor_Action_Dynamic_PWM_Steering();

          Serial.print(F(" Straight "));

          Tracking_Turn_Right = 0;
          Tracking_Turn_Left  = 0;
        }

        Serial.print(F(" : MAG_Error="));
        Serial.println(MAG_Error);

        Dock_Cycles++;
        Loop_Cycle_Mowing = I;

        if (Dock_Cycles > 10) {
          Tracking_Wire = Tracking_Wire + 1;
          if (Tracking_Wire > 1) Tracking_Wire = 0;

          if (WIFI_Enabled == 1) Get_WIFI_Commands();

          Dock_Cycles = 0;
        }

        lcd.setCursor(10, 1);
        lcd.print(I);

        Check_Bumper();

        if ((Bump_Frnt_LH == true) || (Bump_Frnt_RH == true)) {
          Motor_Action_Stop_Motors();

          if (Safety_Check_MPU_Immediate()) return;

          Compass_Turn_Mower_To_Home_Direction();

          if (Safety_Check_MPU_Immediate()) return;

          Manouver_Find_Wire_Track();

          if (Safety_Check_MPU_Immediate()) return;
        }
      }

      // =======================
      // CW verso zona uscita
      // =======================
      if (CW_Tracking_To_Start == 1) {

        if (MAG_Error > MAG_Error_Deadband) {

          PWM_Left  = PWM_TrackSpeed_RH;
          PWM_Right = PWM_TrackSpeed_RH - (MAG_Error * P);

          if (PWM_Right > PWM_TrackSpeed_RH) PWM_Right = PWM_TrackSpeed_RH;

          if (PWM_Right >= 0) {
            SetPins_ToGoForwards();
            lcd.setCursor(15, 0);
            lcd.print(" ");
          }

          if (Boost_Turn == 1) {
            if ((PWM_Right < Min_Track_PWM) || bothOut) {
              Serial.print(F("XX"));
              SetPins_ToTurnRight();
              Motor_Action_Go_Track_Speed();

              if (Safety_Delay(Hard_Track_Turn_Delay)) return;

              SetPins_ToGoForwards();
            }
          }

          if (PWM_Right < 0) {
            PWM_Right = (-1 * PWM_Right) + 20;
            if (PWM_Right > PWM_TrackSpeed_RH) PWM_Right = PWM_TrackSpeed_RH;
            if (PWM_Right >= 0) SetPins_ToTurnRight();

            lcd.setCursor(15, 0);
            lcd.print("*");
          }

          Motor_Action_Dynamic_PWM_Steering();

          Serial.print(F(" Turn Right "));

          Tracking_Turn_Left = 0;
          Tracking_Turn_Right++;

          if (Tracking_Turn_Right > Max_Tracking_Turn_Right) {
            Motor_Action_Stop_Motors();
            Tracking_Restart_Blocked_Path();
            if (Safety_Check_MPU_Immediate()) return;
          }
        }

        else if (MAG_Error < -MAG_Error_Deadband) {

          PWM_Right = PWM_TrackSpeed_LH;
          PWM_Left  = PWM_TrackSpeed_LH + (MAG_Error * P);

          if (PWM_Left > PWM_TrackSpeed_LH) PWM_Left = PWM_TrackSpeed_LH;

          if (PWM_Left >= 0) {
            SetPins_ToGoForwards();
            lcd.setCursor(15, 0);
            lcd.print(" ");
          }

          if (Boost_Turn == 1) {
            if ((PWM_Left < Min_Track_PWM) || bothIn) {
              Serial.print(F("XX"));
              SetPins_ToTurnLeft();
              Motor_Action_Go_Track_Speed();

              if (Safety_Delay(Hard_Track_Turn_Delay)) return;

              SetPins_ToGoForwards();
            }
          }

          if (PWM_Left < 0) {
            PWM_Left = (-1 * PWM_Left) + 20;
            if (PWM_Left > PWM_TrackSpeed_LH) PWM_Left = PWM_TrackSpeed_LH;
            if (PWM_Left >= 0) SetPins_ToTurnLeft();

            if (Safety_Delay(5)) return;

            lcd.setCursor(15, 0);
            lcd.print("*");
          }

          Motor_Action_Dynamic_PWM_Steering();

          Serial.print(F(" Turn Left "));

          Tracking_Turn_Right = 0;
          Tracking_Turn_Left++;

          if (Tracking_Turn_Left > Max_Tracking_Turn_Left) {
            Motor_Action_Stop_Motors();
            Tracking_Restart_Blocked_Path();
            if (Safety_Check_MPU_Immediate()) return;
          }
        }

        else {
          PWM_Left  = PWM_TrackSpeed_LH;
          PWM_Right = PWM_TrackSpeed_RH;

          SetPins_ToGoForwards();
          Motor_Action_Dynamic_PWM_Steering();

          Serial.print(F(" Straight "));

          Tracking_Turn_Right = 0;
          Tracking_Turn_Left  = 0;
        }

        Serial.print(F(" : MAG_Error="));
        Serial.println(MAG_Error);

        Dock_Cycles++;
        Loop_Cycle_Mowing = I;

        if (Dock_Cycles > 10) {
          Tracking_Wire = Tracking_Wire + 1;
          if (Tracking_Wire > 1) Tracking_Wire = 0;

          if (WIFI_Enabled == 1) Get_WIFI_Commands();

          Dock_Cycles = 0;
        }

        lcd.setCursor(10, 1);
        lcd.print(I);

        Check_Bumper();

        if ((Bump_Frnt_LH == true) || (Bump_Frnt_RH == true)) {
          Motor_Action_Stop_Motors();

          if (Safety_Check_MPU_Immediate()) return;

          Compass_Turn_Mower_To_Home_Direction();

          if (Safety_Check_MPU_Immediate()) return;

          Manouver_Find_Wire_Track();

          if (Safety_Check_MPU_Immediate()) return;
        }
      }
    }
  }

  lcd.clear();
  Tracking_Wire = 0;
  Loop_Cycle_Mowing = 0;
}


// Traccia il cavo perimetrale fino alla base
void Track_Perimeter_Wire_To_Dock() {

  lcd.clear();
  lcd.print("Ritorno al Dock");
  lcd.setCursor(0, 1);
  lcd.print("Seguendo il filo");

  Docked_Hits = 0;

  Check_if_Charging();
  Check_if_Docked();

  if (WIFI_Enabled == 1) Get_WIFI_Commands();

  Serial.println(F("Tracking the wire back to the Garage: "));
  Serial.print(F("P_Return = "));
  Serial.print(P_Return);
  Serial.print(F(" / D = "));
  Serial.print(D);
  Serial.println(F(""));

  Tracking_Wire = 1;
  Loop_Cycle_Mowing = 0;
  Mower_Running = 0;

  MAG_Now   = 0;
  MAG_Start = 0;
  MAG_Error = 0;
  MAG_Goal  = 0;

  int Dock_Cycles = 0;

  if (Safety_Delay(5)) return;

  unsigned long ReturnStartTime = millis();

  // =======================
  // CCW verso base
  // =======================
  if (CCW_Tracking_To_Charge == 1) {

    Serial.println(F("TRACKING COUNTER-CLOCKWISE"));

    while ((Mower_Docked == 0) && (Mower_Parked == 0)) {

      if (Safety_Check_MPU_Immediate()) {
        Motor_Action_Stop_Motors();
        Motor_Action_Stop_Spin_Blades_Immediate();
        Tracking_Wire = 0;
        Loop_Cycle_Mowing = 0;
        return;
      }

      ADCMan.run();

      int magL = perimeter.getMagnitude(0);
      int magR = perimeter.getMagnitude(1);

      if (magL > 100)  magL = 100;
      if (magL < -100) magL = -100;
      if (magR > 100)  magR = 100;
      if (magR < -100) magR = -100;

      MAG_Now   = (magL + magR) / 2;
      MAG_Error = (magR - magL);

      if (Safety_Delay(5)) return;

      UpdateWireSensor();
      UpdateWireSensorRight();

      bool bothOut = (!inside && !insideR);
      bool bothIn  = ( inside &&  insideR);

      if (MAG_Error > MAG_Error_Deadband) {

        PWM_Left  = PWM_TrackSpeed_RH;
        PWM_Right = PWM_TrackSpeed_RH - (MAG_Error * P_Return);

        if (PWM_Right > PWM_TrackSpeed_RH) PWM_Right = PWM_TrackSpeed_RH;
        if (PWM_Right >= 0) SetPins_ToGoForwards();

        if (Boost_Turn == 1) {
          if ((PWM_Right < Min_Track_PWM) || bothIn) {
            SetPins_ToTurnRight();
            Motor_Action_Go_Track_Speed();

            if (Safety_Delay(Hard_Track_Turn_Delay)) return;

            SetPins_ToGoForwards();
          }
        }

        if (PWM_Right < 0) {
          PWM_Right = (-1 * PWM_Right) + 20;
          if (PWM_Right > PWM_TrackSpeed_RH) PWM_Right = PWM_TrackSpeed_RH;
          if (PWM_Right >= 0) SetPins_ToTurnRight();
        }

        Motor_Action_Dynamic_PWM_Steering();

        Tracking_Turn_Left = 0;
        Tracking_Turn_Right++;

        if (Tracking_Turn_Right > Max_Tracking_Turn_Right) {
          Tracking_Restart_Blocked_Path();
          if (Safety_Check_MPU_Immediate()) return;
        }
      }

      else if (MAG_Error < -MAG_Error_Deadband) {

        PWM_Right = PWM_TrackSpeed_LH;
        PWM_Left  = PWM_TrackSpeed_LH + (MAG_Error * P_Return);

        if (PWM_Left > PWM_TrackSpeed_LH) PWM_Left = PWM_TrackSpeed_LH;
        if (PWM_Left >= 0) SetPins_ToGoForwards();

        if (Boost_Turn == 1) {
          if ((PWM_Left < Min_Track_PWM) || bothOut) {
            SetPins_ToTurnLeft();
            Motor_Action_Go_Track_Speed();

            if (Safety_Delay(Hard_Track_Turn_Delay)) return;

            SetPins_ToGoForwards();
          }
        }

        if (PWM_Left < 0) {
          PWM_Left = (-1 * PWM_Left) + 20;
          if (PWM_Left > PWM_TrackSpeed_LH) PWM_Left = PWM_TrackSpeed_LH;
          if (PWM_Left >= 0) SetPins_ToTurnLeft();
        }

        Motor_Action_Dynamic_PWM_Steering();

        Tracking_Turn_Right = 0;
        Tracking_Turn_Left++;

        if (Tracking_Turn_Left > Max_Tracking_Turn_Left) {
          Tracking_Restart_Blocked_Path();

          if (Mower_Parked == 1) Mower_Docked = 1;
          if (Safety_Check_MPU_Immediate()) return;
        }
      }

      else {
        PWM_Left  = PWM_TrackSpeed_LH;
        PWM_Right = PWM_TrackSpeed_RH;

        SetPins_ToGoForwards();
        Motor_Action_Dynamic_PWM_Steering();

        Tracking_Turn_Right = 0;
        Tracking_Turn_Left  = 0;
      }

      Serial.print(F(" : MAG_Error="));
      Serial.println(MAG_Error);

      Loop_Cycle_Mowing++;

      unsigned long elapsed = millis() - ReturnStartTime;

      if (elapsed >= Cycles_Max) {
        Manouver_Cycles_Max();
      }

      Check_Bumper();

      if (Bump_Frnt_LH || Bump_Frnt_RH) {

        Motor_Action_Stop_Motors();

        const unsigned long CHARGE_SETTLE_MS = Charge_Time;
        unsigned long t0 = millis();
        bool chargingNow = false;

        while (millis() - t0 < CHARGE_SETTLE_MS) {

          if (Safety_Check_MPU_Immediate()) {
            Motor_Action_Stop_Motors();
            Motor_Action_Stop_Spin_Blades_Immediate();
            Tracking_Wire = 0;
            Loop_Cycle_Mowing = 0;
            return;
          }

          Read_Serial1_Nano();
          Calculate_Volt_Amp_Charge();
          Check_if_Charging();
          Check_if_Docked();

          chargingNow =
              (Charging == 4)
           || (Charge_Detected_MEGA == 1)
           || (Mower_Docked == 1);

          if (chargingNow) break;

          if (Safety_Delay(20)) return;
        }

        if (chargingNow) {
          Motor_Action_Stop_Motors();
          break;
        } else {
          Compass_Turn_Mower_To_Home_Direction();

          if (Safety_Check_MPU_Immediate()) return;

          Manouver_Find_Wire_Track();

          if (Safety_Check_MPU_Immediate()) return;

          continue;
        }
      }

      Read_Serial1_Nano();
      Calculate_Volt_Amp_Charge();
      Check_if_Charging();
      Check_if_Docked();

      Dock_Cycles++;

      if (Dock_Cycles > 10) {
        Tracking_Wire = Tracking_Wire + 1;
        if (Tracking_Wire > 1) Tracking_Wire = 0;

        Mower_Running = 0;

        if (WIFI_Enabled == 1) Get_WIFI_Commands();

        Dock_Cycles = 0;
      }
    }

    Loop_Cycle_Mowing = 0;
  }

  // =======================
  // CW verso base
  // =======================
  if (CW_Tracking_To_Charge == 1) {

    Serial.println(F("TRACKING CLOCKWISE"));

    while ((Mower_Docked == 0) && (Mower_Parked == 0)) {

      if (Safety_Check_MPU_Immediate()) {
        Motor_Action_Stop_Motors();
        Motor_Action_Stop_Spin_Blades_Immediate();
        Tracking_Wire = 0;
        Loop_Cycle_Mowing = 0;
        return;
      }

      ADCMan.run();

      int magL = perimeter.getMagnitude(0);
      int magR = perimeter.getMagnitude(1);

      if (magL > 100)  magL = 100;
      if (magL < -100) magL = -100;
      if (magR > 100)  magR = 100;
      if (magR < -100) magR = -100;

      MAG_Now   = (magL + magR) / 2;
      MAG_Error = (magL - magR);

      if (Safety_Delay(5)) return;

      UpdateWireSensor();
      UpdateWireSensorRight();

      bool bothOut = (!inside && !insideR);
      bool bothIn  = ( inside &&  insideR);

      if (MAG_Error > MAG_Error_Deadband) {

        PWM_Left  = PWM_TrackSpeed_RH;
        PWM_Right = PWM_TrackSpeed_RH - (MAG_Error * P_Return);

        if (PWM_Right > PWM_TrackSpeed_RH) PWM_Right = PWM_TrackSpeed_RH;
        if (PWM_Right >= 0) SetPins_ToGoForwards();

        if (Boost_Turn == 1) {
          if ((PWM_Right < Min_Track_PWM) || bothOut) {
            SetPins_ToTurnRight();
            Motor_Action_Go_Track_Speed();

            if (Safety_Delay(Hard_Track_Turn_Delay)) return;

            SetPins_ToGoForwards();
          }
        }

        if (PWM_Right < 0) {
          PWM_Right = (-1 * PWM_Right) + 20;
          if (PWM_Right > PWM_TrackSpeed_RH) PWM_Right = PWM_TrackSpeed_RH;
          if (PWM_Right >= 0) SetPins_ToTurnRight();
        }

        Motor_Action_Dynamic_PWM_Steering();

        Tracking_Turn_Left = 0;
        Tracking_Turn_Right++;

        if (Tracking_Turn_Right > Max_Tracking_Turn_Right) {
          Tracking_Restart_Blocked_Path();
          if (Safety_Check_MPU_Immediate()) return;
        }
      }

      else if (MAG_Error < -MAG_Error_Deadband) {

        PWM_Right = PWM_TrackSpeed_LH;
        PWM_Left  = PWM_TrackSpeed_LH + (MAG_Error * P_Return);

        if (PWM_Left > PWM_TrackSpeed_LH) PWM_Left = PWM_TrackSpeed_LH;
        if (PWM_Left >= 0) SetPins_ToGoForwards();

        if (Boost_Turn == 1) {
          if ((PWM_Left < Min_Track_PWM) || bothIn) {
            SetPins_ToTurnLeft();
            Motor_Action_Go_Track_Speed();

            if (Safety_Delay(Hard_Track_Turn_Delay)) return;

            SetPins_ToGoForwards();
          }
        }

        if (PWM_Left < 0) {
          PWM_Left = (-1 * PWM_Left) + 20;
          if (PWM_Left > PWM_TrackSpeed_LH) PWM_Left = PWM_TrackSpeed_LH;
          if (PWM_Left >= 0) SetPins_ToTurnLeft();
        }

        Motor_Action_Dynamic_PWM_Steering();

        Tracking_Turn_Right = 0;
        Tracking_Turn_Left++;

        if (Tracking_Turn_Left > Max_Tracking_Turn_Left) {
          Tracking_Restart_Blocked_Path();
          if (Safety_Check_MPU_Immediate()) return;
        }
      }

      else {
        PWM_Left  = PWM_TrackSpeed_LH;
        PWM_Right = PWM_TrackSpeed_RH;

        SetPins_ToGoForwards();
        Motor_Action_Dynamic_PWM_Steering();

        Tracking_Turn_Right = 0;
        Tracking_Turn_Left  = 0;
      }

      Serial.print(F(" : MAG_Error="));
      Serial.println(MAG_Error);

      Loop_Cycle_Mowing++;

      unsigned long elapsed = millis() - ReturnStartTime;

      if (elapsed >= Cycles_Max) {
        Manouver_Cycles_Max();
      }

      Check_Bumper();

      if (Bump_Frnt_LH || Bump_Frnt_RH) {

        Motor_Action_Stop_Motors();

        const unsigned long CHARGE_SETTLE_MS = 800;
        unsigned long t0 = millis();
        bool chargingNow = false;

        while (millis() - t0 < CHARGE_SETTLE_MS) {

          if (Safety_Check_MPU_Immediate()) {
            Motor_Action_Stop_Motors();
            Motor_Action_Stop_Spin_Blades_Immediate();
            Tracking_Wire = 0;
            Loop_Cycle_Mowing = 0;
            return;
          }

          Read_Serial1_Nano();
          Calculate_Volt_Amp_Charge();
          Check_if_Charging();
          Check_if_Docked();

          chargingNow =
              (Charging == 4)
           || (Charge_Detected_MEGA == 1)
           || (Mower_Docked == 1);

          if (chargingNow) break;

          if (Safety_Delay(20)) return;
        }

        if (chargingNow) {
          Motor_Action_Stop_Motors();
          break;
        } else {
          Compass_Turn_Mower_To_Home_Direction();

          if (Safety_Check_MPU_Immediate()) return;

          Manouver_Find_Wire_Track();

          if (Safety_Check_MPU_Immediate()) return;

          continue;
        }
      }

      Read_Serial1_Nano();
      Calculate_Volt_Amp_Charge();
      Check_if_Charging();
      Check_if_Docked();

      Dock_Cycles++;

      if (Dock_Cycles > 10) {
        Tracking_Wire = Tracking_Wire + 1;
        if (Tracking_Wire > 1) Tracking_Wire = 0;

        Mower_Running = 0;

        if (WIFI_Enabled == 1) Get_WIFI_Commands();

        Dock_Cycles = 0;
      }
    }

    Loop_Cycle_Mowing = 0;
  }

  if (Mower_Docked == 1) Tracking_Wire = 0;

  Loop_Cycle_Mowing = 0;
}


// Avvia un algoritmo per ritrovare il filo dopo averlo perso nel tracciamento
void Tracking_Restart_Blocked_Path() {

  Motor_Action_Stop_Motors();

  if (Safety_Check_MPU_Immediate()) return;

  Serial.println(F(""));
  Serial.println(F("Possible Blocked Path - Trying to Avoid"));
  Serial.println(F(""));

  Mower_Running = 1;
  Tracking_Wire = 1;

  if (WIFI_Enabled == 1) Get_WIFI_Commands();
  if (Safety_Delay(1000)) return;

  Mower_Running = 0;
  Tracking_Wire = 0;

  if (WIFI_Enabled == 1) Get_WIFI_Commands();
  if (Safety_Delay(1000)) return;

  Mower_Running = 1;
  Tracking_Wire = 1;

  if (WIFI_Enabled == 1) Get_WIFI_Commands();
  if (Safety_Delay(1000)) return;

  Mower_Running = 0;
  Tracking_Wire = 0;

  if (WIFI_Enabled == 1) Get_WIFI_Commands();
  if (Safety_Delay(1000)) return;

  lcd.clear();
  lcd.print("Perso il Filo.");
  lcd.setCursor(0, 1);
  lcd.print("Recupero.....");

  if (WIFI_Enabled == 1) Get_WIFI_Commands();

  if (Mower_Parked != 1) {

    if (Safety_Check_MPU_Immediate()) return;

    if (WIFI_Enabled == 1) Get_WIFI_Commands();

    SetPins_ToGoBackwards();

    if (Safety_Delay(180)) return;

    Motor_Action_Go_Accel(600);

    if (Safety_Check_MPU_Immediate()) return;

    Motor_Action_Stop_Motors();

    if (Safety_Delay(1000)) return;

    Tracking_Turn_Left  = 0;
    Tracking_Turn_Right = 0;

    if (Safety_Delay(180)) return;

    Mower_Running = 0;
    Tracking_Wire = 0;

    if (Safety_Check_MPU_Immediate()) return;

    Manouver_Find_Wire_Track();
  }
}