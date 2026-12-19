// ===========================================================================
// Orario_E_Timer.ino
// Supporto dual RTC: DS1302 (Clock_use = 0) oppure DS3231 I2C (Clock_use = 1)
// ===========================================================================

// ----- Funzioni di conversione BCD (necessarie per DS3231) -----------------
byte decToBcd(byte val) {
  return ((val / 10 * 16) + (val % 10));
}

byte bcdToDec(byte val) {
  return ((val / 16 * 10) + (val % 16));
}

// ===========================================================================
// DISPLAY TEMPO SUL MONITOR SERIALE
// ===========================================================================

void DisplayTime_DS1302() {
  Serial.print(F("Time:"));
  Time t = rtc.time();
  const String day = dayAsString(t.day);
  char buf[50];
  snprintf(buf, sizeof(buf), "%s %04d-%02d-%02d %02d:%02d:%02d",
           day.c_str(), t.yr, t.mon, t.date, t.hr, t.min, t.sec);
  Serial.print(buf);
}

void DisplayTime() {
  if (Clock_use == 0) DisplayTime_DS1302();
  if (Clock_use == 1) Display_DS3231_Time();
}

void Print_Time_On_Serial() {
  if (Clock_use == 0) {
    Serial.print(F("Time:"));
    Time t = rtc.time();
    Serial.print(t.hr);
    Serial.print(":");
    if (t.min < 10) Serial.print("0");
    Serial.print(t.min);
    Serial.print(".");
    if (t.sec < 10) Serial.print("0");
    Serial.print(t.sec);
  }

  if (Clock_use == 1) {
    Display_DS3231_Time();
  }
}

// ===========================================================================
// LETTURA / SCRITTURA DS3231 via I2C
// ===========================================================================

void Read_DS3231_Time(byte *second, byte *minute, byte *hour,
                      byte *dayOfWeek, byte *dayOfMonth,
                      byte *month, byte *year) {
  Wire.beginTransmission(DS3231_I2C_ADDRESS);
  Wire.write(0);   // registro secondi

  if (Wire.endTransmission() != 0) {
    *second = 0;
    *minute = 0;
    *hour = 0;
    *dayOfWeek = 1;
    *dayOfMonth = 1;
    *month = 1;
    *year = 24;
    return;
  }

  byte bytesRead = Wire.requestFrom((uint8_t)DS3231_I2C_ADDRESS, (uint8_t)7);
  if (bytesRead < 7) {
    *second = 0;
    *minute = 0;
    *hour = 0;
    *dayOfWeek = 1;
    *dayOfMonth = 1;
    *month = 1;
    *year = 24;
    return;
  }

  *second = bcdToDec(Wire.read() & 0x7F);
  *minute = bcdToDec(Wire.read() & 0x7F);

  byte rawHour = Wire.read();
  if (rawHour & 0x40) {
    // modalità 12 ore
    byte hour12 = bcdToDec(rawHour & 0x1F);
    bool pm = rawHour & 0x20;
    if (hour12 == 12) hour12 = 0;
    *hour = pm ? (hour12 + 12) : hour12;
  } else {
    // modalità 24 ore
    *hour = bcdToDec(rawHour & 0x3F);
  }

  *dayOfWeek  = bcdToDec(Wire.read() & 0x07);
  *dayOfMonth = bcdToDec(Wire.read() & 0x3F);
  *month      = bcdToDec(Wire.read() & 0x1F);
  *year       = bcdToDec(Wire.read());
}

// Aggiorna Time_Hour/Minute/Second SENZA stampare sul seriale
void Update_DS3231_Time() {
  byte second, minute, hour, dayOfWeek, dayOfMonth, month, year;
  Read_DS3231_Time(&second, &minute, &hour, &dayOfWeek, &dayOfMonth, &month, &year);

  Time_Hour   = hour;
  Time_Minute = minute;
  Time_Second = second;
}

// Aggiorna e stampa sul seriale
void Display_DS3231_Time() {
  Update_DS3231_Time();

  Serial.print(F("Time:"));
  Serial.print(Time_Hour);
  Serial.print(":");
  if (Time_Minute < 10) Serial.print("0");
  Serial.print(Time_Minute);
  Serial.print(":");
  if (Time_Second < 10) Serial.print("0");
  Serial.print(Time_Second);
}

// ===========================================================================
// IMPOSTA L'ORA SULL'RTC (chiamata da setup() quando Set_Time == 1)
// ===========================================================================

void Set_Time_On_DS1302() {
  rtc.writeProtect(false);
  rtc.halt(false);

  // 14/04/2024 = Domenica
  Time t(2024, 4, 14, 12, 0, 0, Time::kSunday);
  rtc.time(t);

  delay(10);
  rtc.writeProtect(true);
  rtc.halt(false);
}

void Set_DS3231_Time(byte second, byte minute, byte hour,
                     byte dayOfWeek, byte dayOfMonth,
                     byte month, byte year) {
  Wire.beginTransmission(DS3231_I2C_ADDRESS);
  Wire.write(0);
  Wire.write(decToBcd(second));
  Wire.write(decToBcd(minute));
  Wire.write(decToBcd(hour));         // 24 ore
  Wire.write(decToBcd(dayOfWeek));    // 1=Domenica ... 7=Sabato
  Wire.write(decToBcd(dayOfMonth));
  Wire.write(decToBcd(month));
  Wire.write(decToBcd(year));         // es. 24 = 2024
  Wire.endTransmission();
}

void Set_Time_On_DS3231() {
  // 14/04/2024 = Domenica
  Set_DS3231_Time(0, 0, 12, 1, 14, 4, 24);
}

// Funzione unificata chiamata da setup()
void Set_Time_On_RTC() {
  if (Clock_use == 0) Set_Time_On_DS1302();
  if (Clock_use == 1) Set_Time_On_DS3231();
}

// ===========================================================================
// SCRIVE SOLO ORA E MINUTI MANTENENDO LA DATA ATTUALE
// ===========================================================================

void Set_RTC_Hour_Minute(byte newHour, byte newMinute) {

  if (Clock_use == 0) {
    Time t = rtc.time();

    rtc.writeProtect(false);
    rtc.halt(false);

    Time newTime(t.yr, t.mon, t.date, newHour, newMinute, 0, t.day);
    rtc.time(newTime);

    delay(50);
    rtc.writeProtect(true);
    rtc.halt(false);
  }

  if (Clock_use == 1) {
    byte second, minute, hour, dayOfWeek, dayOfMonth, month, year;
    Read_DS3231_Time(&second, &minute, &hour, &dayOfWeek, &dayOfMonth, &month, &year);

    Set_DS3231_Time(0, newMinute, newHour, dayOfWeek, dayOfMonth, month, year);

    Time_Hour   = newHour;
    Time_Minute = newMinute;
    Time_Second = 0;
  }
}

// ===========================================================================
// LETTURA ORA CORRENTE (restituisce hr e min indipendente dal modello RTC)
// ===========================================================================

byte Get_RTC_Hour() {
  if (Clock_use == 0) {
    Time t = rtc.time();
    return t.hr;
  }

  if (Clock_use == 1) {
    byte second, minute, hour, dayOfWeek, dayOfMonth, month, year;
    Read_DS3231_Time(&second, &minute, &hour, &dayOfWeek, &dayOfMonth, &month, &year);

    Time_Hour   = hour;
    Time_Minute = minute;
    Time_Second = second;

    return hour;
  }

  return 0;
}

byte Get_RTC_Minute() {
  if (Clock_use == 0) {
    Time t = rtc.time();
    return t.min;
  }

  if (Clock_use == 1) {
    byte second, minute, hour, dayOfWeek, dayOfMonth, month, year;
    Read_DS3231_Time(&second, &minute, &hour, &dayOfWeek, &dayOfMonth, &month, &year);

    Time_Hour   = hour;
    Time_Minute = minute;
    Time_Second = second;

    return minute;
  }

  return 0;
}

// --------------------------------------
// ESECUZIONE AZIONE TIMER
// --------------------------------------

void Execute_Timer_Action(byte action) {
  Serial.print(F("Timer action: "));
  Serial.println(action);

  // forza uscita dallo stato base/ricarica
  Mower_Docked = 0;
  Charging = 0;
  Charge_Detected_MEGA = 0;

  // 1 = Uscita Z1
  if (action == 1) {
    Blade_Override = 1;
    Exit_Zone = 1;
    Track_Wire_Itterations = Track_Wire_Zone_1_Cycles;
    Manouver_Exit_To_Zone_X();
    return;
  }

  // 2 = Uscita Z2
  if (action == 2) {
    Blade_Override = 1;
    Exit_Zone = 2;
    Track_Wire_Itterations = Track_Wire_Zone_2_Cycles;
    Manouver_Exit_To_Zone_X();
    return;
  }

  // 3 = Taglia sul filo
  if (action == 3) {
    Blade_Override = 1;
    Exit_Zone = 3;
    Track_Wire_Itterations = Track_Wire_Zone_3_Cycles;
    Manouver_Exit_To_Zone_X();
    return;
  }

  // 4 = Partenza rapida
  if (action == 4) {
    Blade_Override = 1;
    Manouver_Start_Mower();
    return;
  }

  // 5 = Custom
  if (action == 5) {
    Blade_Override = 1;
    Exit_Zone = 1;
    Track_Wire_Itterations = 50;
    Manouver_Exit_To_Zone_X();
    return;
  }
}
// ===========================================================================
// ALLARMI
// ===========================================================================

void Activate_Alarms() {
  byte hr, mn;

  if (Clock_use == 0) {
    Time t = rtc.time();
    hr = t.hr;
    mn = t.min;
  } else {
    hr = Get_RTC_Hour();
    mn = Get_RTC_Minute();
  }

  if (Alarm_1_ON == 1 && hr == Alarm_1_Hour && mn == Alarm_1_Minute) {
    Serial.println(F("ALARM 1"));
    delay(2000);
    Execute_Timer_Action(Alarm_1_Action);
  }

  if (Alarm_2_ON == 1 && hr == Alarm_2_Hour && mn == Alarm_2_Minute) {
    Serial.println(F("ALARM 2"));
    delay(2000);
    Execute_Timer_Action(Alarm_2_Action);
  }

  if (Alarm_3_ON == 1 && hr == Alarm_3_Hour && mn == Alarm_3_Minute) {
    Serial.println(F("ALARM 3"));
    delay(2000);
    Execute_Timer_Action(Alarm_3_Action);
  }

  if (Alarm_4_ON == 1 && hr == Alarm_4_Hour && mn == Alarm_4_Minute) {
    Serial.println(F("ALARM 4"));
    delay(2000);
    Execute_Timer_Action(Alarm_4_Action);
  }

  if (Alarm_5_ON == 1 && hr == Alarm_5_Hour && mn == Alarm_5_Minute) {
    Serial.println(F("ALARM 5"));
    delay(2000);
    Execute_Timer_Action(Alarm_5_Action);
  }

  if (Alarm_6_ON == 1 && hr == Alarm_6_Hour && mn == Alarm_6_Minute) {
    Serial.println(F("ALARM 6"));
    delay(2000);
    Execute_Timer_Action(Alarm_6_Action);
  }
}

// Controlla se il tempo di taglio programmato è scaduto
void Check_Timed_Mow() {
  if (Alarm_Timed_Mow_ON == 1) {
    byte hr = Get_RTC_Hour();
    byte mn = Get_RTC_Minute();
    byte alarm_hr = Alarm_Timed_Mow_Hour % 24;

    if ((hr == alarm_hr) && (mn == Alarm_Timed_Mow_Minute)) {
      Serial.println(F("Timed Mow Complete"));
      delay(2000);
      if (Use_Charging_Station == 1) Manouver_Go_To_Charging_Station();
      if (Use_Charging_Station == 0) Manouver_Park_The_Mower_Low_Batt();
    }
  }
}

// Stampa sul seriale gli allarmi attivi
void Display_Next_Alarm() {
  if (Alarm_1_ON == 1) { Serial.print(F("|Alarm 1:")); Serial.print(Alarm_1_Hour); Serial.print(F(":")); if (Alarm_1_Minute < 10) Serial.print("0"); Serial.print(Alarm_1_Minute); Serial.print("|"); }
  if (Alarm_1_ON == 0) Serial.print(F("|Alarm 1 OFF"));

  if (Alarm_2_ON == 1) { Serial.print(F("|Alarm 2:")); Serial.print(Alarm_2_Hour); Serial.print(F(":")); if (Alarm_2_Minute < 10) Serial.print("0"); Serial.print(Alarm_2_Minute); Serial.print("|"); }
  if (Alarm_2_ON == 0) Serial.print(F("|Alarm 2 OFF"));

  if (Alarm_3_ON == 1) { Serial.print(F("|Alarm 3:")); Serial.print(Alarm_3_Hour); Serial.print(F(":")); if (Alarm_3_Minute < 10) Serial.print("0"); Serial.print(Alarm_3_Minute); Serial.print("|"); }
  if (Alarm_3_ON == 0) Serial.print(F("|Alarm 3 OFF"));

  if (Alarm_4_ON == 1) { Serial.print(F("|Alarm 4:")); Serial.print(Alarm_4_Hour); Serial.print(F(":")); if (Alarm_4_Minute < 10) Serial.print("0"); Serial.print(Alarm_4_Minute); Serial.print("|"); }
  if (Alarm_4_ON == 0) Serial.print(F("|Alarm 4 OFF"));

  if (Alarm_5_ON == 1) { Serial.print(F("|Alarm 5:")); Serial.print(Alarm_5_Hour); Serial.print(F(":")); if (Alarm_5_Minute < 10) Serial.print("0"); Serial.print(Alarm_5_Minute); Serial.print("|"); }
  if (Alarm_5_ON == 0) Serial.print(F("|Alarm 5 OFF"));

  if (Alarm_6_ON == 1) { Serial.print(F("|Alarm 6:")); Serial.print(Alarm_6_Hour); Serial.print(F(":")); if (Alarm_6_Minute < 10) Serial.print("0"); Serial.print(Alarm_6_Minute); Serial.print("|"); }
  if (Alarm_6_ON == 0) Serial.print(F("|Alarm 6 OFF"));
}

void Manage_Alarms() {
  Alarm_Timed_Mow_ON = 0;
  if (Alarm_1_Repeat == 0) Alarm_1_ON = 0;
  if (Alarm_2_Repeat == 0) Alarm_2_ON = 0;
  if (Alarm_3_Repeat == 0) Alarm_3_ON = 0;
  if (Alarm_4_Repeat == 0) Alarm_4_ON = 0;
  if (Alarm_5_Repeat == 0) Alarm_5_ON = 0;
  if (Alarm_6_Repeat == 0) Alarm_6_ON = 0;
}
