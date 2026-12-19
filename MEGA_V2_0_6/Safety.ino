// Sicurezza inclinazione/ribaltamento/sollevamento con MPU6050
// Usa AcX/AcY/AcZ aggiornati da Get_GYRO_Reading().

void MPU6050_Check_Tip_Safety() {

  float ax = (float)AcX;
  float ay = (float)AcY;
  float az = (float)AcZ;

  float pitch = atan2(ax, sqrt(ay * ay + az * az)) * 180.0 / PI;
  float roll  = atan2(ay, sqrt(ax * ax + az * az)) * 180.0 / PI;

  pitch = abs(pitch);
  roll  = abs(roll);

  // Filtro software anti-falsi positivi da buche/vibrazioni
  MPU_Pitch_Filtered = 0.90 * MPU_Pitch_Filtered + 0.10 * pitch;
  MPU_Roll_Filtered  = 0.90 * MPU_Roll_Filtered  + 0.10 * roll;

  bool angleDanger =
    (MPU_Pitch_Filtered > MPU_Tip_Angle) ||
    (MPU_Roll_Filtered  > MPU_Tip_Angle);

  // Modulo accelerazione: circa 16384 = 1g su MPU6050 a +/-2g
  float accNorm = sqrt(ax * ax + ay * ay + az * az);

  // Controllo Z/lift più filtrato
  bool liftDanger =
    (abs(AcZ) < MPU_Tip_Z_Min) &&
    (accNorm < 12000);

  // ===============================
  // CONTATORI SEPARATI
  // ===============================
  if (angleDanger) {
    MPU_Angle_Hits++;
  } else {
    MPU_Angle_Hits = 0;
  }

  if (liftDanger) {
    MPU_Z_Hits++;
  } else {
    MPU_Z_Hits = 0;
  }

  // ===============================
  // CAUSA STOP
  // ===============================
  if ((MPU_Angle_Hits >= MPU_Angle_Hits_Max) &&
      (MPU_Z_Hits >= MPU_Tip_Hits_Max)) {
    MPU_Stop_Cause = 3;
  }
  else if (MPU_Angle_Hits >= MPU_Angle_Hits_Max) {
    MPU_Stop_Cause = 1;
  }
  else if (MPU_Z_Hits >= MPU_Tip_Hits_Max) {
    MPU_Stop_Cause = 2;
  }
  else {
    MPU_Stop_Cause = 0;
  }

  // ===============================
  // STOP SICUREZZA
  // ===============================
  if (MPU_Stop_Cause != 0) {

    Serial.print(F("TIP/LIFT DETECTED - CAUSE: "));
    Serial.println(MPU_Stop_Cause);

    Motor_Action_Stop_Spin_Blades_Immediate();
    Motor_Action_Stop_Motors();
    Turn_Off_Relay();
    StopLidarMotor();

    Mower_Running = 0;
    Mower_Parked = 0;
    Mower_Docked = 0;
    Mower_Parked_Low_Batt = 0;

    Mower_Error = 1;
    MPU_Tip_Error = 1;

    MPU_Angle_Hits = 0;
    MPU_Z_Hits = 0;

    Error_Buzzer_Played = false;
  }
}


bool Safety_Check_MPU_Immediate() {

  bool safetyActive =
    (Mower_Running == 1) ||
    (Loop_Cycle_Mowing == 111) ||
    (Loop_Cycle_Mowing == 222) ||
    (Tracking_Wire == 1);

  if ((Tip_Safety == 1) && (Mower_Error == 0) && safetyActive) {

    if (millis() - Last_MPU_Safety_Check < 25) {
      return false;
    }

    Last_MPU_Safety_Check = millis();

    Get_GYRO_Reading();
    MPU6050_Check_Tip_Safety();

    if (Mower_Error == 1) {
      return true;
    }
  }

  return false;
}


bool Safety_Delay(unsigned long durata_ms) {

  unsigned long start = millis();

  while (millis() - start < durata_ms) {

    if (Safety_Check_MPU_Immediate()) {
      return true;
    }

    delay(5);
  }

  return false;
}


// Nome mantenuto per compatibilita'
void Compass_Check_Tilt_Angle() {
  Safety_Check_MPU_Immediate();
}


// Vecchio comando mantenuto per il menu BETA
void Calibrate_Compass_Angle() {

  MPU_Angle_Hits = 0;
  MPU_Z_Hits = 0;

  MPU_Tip_Error = 0;
  MPU_Stop_Cause = 0;

  MPU_Pitch_Filtered = 0;
  MPU_Roll_Filtered = 0;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("Test MPU6050"));
  lcd.setCursor(0, 1);
  lcd.print(F("No calibrazione"));

  Serial.println(F("MPU6050 Tip Safety: nessuna calibrazione richiesta"));

  Safety_Delay(1000);

  lcd.clear();
}