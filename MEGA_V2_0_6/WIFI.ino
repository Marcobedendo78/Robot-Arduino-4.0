// ======================================================================
// VARIABILI GLOBALI
// ======================================================================
String WIFI_RX_Buffer = "";
String WIFI_Timer_Buffer = "";

int Joy_Left_RX = 0;      // -100 ... 100
int Joy_Right_RX = 0;     // -100 ... 100
int Joy_Active_RX = 0;    // 0 / 1

int Joy_Left_Last_Applied   = 999;
int Joy_Right_Last_Applied  = 999;
int Joy_Active_Last_Applied = -1;

// Stato applicato alle singole ruote
// -1 = backward, 0 = stop, 1 = forward
int Right_Motor_Dir_Last = 99;
int Left_Motor_Dir_Last  = 99;

int Right_Motor_PWM_Last = -1;
int Left_Motor_PWM_Last  = -1;

unsigned long Last_Joystick_RX_Time = 0;

// Timeout di sicurezza.
// Il robot NON si ferma se il dito resta fermo sul joystick.
// Si ferma solo se non arriva più nessun pacchetto per 5 secondi.
const unsigned long JOYSTICK_TIMEOUT_MS = 5000;

bool Joystick_Control_Enabled = false;


// ======================================================================
// FUNZIONE PRINCIPALE DA CHIAMARE NEL LOOP
// ======================================================================
void Get_WIFI_Commands() {
  Receive_Data_From_NODEMCU();
  Safety_Stop_Joystick_If_Timeout();
  Execute_Joystick_Command_To_Mower();

  if (Manuel_Mode == 1) {
    return;
  }

  static unsigned long lastTx = 0;
  if (millis() - lastTx >= 250) {
    lastTx = millis();
    Transmit_All_To_NODEMCU();
  }
}


// ======================================================================
// RICEZIONE DATI DA ESP32/NODEMCU SU SERIAL2
// Supporta:
//   13p
//   15p
//   16p
//   J,L=80,R=65,A=1p
//   T,1,8,30,1,3;
//   TSAVE;
//   TREQ;
// ======================================================================
void Receive_Data_From_NODEMCU() {
  while (Serial2.available() > 0) {
    char c = Serial2.read();

    // ---------------- TIMER / STRINGHE CON ';' ----------------
    if (c == ';') {
      WIFI_Timer_Buffer.trim();

      if (WIFI_Timer_Buffer.length() > 0) {
        Serial.print(F("WIFI TIMER RX: "));
        Serial.println(WIFI_Timer_Buffer);

        if (WIFI_Timer_Buffer.startsWith("T,")) {
          Parse_Timer_Packet(WIFI_Timer_Buffer);
        }
        else if (WIFI_Timer_Buffer == "TSAVE") {
          Save_All_Timers_To_EEPROM();
          Send_All_Timers_To_NODEMCU();
        }
        else if (WIFI_Timer_Buffer == "TREQ") {
          Send_All_Timers_To_NODEMCU();
        }
      }

      WIFI_Timer_Buffer = "";
      continue;
    }

    // accumula stringhe timer
    if (c == 'T' || WIFI_Timer_Buffer.length() > 0) {
      WIFI_Timer_Buffer += c;

      if (WIFI_Timer_Buffer.length() > 80) {
        WIFI_Timer_Buffer = "";
      }
      continue;
    }

    // ---------------- COMANDI / JOYSTICK CON TERMINATORE 'p' ----------------
    if (c != 'p') {
      WIFI_RX_Buffer += c;

      if (WIFI_RX_Buffer.length() > 40) {
        WIFI_RX_Buffer = "";
      }
    }
    else {
      WIFI_RX_Buffer.trim();

      if (WIFI_RX_Buffer.length() > 0) {
        if (WIFI_RX_Buffer.startsWith("J,")) {
          Serial.print(F("JOY PKT RX: "));
          Serial.println(WIFI_RX_Buffer);
          Parse_Joystick_Packet(WIFI_RX_Buffer);
        }
        else {
          val_WIFI = WIFI_RX_Buffer.toInt();

          Serial.print(F("WIFI CMD RX: "));
          Serial.println(val_WIFI);

          Execute_MQTT_Command_To_Mower();
          Execute_Manuel_MQTT_Command_To_Mower();
        }
      }

      WIFI_RX_Buffer = "";
    }
  }
}


// ======================================================================
// PARSING PACCHETTO JOYSTICK
// Formato: J,L=80,R=65,A=1
// ======================================================================
void Parse_Joystick_Packet(const String& packet) {
  int leftVal = 0;
  int rightVal = 0;
  int activeVal = 0;

  int parsed = sscanf(packet.c_str(), "J,L=%d,R=%d,A=%d", &leftVal, &rightVal, &activeVal);

  if (parsed == 3) {
    Joy_Left_RX   = constrain(leftVal, -100, 100);
    Joy_Right_RX  = constrain(rightVal, -100, 100);
    Joy_Active_RX = (activeVal != 0) ? 1 : 0;
    Last_Joystick_RX_Time = millis();
  }
}


// ======================================================================
// SICUREZZA: mantiene l'ultimo comando joystick.
// Ferma i motori solo se la comunicazione joystick sparisce per troppo tempo.
// ======================================================================
void Safety_Stop_Joystick_If_Timeout() {

  if (!Joystick_Control_Enabled) return;

  // Se il joystick non è attivo, non serve timeout
  if (Joy_Active_RX == 0) return;

  // Se il dito è fermo sul joystick, HA può non inviare nuovi pacchetti.
  // Quindi NON fermiamo subito il robot.
  // Stop solo per vera perdita comunicazione prolungata.
  if (millis() - Last_Joystick_RX_Time > JOYSTICK_TIMEOUT_MS) {

    Serial.println(F("JOYSTICK TIMEOUT SICUREZZA"));

    Joy_Left_RX = 0;
    Joy_Right_RX = 0;
    Joy_Active_RX = 0;

    Joy_Left_Last_Applied   = 999;
    Joy_Right_Last_Applied  = 999;
    Joy_Active_Last_Applied = -1;

    Right_Motor_Dir_Last = 99;
    Left_Motor_Dir_Last  = 99;
    Right_Motor_PWM_Last = -1;
    Left_Motor_PWM_Last  = -1;

    Joystick_Control_Enabled = false;
    Motor_Action_Stop_Motors();
  }
}


// ======================================================================
// TRASMISSIONE DATI A ESP32/NODEMCU
// ======================================================================
void Transmit_All_To_NODEMCU() {
  Serial2.print(Volts);             Serial2.print('g');
  Serial2.print(Amps);              Serial2.print('a');
  Serial2.print(WheelAmps);         Serial2.print('w');
  Serial2.print(Loop_Cycle_Mowing); Serial2.print('c');
  Serial2.print(Mower_Docked);      Serial2.print('d');
  Serial2.print(Mower_Running);     Serial2.print('z');
  Serial2.print(Mower_Parked);      Serial2.print('y');
  Serial2.print(Charging);          Serial2.print('o');
  Serial2.print(Tracking_Wire);     Serial2.print('m');
  Serial2.print(Mower_Error);       Serial2.print('r');
}


// ======================================================================
// COMANDI CLASSICI MQTT
// codici ricevuti da ESP32/NODEMCU:
// 11 stop/pause
// 12 dock
// 13 start
// 14 exit dock
// 15 manuale
// 16 automatico
// ======================================================================
void Execute_MQTT_Command_To_Mower() {
  // Exit Dock - comando 14
  if (val_WIFI == 14) {
    if (Mower_Docked == 1) {
      lcd.clear();
      lcd.print(F("WIFI Start"));
      lcd.setCursor(0,1);
      lcd.print(F("Uscita base Z2"));
      delay(300);
      lcd.clear();

      Blade_Override = 1;
      Exit_Zone = 2;
      Track_Wire_Itterations = Track_Wire_Zone_2_Cycles;
      Manouver_Exit_To_Zone_X();
    }
    val_WIFI = 0;
  }

  // Quick Start - comando 13
  if (val_WIFI == 13) {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print(F("WIFI Start"));

    if (Mower_Docked == 0) {
      Manouver_Start_Mower();
      lcd.clear();
    }

    val_WIFI = 0;
  }

  // Go To Dock - comando 12
  if (val_WIFI == 12) {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print(F("WIFI Vai a Casa"));

    Menu_Mode_Selection = 0;
    Motor_Action_Stop_Spin_Blades();
    Motor_Action_Stop_Motors();

    Joystick_Control_Enabled = false;
    Joy_Left_RX = 0;
    Joy_Right_RX = 0;
    Joy_Active_RX = 0;

    Joy_Left_Last_Applied   = 999;
    Joy_Right_Last_Applied  = 999;
    Joy_Active_Last_Applied = -1;

    Right_Motor_Dir_Last = 99;
    Left_Motor_Dir_Last  = 99;
    Right_Motor_PWM_Last = -1;
    Left_Motor_PWM_Last  = -1;

    lcd.clear();
    Manouver_Go_To_Charging_Station();
    val_WIFI = 0;
  }

  // Pause / Stop - comando 11
  if (val_WIFI == 11) {
    Motor_Action_Stop_Spin_Blades();
    Motor_Action_Stop_Motors();

    Abort_Wire_Find = 1;
    Tracking_Wire = 0;
    Mower_Track_To_Exit = 0;
    Mower_Track_To_Charge = 0;
    Loop_Cycle_Mowing = 0;
    Manuel_Mode = 0;

    Joystick_Control_Enabled = false;
    Joy_Left_RX = 0;
    Joy_Right_RX = 0;
    Joy_Active_RX = 0;

    Joy_Left_Last_Applied   = 999;
    Joy_Right_Last_Applied  = 999;
    Joy_Active_Last_Applied = -1;

    Right_Motor_Dir_Last = 99;
    Left_Motor_Dir_Last  = 99;
    Right_Motor_PWM_Last = -1;
    Left_Motor_PWM_Last  = -1;

    Manouver_Park_The_Mower();
    val_WIFI = 0;
  }

  // Manual Mode - comando 15
  if (val_WIFI == 15) {
    Motor_Action_Stop_Spin_Blades();
    Motor_Action_Stop_Motors();

    delay(200);
    Manouver_Manuel_Mode();
    Turn_On_Relay();

    Joystick_Control_Enabled = false;
    Joy_Left_RX = 0;
    Joy_Right_RX = 0;
    Joy_Active_RX = 0;

    Joy_Left_Last_Applied   = 999;
    Joy_Right_Last_Applied  = 999;
    Joy_Active_Last_Applied = -1;

    Right_Motor_Dir_Last = 99;
    Left_Motor_Dir_Last  = 99;
    Right_Motor_PWM_Last = -1;
    Left_Motor_PWM_Last  = -1;

    Last_Joystick_RX_Time = millis();

    val_WIFI = 0;
  }

  // Automatic Mode - comando 16
  if (val_WIFI == 16) {
    lcd.clear();
    lcd.print(F("Taglio Random"));
    lcd.setCursor(0,1);
    lcd.print(F("Modello"));
    delay(150);
    lcd.clear();

    Manuel_Mode = 0;
    Joystick_Control_Enabled = false;

    Joy_Left_RX = 0;
    Joy_Right_RX = 0;
    Joy_Active_RX = 0;

    Joy_Left_Last_Applied   = 999;
    Joy_Right_Last_Applied  = 999;
    Joy_Active_Last_Applied = -1;

    Right_Motor_Dir_Last = 99;
    Left_Motor_Dir_Last  = 99;
    Right_Motor_PWM_Last = -1;
    Left_Motor_PWM_Last  = -1;

    Manouver_Park_The_Mower();
    Pattern_Mow = 0;
    val_WIFI = 0;
  }
}


// ======================================================================
// COMANDI MANUALI CLASSICI A IMPULSO
// ======================================================================
void Execute_Manuel_MQTT_Command_To_Mower() {
  if (val_WIFI == 17) {
    SetPins_ToGoForwards();
    Motor_Action_Go_Full_Speed();
    delay(300);
    Motor_Action_Stop_Motors();
    val_WIFI = 0;
  }

  if (val_WIFI == 18) {
    SetPins_ToGoBackwards();
    Motor_Action_Go_Full_Speed();
    delay(300);
    Motor_Action_Stop_Motors();
    val_WIFI = 0;
  }

  if (val_WIFI == 19) {
    SetPins_ToTurnLeft();
    Motor_Action_Go_Full_Speed();
    delay(200);
    Motor_Action_Stop_Motors();
    val_WIFI = 0;
  }

  if (val_WIFI == 20) {
    SetPins_ToTurnRight();
    Motor_Action_Go_Full_Speed();
    delay(200);
    Motor_Action_Stop_Motors();
    val_WIFI = 0;
  }

  if (val_WIFI == 11) {
    Motor_Action_Stop_Spin_Blades();
    Motor_Action_Stop_Motors();
    Manouver_Park_The_Mower();
    val_WIFI = 0;
  }
}


// ======================================================================
// ESECUZIONE JOYSTICK CONTINUO
// ======================================================================
void Execute_Joystick_Command_To_Mower() {

  // joystick valido solo in manuale
  if (Manuel_Mode == 0) {
    Joystick_Control_Enabled = false;
    return;
  }

  // rilascio dito -> stop una sola volta
  if (Joy_Active_RX == 0) {
    if (Joy_Active_Last_Applied != 0) {
      Motor_Action_Stop_Motors();

      Joy_Left_Last_Applied   = 0;
      Joy_Right_Last_Applied  = 0;
      Joy_Active_Last_Applied = 0;

      Right_Motor_Dir_Last = 0;
      Left_Motor_Dir_Last  = 0;
      Right_Motor_PWM_Last = 0;
      Left_Motor_PWM_Last  = 0;
    }

    Joystick_Control_Enabled = false;
    return;
  }

  Joystick_Control_Enabled = true;

  if (Joy_Left_RX != Joy_Left_Last_Applied ||
      Joy_Right_RX != Joy_Right_Last_Applied ||
      Joy_Active_RX != Joy_Active_Last_Applied) {

    Apply_Joystick_Wheel_Output(Joy_Left_RX, Joy_Right_RX);

    Joy_Left_Last_Applied   = Joy_Left_RX;
    Joy_Right_Last_Applied  = Joy_Right_RX;
    Joy_Active_Last_Applied = Joy_Active_RX;
  }
}


// ======================================================================
// DIREZIONE SINGOLA RUOTA
// Motor 1 = RH -> IN1 IN2 ENAPin
// Motor 2 = LH -> IN3 IN4 ENBPin
// ======================================================================
void Set_Right_Motor_Forward() {
  digitalWrite(IN1Pin, LOW);
  digitalWrite(IN2Pin, HIGH);
}

void Set_Right_Motor_Backward() {
  digitalWrite(IN1Pin, HIGH);
  digitalWrite(IN2Pin, LOW);
}

void Set_Left_Motor_Forward() {
  digitalWrite(IN3Pin, LOW);
  digitalWrite(IN4Pin, HIGH);
}

void Set_Left_Motor_Backward() {
  digitalWrite(IN3Pin, HIGH);
  digitalWrite(IN4Pin, LOW);
}

void Set_Right_Motor_Stop() {
  digitalWrite(IN1Pin, LOW);
  digitalWrite(IN2Pin, LOW);
}

void Set_Left_Motor_Stop() {
  digitalWrite(IN3Pin, LOW);
  digitalWrite(IN4Pin, LOW);
}

void Apply_Right_Motor(int dir, int pwm) {
  dir = constrain(dir, -1, 1);
  pwm = constrain(pwm, 0, PWM_MaxSpeed_RH);

  if (dir != Right_Motor_Dir_Last) {
    if (dir > 0) {
      Set_Right_Motor_Forward();
    } else if (dir < 0) {
      Set_Right_Motor_Backward();
    } else {
      Set_Right_Motor_Stop();
    }
    Right_Motor_Dir_Last = dir;
  }

  if (pwm != Right_Motor_PWM_Last) {
    analogWrite(ENAPin, pwm);
    Right_Motor_PWM_Last = pwm;
  }
}

void Apply_Left_Motor(int dir, int pwm) {
  dir = constrain(dir, -1, 1);
  pwm = constrain(pwm, 0, PWM_MaxSpeed_LH);

  if (dir != Left_Motor_Dir_Last) {
    if (dir > 0) {
      Set_Left_Motor_Forward();
    } else if (dir < 0) {
      Set_Left_Motor_Backward();
    } else {
      Set_Left_Motor_Stop();
    }
    Left_Motor_Dir_Last = dir;
  }

  if (pwm != Left_Motor_PWM_Last) {
    analogWrite(ENBPin, pwm);
    Left_Motor_PWM_Last = pwm;
  }
}


// ======================================================================
// APPLICA USCITA JOYSTICK ALLE RUOTE
// leftCmd/rightCmd da -100 a +100
// ======================================================================
void Apply_Joystick_Wheel_Output(int leftCmd, int rightCmd) {

  leftCmd  = constrain(leftCmd, -100, 100);
  rightCmd = constrain(rightCmd, -100, 100);

  if (abs(leftCmd) < 8)  leftCmd = 0;
  if (abs(rightCmd) < 8) rightCmd = 0;

  int leftDir = 0;
  int rightDir = 0;

  if (leftCmd > 0) leftDir = 1;
  else if (leftCmd < 0) leftDir = -1;

  if (rightCmd > 0) rightDir = 1;
  else if (rightCmd < 0) rightDir = -1;

  int pwmLeft  = map(abs(leftCmd),  0, 100, 0, PWM_MaxSpeed_LH);
  int pwmRight = map(abs(rightCmd), 0, 100, 0, PWM_MaxSpeed_RH);

  if (leftCmd == 0)  pwmLeft = 0;
  if (rightCmd == 0) pwmRight = 0;

  if (pwmLeft == 0 && pwmRight == 0) {
    if (Left_Motor_Dir_Last != 0 || Right_Motor_Dir_Last != 0 ||
        Left_Motor_PWM_Last != 0 || Right_Motor_PWM_Last != 0) {

      Motor_Action_Stop_Motors();

      Left_Motor_Dir_Last  = 0;
      Right_Motor_Dir_Last = 0;
      Left_Motor_PWM_Last  = 0;
      Right_Motor_PWM_Last = 0;
    }
    return;
  }

  Apply_Right_Motor(rightDir, pwmRight);
  Apply_Left_Motor(leftDir, pwmLeft);
}


// ======================================================================
// TIMER
// ======================================================================
void Parse_Timer_Packet(const String& packet) {
  int timerId = 0;
  int hourVal = 0;
  int minuteVal = 0;
  int onVal = 0;
  int actionVal = 0;

  int parsed = sscanf(packet.c_str(), "T,%d,%d,%d,%d,%d",
                      &timerId, &hourVal, &minuteVal, &onVal, &actionVal);

  if (parsed != 5) {
    Serial.println(F("Timer packet non valido"));
    return;
  }

  timerId    = constrain(timerId, 1, 6);
  hourVal    = constrain(hourVal, 0, 23);
  minuteVal  = constrain(minuteVal, 0, 59);
  onVal      = constrain(onVal, 0, 1);
  actionVal  = constrain(actionVal, 1, 5);

  Set_Timer_Values(timerId, hourVal, minuteVal, onVal, actionVal);

  Serial.print(F("Timer "));
  Serial.print(timerId);
  Serial.print(F(" aggiornato: "));
  Serial.print(hourVal);
  Serial.print(F(":"));
  if (minuteVal < 10) Serial.print("0");
  Serial.print(minuteVal);
  Serial.print(F(" ON="));
  Serial.print(onVal);
  Serial.print(F(" ACTION="));
  Serial.println(actionVal);
}

void Set_Timer_Values(byte timerId, byte hourVal, byte minuteVal, byte onVal, byte actionVal) {
  if (timerId == 1) {
    Alarm_1_Hour = hourVal;
    Alarm_1_Minute = minuteVal;
    Alarm_1_ON = onVal;
    Alarm_1_Action = actionVal;
  }
  if (timerId == 2) {
    Alarm_2_Hour = hourVal;
    Alarm_2_Minute = minuteVal;
    Alarm_2_ON = onVal;
    Alarm_2_Action = actionVal;
  }
  if (timerId == 3) {
    Alarm_3_Hour = hourVal;
    Alarm_3_Minute = minuteVal;
    Alarm_3_ON = onVal;
    Alarm_3_Action = actionVal;
  }
  if (timerId == 4) {
    Alarm_4_Hour = hourVal;
    Alarm_4_Minute = minuteVal;
    Alarm_4_ON = onVal;
    Alarm_4_Action = actionVal;
  }
  if (timerId == 5) {
    Alarm_5_Hour = hourVal;
    Alarm_5_Minute = minuteVal;
    Alarm_5_ON = onVal;
    Alarm_5_Action = actionVal;
  }
  if (timerId == 6) {
    Alarm_6_Hour = hourVal;
    Alarm_6_Minute = minuteVal;
    Alarm_6_ON = onVal;
    Alarm_6_Action = actionVal;
  }
}

void Save_All_Timers_To_EEPROM() {
  EEPROM.write(1, 1);
  EEPROM.write(2, Alarm_1_Hour);
  EEPROM.write(3, Alarm_1_Minute);
  EEPROM.write(4, Alarm_1_ON);
  EEPROM.write(87, Alarm_1_Action);

  EEPROM.write(5, 1);
  EEPROM.write(6, Alarm_2_Hour);
  EEPROM.write(7, Alarm_2_Minute);
  EEPROM.write(8, Alarm_2_ON);
  EEPROM.write(88, Alarm_2_Action);

  EEPROM.write(9, 1);
  EEPROM.write(10, Alarm_3_Hour);
  EEPROM.write(11, Alarm_3_Minute);
  EEPROM.write(12, Alarm_3_ON);
  EEPROM.write(89, Alarm_3_Action);

  EEPROM.write(130, 1);
  EEPROM.write(131, Alarm_4_Hour);
  EEPROM.write(132, Alarm_4_Minute);
  EEPROM.write(133, Alarm_4_ON);
  EEPROM.write(134, Alarm_4_Action);

  EEPROM.write(135, 1);
  EEPROM.write(136, Alarm_5_Hour);
  EEPROM.write(137, Alarm_5_Minute);
  EEPROM.write(138, Alarm_5_ON);
  EEPROM.write(139, Alarm_5_Action);

  EEPROM.write(140, 1);
  EEPROM.write(141, Alarm_6_Hour);
  EEPROM.write(142, Alarm_6_Minute);
  EEPROM.write(143, Alarm_6_ON);
  EEPROM.write(144, Alarm_6_Action);

  Serial.println(F("Tutti i timer salvati in EEPROM"));
}

void Send_Timer_To_NODEMCU(byte timerId, byte hourVal, byte minuteVal, byte onVal, byte actionVal) {
  Serial2.print("TS,");
  Serial2.print(timerId);
  Serial2.print(",");
  Serial2.print(hourVal);
  Serial2.print(",");
  Serial2.print(minuteVal);
  Serial2.print(",");
  Serial2.print(onVal);
  Serial2.print(",");
  Serial2.print(actionVal);
  Serial2.print(";");

  Serial.print(F("TX TIMER "));
  Serial.print(timerId);
  Serial.print(F(" -> "));
  Serial.print(hourVal);
  Serial.print(F(":"));
  if (minuteVal < 10) Serial.print("0");
  Serial.print(minuteVal);
  Serial.print(F(" ON="));
  Serial.print(onVal);
  Serial.print(F(" ACT="));
  Serial.println(actionVal);
}

void Send_All_Timers_To_NODEMCU() {
  Send_Timer_To_NODEMCU(1, Alarm_1_Hour, Alarm_1_Minute, Alarm_1_ON, Alarm_1_Action);
  delay(10);
  Send_Timer_To_NODEMCU(2, Alarm_2_Hour, Alarm_2_Minute, Alarm_2_ON, Alarm_2_Action);
  delay(10);
  Send_Timer_To_NODEMCU(3, Alarm_3_Hour, Alarm_3_Minute, Alarm_3_ON, Alarm_3_Action);
  delay(10);
  Send_Timer_To_NODEMCU(4, Alarm_4_Hour, Alarm_4_Minute, Alarm_4_ON, Alarm_4_Action);
  delay(10);
  Send_Timer_To_NODEMCU(5, Alarm_5_Hour, Alarm_5_Minute, Alarm_5_ON, Alarm_5_Action);
  delay(10);
  Send_Timer_To_NODEMCU(6, Alarm_6_Hour, Alarm_6_Minute, Alarm_6_ON, Alarm_6_Action);
}
