void Reset_After_Turn() {
  Bumper = 0;
  Wheel_Blocked = 0;
  Wheel_Blocked_Count = 0;
  Sonar_Hit = 0;
  Outside_Wire = 0;

  Loop_Cycle_Mowing = 0;

  distance1 = 999;
  distance2 = 999;
  distance3 = 999;

  Sonar_Hit_1_Total = 0;
  Sonar_Hit_2_Total = 0;
  Sonar_Hit_3_Total = 0;

  Compass_Heading_Locked = 0;
  GYRO_Heading_Locked = 0;
  Compass_Steering_Status = 0;

  // Dopo la rotazione: nuova direzione = nuovo target
  Get_GYRO_Reading();
  targetHeading = Gyro_Heading;

  // Reset PID rettilineo
  pid_integral = 0;
  pid_lastError = 0;
  lastTime = millis();

  // Reset PID spirale
  Spiral_PID_Integral = 0;
  Spiral_PID_LastError = 0;
  Spiral_PID_Reset_Required = true;

  analogWrite(ENAPin, 0);
  analogWrite(ENBPin, 0);

  // Reset filtro sicurezza MPU dopo manovra
  MPU_Tip_Hits = 0;
  MPU_Pitch_Filtered = 0;
  MPU_Roll_Filtered = 0;
  Last_MPU_Safety_Check = millis();

  lcd.clear();
}
