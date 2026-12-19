void Motor_Action_Go_Mowing_Speed() {
  if (Safety_Check_MPU_Immediate()) return;

  if (MAG_Speed_Adjustment == 0) Motor_Action_Go_Full_Speed();

  if (MAG_Speed_Adjustment == 1) {
    if (MAG_Now >= Slow_Speed_MAG) Motor_Action_Go_Full_Speed();
    if (MAG_Now < Slow_Speed_MAG)  Motor_Action_Go_Slow_Speed();
  }
}

void Motor_Action_Go_Full_Speed() {
  if (Safety_Check_MPU_Immediate()) return;

  analogWrite(ENAPin, PWM_MaxSpeed_RH);
  analogWrite(ENBPin, PWM_MaxSpeed_LH);
  Serial.print(F("Wheel:FULL|"));
}

void Motor_Action_Go_Slow_Speed() {
  if (Safety_Check_MPU_Immediate()) return;

  analogWrite(ENAPin, PWM_Slow_Speed_RH);
  analogWrite(ENBPin, PWM_Slow_Speed_LH);
  Serial.print(F("Wheel:SLOW|"));
}

void Motor_Action_Max_Slow_Speed() {
  if (Safety_Check_MPU_Immediate()) return;

  analogWrite(ENAPin, PWM_Max_Slow_Speed_RH);
  analogWrite(ENBPin, PWM_Max_Slow_Speed_LH);
  Serial.print(F("Wheel:MAX_SLOW|"));
}

void Motor_Action_Max_Slow_Speed_2() {
  if (Safety_Check_MPU_Immediate()) return;

  analogWrite(ENAPin, PWM_Max_Slow_Speed_2_RH);
  analogWrite(ENBPin, PWM_Max_Slow_Speed_2_LH);
  Serial.print(F("Wheel:MAX_SLOW|"));
}

void Motor_Action_Max_Slow_Speed_3() {
  if (Safety_Check_MPU_Immediate()) return;

  analogWrite(ENAPin, PWM_Max_Slow_Speed_3_RH);
  analogWrite(ENBPin, PWM_Max_Slow_Speed_3_LH);
  Serial.print(F("Wheel:MAX_SLOW|"));
}

void Motor_Action_Go_Track_Speed() {
  if (Safety_Check_MPU_Immediate()) return;

  analogWrite(ENAPin, PWM_TrackSpeed_RH);
  analogWrite(ENBPin, PWM_TrackSpeed_LH);
  Serial.print(F("Wheel:TRACK|"));
}

void Motor_Action_GoFullSpeed_Out_Garage() {
  if (Safety_Check_MPU_Immediate()) return;

  analogWrite(ENAPin, PWM_Max_Slow_Speed_4_RH);
  analogWrite(ENBPin, PWM_Max_Slow_Speed_4_LH);
  Serial.print(F("Wheel:SLOW|"));
}


// Rampa di Accelerazione / Crociera / Decelerazione per inversioni e manovre
void Motor_Action_Go_Accel(unsigned long durataTotale, float percentualeAccel = 0.4, float percentualeDecel = 0.4) {

  if (Safety_Check_MPU_Immediate()) {
    Motor_Action_Stop_Motors();
    Motor_Action_Stop_Spin_Blades_Immediate();
    return;
  }

  unsigned long durataAccel = durataTotale * percentualeAccel;
  unsigned long durataDecel = durataTotale * percentualeDecel;

  if (durataAccel + durataDecel > durataTotale) {
    durataAccel = durataTotale / 2;
    durataDecel = durataTotale / 2;
  }

  unsigned long durataCrociera = durataTotale - durataAccel - durataDecel;

  int stepsAccel = max(PWM_Max_Slow_Speed_2_RH, PWM_Max_Slow_Speed_2_LH);
  if (stepsAccel < 1) stepsAccel = 1;

  int stepsDecel = stepsAccel;

  unsigned long delayPerStepAccel = durataAccel / stepsAccel;
  unsigned long delayPerStepDecel = durataDecel / stepsDecel;

  if (delayPerStepAccel < 1) delayPerStepAccel = 1;
  if (delayPerStepDecel < 1) delayPerStepDecel = 1;

  // Accelerazione
  for (int i = 0; i <= stepsAccel; i++) {

    if (Safety_Check_MPU_Immediate()) {
      Motor_Action_Stop_Motors();
      Motor_Action_Stop_Spin_Blades_Immediate();
      return;
    }

    int currentRH = min(i, PWM_Max_Slow_Speed_2_RH);
    int currentLH = min(i, PWM_Max_Slow_Speed_2_LH);

    analogWrite(ENAPin, currentRH);
    analogWrite(ENBPin, currentLH);

    if (Safety_Delay(delayPerStepAccel)) {
      Motor_Action_Stop_Motors();
      Motor_Action_Stop_Spin_Blades_Immediate();
      return;
    }
  }

  // Crociera
  analogWrite(ENAPin, PWM_Max_Slow_Speed_2_RH);
  analogWrite(ENBPin, PWM_Max_Slow_Speed_2_LH);

  if (Safety_Delay(durataCrociera)) {
    Motor_Action_Stop_Motors();
    Motor_Action_Stop_Spin_Blades_Immediate();
    return;
  }

  // Decelerazione
  for (int i = stepsDecel; i >= 0; i--) {

    if (Safety_Check_MPU_Immediate()) {
      Motor_Action_Stop_Motors();
      Motor_Action_Stop_Spin_Blades_Immediate();
      return;
    }

    int currentRH = min(i, PWM_Max_Slow_Speed_2_RH);
    int currentLH = min(i, PWM_Max_Slow_Speed_2_LH);

    analogWrite(ENAPin, currentRH);
    analogWrite(ENBPin, currentLH);

    if (Safety_Delay(delayPerStepDecel)) {
      Motor_Action_Stop_Motors();
      Motor_Action_Stop_Spin_Blades_Immediate();
      return;
    }
  }
}


// Rampa dolce fino alla velocità di taglio
static bool      g_softStartActive = false;
static uint32_t  g_softStartT0     = 0;
static uint32_t  g_softStartDur    = 0;
static uint8_t   g_targetRH        = 0;
static uint8_t   g_targetLH        = 0;

void Motor_Action_SoftStart_To_Mow(unsigned long durata_ms) {
  if (Safety_Check_MPU_Immediate()) {
    g_softStartActive = false;
    Motor_Action_Stop_Motors();
    Motor_Action_Stop_Spin_Blades_Immediate();
    return;
  }

  if (!g_softStartActive) {
    g_targetRH = PWM_MaxSpeed_RH;
    g_targetLH = PWM_MaxSpeed_LH;

    if (durata_ms == 0 || (g_targetRH == 0 && g_targetLH == 0)) {
      analogWrite(ENAPin, g_targetRH);
      analogWrite(ENBPin, g_targetLH);
      return;
    }

    g_softStartActive = true;
    g_softStartT0     = millis();
    g_softStartDur    = durata_ms;

    analogWrite(ENAPin, 0);
    analogWrite(ENBPin, 0);
    Serial.print(F("Wheel:SOFT_START_BEGIN|"));
    return;
  }

  uint32_t elapsed = millis() - g_softStartT0;

  if (elapsed >= g_softStartDur) {
    analogWrite(ENAPin, g_targetRH);
    analogWrite(ENBPin, g_targetLH);
    g_softStartActive = false;
    Serial.print(F("Wheel:SOFT_START_END|"));
    return;
  }

  uint8_t currRH, currLH;

#if SOFTSTART_EASE_QUAD
  uint64_t e  = (uint64_t)elapsed;
  uint64_t d  = (uint64_t)g_softStartDur;
  uint64_t pN = e * e;
  uint64_t pD = d * d;

  currRH = (uint8_t)(((uint64_t)g_targetRH * pN) / pD);
  currLH = (uint8_t)(((uint64_t)g_targetLH * pN) / pD);
#else
  currRH = (uint8_t)(((uint32_t)g_targetRH * elapsed) / g_softStartDur);
  currLH = (uint8_t)(((uint32_t)g_targetLH * elapsed) / g_softStartDur);
#endif

  analogWrite(ENAPin, currRH);
  analogWrite(ENBPin, currLH);
}

bool Motor_Action_SoftStart_IsActive() {
  return g_softStartActive;
}


// Rampa di accelerazione per le rotazioni
void Motor_Action_Go_Accel_Turn() {
  for (int i = 0; i < 255; i++) {

    if (Safety_Check_MPU_Immediate()) {
      Motor_Action_Stop_Motors();
      Motor_Action_Stop_Spin_Blades_Immediate();
      return;
    }

    analogWrite(ENAPin, i);
    analogWrite(ENBPin, i);

    if (Safety_Delay(2)) {
      Motor_Action_Stop_Motors();
      Motor_Action_Stop_Spin_Blades_Immediate();
      return;
    }
  }
}


// Utilizzato per far girare il tosaerba
void Motor_Action_Turn_Speed() {
  if (Safety_Check_MPU_Immediate()) return;

  if (Accel_Speed_Adjustment == 0) {
    analogWrite(ENAPin, PWM_MaxSpeed_RH - Turn_Adjust);
    analogWrite(ENBPin, PWM_MaxSpeed_LH - Turn_Adjust);
  }
  else if (Accel_Speed_Adjustment == 1) {
    Motor_Action_Go_Accel_Turn();
  }
}


void SetPins_ToGoForwards() {
  if (Safety_Check_MPU_Immediate()) return;

  digitalWrite(IN1Pin, LOW);
  digitalWrite(IN2Pin, HIGH);
  digitalWrite(IN3Pin, LOW);
  digitalWrite(IN4Pin, HIGH);
  Serial.print(F("Wheel:For|"));
}


void SetPins_ToGoBackwards() {
  if (Safety_Check_MPU_Immediate()) return;

  digitalWrite(IN1Pin, HIGH);
  digitalWrite(IN2Pin, LOW);
  digitalWrite(IN3Pin, HIGH);
  digitalWrite(IN4Pin, LOW);
  Serial.print(F("Wheel:Rev|"));

  Safety_Delay(20);
}


void Motor_Action_Stop_Motors() {
  analogWrite(ENAPin, 0);
  digitalWrite(IN1Pin, LOW);
  digitalWrite(IN2Pin, LOW);

  analogWrite(ENBPin, 0);
  digitalWrite(IN3Pin, LOW);
  digitalWrite(IN4Pin, LOW);

  Serial.print(F("Wheel:OFF|"));
}


void SetPins_ToTurnLeft() {
  if (Safety_Check_MPU_Immediate()) return;

  digitalWrite(IN1Pin, LOW);
  digitalWrite(IN2Pin, HIGH);
  digitalWrite(IN3Pin, HIGH);
  digitalWrite(IN4Pin, LOW);
  Serial.print(F("Wheel:TL_|"));
}


void SetPins_ToTurnRight() {
  if (Safety_Check_MPU_Immediate()) return;

  digitalWrite(IN1Pin, HIGH);
  digitalWrite(IN2Pin, LOW);
  digitalWrite(IN3Pin, LOW);
  digitalWrite(IN4Pin, HIGH);
  Serial.print(F("Wheel:R|"));
}


// Calcola il PWM attivo della lama
byte Get_Blade_PWM_Active() {

  if (millis() - Last_Blade_PWM_Update < 200) {
    return PWM_Blade_Speed_Active;
  }

  Last_Blade_PWM_Update = millis();

  if (Blade_Amp_Sensor_ON == 0) {
    PWM_Blade_Speed_Active = PWM_Blade_Speed;
    return PWM_Blade_Speed_Active;
  }

  if (PWM_Blade_Speed_Min > PWM_Blade_Speed) {
    PWM_Blade_Speed_Min = PWM_Blade_Speed;
  }

  if (Max_Cut_Amps <= 0.0) {
    PWM_Blade_Speed_Active = PWM_Blade_Speed;
    return PWM_Blade_Speed_Active;
  }

  if (CutAmpsFiltered >= Max_Cut_Amps) {
    PWM_Blade_Speed_Active = PWM_Blade_Speed;
    return PWM_Blade_Speed_Active;
  }

  float ratio = CutAmpsFiltered / Max_Cut_Amps;
  if (ratio < 0.0) ratio = 0.0;
  if (ratio > 1.0) ratio = 1.0;

  float pwmRange = PWM_Blade_Speed - PWM_Blade_Speed_Min;
  PWM_Blade_Speed_Active = PWM_Blade_Speed_Min + (byte)(ratio * pwmRange);

  if (PWM_Blade_Speed_Active < PWM_Blade_Speed_Min) PWM_Blade_Speed_Active = PWM_Blade_Speed_Min;
  if (PWM_Blade_Speed_Active > PWM_Blade_Speed)     PWM_Blade_Speed_Active = PWM_Blade_Speed;

  return PWM_Blade_Speed_Active;
}


// Accende il motore taglio erba
void Motor_Action_Spin_Blades() {
  if (Safety_Check_MPU_Immediate()) {
    Motor_Action_Stop_Spin_Blades_Immediate();
    return;
  }

  if (Cutting_Blades_Activate == 1) {

    if (Safety_Delay(20)) return;

#if USE_DRIVER_BTS7960
    digitalWrite(R_EN, HIGH);
    digitalWrite(L_EN, HIGH);

#elif USE_DRIVER_ZS_X11H
    digitalWrite(R_EN, HIGH);
    if (Safety_Delay(10)) return;

    digitalWrite(L_EN, LOW);   // BRAKE disabilitato
    if (Safety_Delay(5)) return;
#endif

    if (Safety_Delay(20)) return;

    analogWrite(RPWM, Get_Blade_PWM_Active());

    if (Safety_Delay(20)) return;

    Serial.print(F("Blades:ON_|"));
    Serial.print(F("BladePWM:"));
    Serial.print(PWM_Blade_Speed_Active);
    Serial.print(F("|"));
  }

  if (Cutting_Blades_Activate == 0) {
    Motor_Action_Stop_Spin_Blades();
  }
}


// Spegne subito il motore lama per interventi di sicurezza
void Motor_Action_Stop_Spin_Blades_Immediate() {
  analogWrite(RPWM, 0);
  PWM_Blade_Speed_Active = 0;

#if USE_DRIVER_BTS7960
  digitalWrite(R_EN, LOW);
  digitalWrite(L_EN, LOW);

#elif USE_DRIVER_ZS_X11H
  // Nessun delay: freno immediato
  digitalWrite(L_EN, HIGH);     // BRAKE attivo
  digitalWrite(R_EN, LOW);      // disabilita direzione/enable se compatibile
#endif

  Serial.print(F("Blades:OFF_SAFE|"));
}


// Spegne il motore taglio erba in modo normale, ma controllato dalla safety
void Motor_Action_Stop_Spin_Blades() {

  if (Safety_Delay(20)) {
    Motor_Action_Stop_Spin_Blades_Immediate();
    return;
  }

#if USE_DRIVER_BTS7960
  digitalWrite(R_EN, LOW);
  digitalWrite(L_EN, LOW);
  PWM_Blade_Speed_Active = 0;

#elif USE_DRIVER_ZS_X11H

  for (int i = PWM_Blade_Speed_Active; i >= 0; i -= 5) {

    if (Safety_Check_MPU_Immediate()) {
      Motor_Action_Stop_Spin_Blades_Immediate();
      return;
    }

    analogWrite(RPWM, i);

    if (Safety_Delay(20)) {
      Motor_Action_Stop_Spin_Blades_Immediate();
      return;
    }
  }

  analogWrite(RPWM, 0);
  PWM_Blade_Speed_Active = 0;

  if (Safety_Delay(100)) {
    Motor_Action_Stop_Spin_Blades_Immediate();
    return;
  }

  digitalWrite(L_EN, HIGH);     // BRAKE attivo
#endif

  if (Safety_Delay(20)) {
    Motor_Action_Stop_Spin_Blades_Immediate();
    return;
  }

  Serial.print(F("Blades:OFF|"));
}


// Sterza il tosaerba in base all'ingresso PID
void Motor_Action_Dynamic_PWM_Steering() {
  if (Safety_Check_MPU_Immediate()) {
    Motor_Action_Stop_Motors();
    Motor_Action_Stop_Spin_Blades_Immediate();
    return;
  }

  analogWrite(ENAPin, PWM_Right);
  analogWrite(ENBPin, PWM_Left);

  Serial.print(F("PWM_R:"));
  Serial.print(PWM_Right);
  Serial.print(F("|"));
  Serial.print(F("PWM_L:"));
  Serial.print(PWM_Left);
  Serial.print(F("|"));
}


int targetHeading = 9000;  // 90.00 gradi scalato x100


// === PID BASATO SUL GYRO ===
void Controllo_PID_Gyro(int headingAttuale) {

  if (Safety_Check_MPU_Immediate()) {
    Motor_Action_Stop_Motors();
    Motor_Action_Stop_Spin_Blades_Immediate();
    return;
  }

  long pid_error = 0;
  long pid_derivative = 0;

  int baseSpeed_L = PWM_MaxSpeed_LH;
  int baseSpeed_R = PWM_MaxSpeed_RH;

  pid_error = headingAttuale - targetHeading;

  if (pid_error > 18000) pid_error -= 36000;
  if (pid_error < -18000) pid_error += 36000;

  pid_integral += pid_error;

  // Anti wind-up
  pid_integral = constrain(pid_integral, -10000, 10000);

  pid_derivative = pid_error - pid_lastError;
  pid_lastError = pid_error;

  long correzione =
    (Kp * pid_error +
     Ki * pid_integral +
     Kd * pid_derivative) / 100;

  int pwmLeft  =
    constrain(baseSpeed_L - correzione, 0, PWM_MaxSpeed_LH);

  int pwmRight =
    constrain(baseSpeed_R + correzione, 0, PWM_MaxSpeed_RH);

  analogWrite(ENAPin, pwmRight);
  analogWrite(ENBPin, pwmLeft);

  Serial.print(F("PID|H:"));
  Serial.print(headingAttuale / 100.0);
  Serial.print(F("|Err:"));
  Serial.println(pid_error / 100.0);
}

// === PID BASATO SUL GYRO - VELOCITA' LENTA RICERCA FILO ===
void Controllo_PID_Gyro2(int headingAttuale) {

  if (Safety_Check_MPU_Immediate()) {
    Motor_Action_Stop_Motors();
    Motor_Action_Stop_Spin_Blades_Immediate();
    return;
  }

  if (GYRO_Heading_Locked == 0) {
    targetHeading = headingAttuale;
    pid_integral = 0;
    pid_lastError = 0;
    GYRO_Heading_Locked = 1;
  }

  long pid_error = 0;
  long pid_derivative = 0;

  int baseSpeed_L = PWM_Max_Slow_Speed_LH;
  int baseSpeed_R = PWM_Max_Slow_Speed_RH;

  pid_error = headingAttuale - targetHeading;

  if (pid_error > 18000) pid_error -= 36000;
  if (pid_error < -18000) pid_error += 36000;

  pid_integral += pid_error;
  pid_integral = constrain(pid_integral, -10000, 10000);

  pid_derivative = pid_error - pid_lastError;
  pid_lastError = pid_error;

  long correzione =
    (Kp * pid_error +
     Ki * pid_integral +
     Kd * pid_derivative) / 100;

  int pwmLeft =
    constrain(baseSpeed_L - correzione, 0, PWM_Max_Slow_Speed_LH);

  int pwmRight =
    constrain(baseSpeed_R + correzione, 0, PWM_Max_Slow_Speed_RH);

  analogWrite(ENAPin, pwmRight);
  analogWrite(ENBPin, pwmLeft);

  Serial.print(F("PID2|H:"));
  Serial.print(headingAttuale / 100.0);
  Serial.print(F("|T:"));
  Serial.print(targetHeading / 100.0);
  Serial.print(F("|Err:"));
  Serial.print(pid_error / 100.0);
  Serial.print(F("|L:"));
  Serial.print(pwmLeft);
  Serial.print(F("|R:"));
  Serial.println(pwmRight);
}
