// =====================================================
// RESET PID SPIRALE
// =====================================================
void Reset_Spiral_PID() {
  Spiral_PID_Integral = 0;
  Spiral_PID_LastError = 0;
  Spiral_PID_Reset_Required = false;
}


// =====================================================
// RESET INTEGRATORE GYRO
// =====================================================
void Reset_Gyro_Heading_Integrator() {
  Gyro_Heading = 0;
  lastTime = millis();
}


// =====================================================
// PID SU VELOCITÀ ANGOLARE
// targetYawRate e currentYawRate in centesimi di grado/sec
// =====================================================
int Compute_Spiral_PID(long targetYawRate, long currentYawRate) {

  long error = targetYawRate - currentYawRate;

  Spiral_PID_Integral += error;
  Spiral_PID_Integral = constrain(Spiral_PID_Integral, -8000, 8000);

  long derivative = error - Spiral_PID_LastError;
  Spiral_PID_LastError = error;

  long output =
      (error / 35L) +
      (Spiral_PID_Integral / 1600L) +
      (derivative / 55L);

  output = constrain(output, -80, 80);

  return (int)output;
}


// =====================================================
// PATTERN TAGLIO A SPIRALE CON GYRO Z
//
// Spiral_Mow:
// 1 = spirale destra
// 2 = spirale sinistra
// 3 = linea retta
// =====================================================
void Pattern_Mow_Spirals() {

  // Parte stretta e poi si allarga
  int End_Linking   = 4;     // tratto dritto iniziale molto breve
  int End_Spiral_1  = End_Linking  + 18;
  int End_Spiral_2  = End_Spiral_1 + 20;
  int End_Spiral_3  = End_Spiral_2 + 24;
  int End_Spiral_4  = End_Spiral_3 + 28;
  int End_Spiral_5  = End_Spiral_4 + 30;
  int End_Spiral_6  = End_Spiral_5 + 42;
  int End_Spiral_7  = End_Spiral_6 + 44;

  if (Spiral_Mow < 1 || Spiral_Mow > 3) return;

  if (Spiral_PID_Reset_Required) {
    Reset_Spiral_PID();
    Reset_Gyro_Heading_Integrator();
  }

  Get_GYRO_Reading();

  int pwmRight = PWM_MaxSpeed_RH;
  int pwmLeft  = PWM_MaxSpeed_LH;

  long targetYawRate = 0;
  int baseOffset = 0;
  char spiralStep = ' ';

  // Modalità dritta
  if (Spiral_Mow == 3) {
    int correction = Compute_Spiral_PID(0, gyroZrate);

    pwmRight = PWM_MaxSpeed_RH - correction;
    pwmLeft  = PWM_MaxSpeed_LH + correction;

    pwmRight = constrain(pwmRight, 0, PWM_MaxSpeed_RH);
    pwmLeft  = constrain(pwmLeft, 0, PWM_MaxSpeed_LH);

    analogWrite(ENAPin, pwmRight);
    analogWrite(ENBPin, pwmLeft);

    lcd.setCursor(9,1);
    lcd.print(" |");

    Serial.print(F("Wheel:STRAIGHT|"));
    Serial.print(F("GyroRate:"));
    Serial.print(gyroZrate);
    Serial.print(F("|Corr:"));
    Serial.print(correction);
    Serial.print(F("|PWM_R:"));
    Serial.print(pwmRight);
    Serial.print(F("|PWM_L:"));
    Serial.println(pwmLeft);

    return;
  }

  // Spirale da piccola a grande
  if (Loop_Cycle_Mowing < End_Linking) {
    targetYawRate = 0;
    baseOffset = 0;
    spiralStep = '|';
  }
  else if (Loop_Cycle_Mowing < End_Spiral_1) {
    targetYawRate = 7600;   // molto stretta
    baseOffset = 215;
    spiralStep = '1';
  }
  else if (Loop_Cycle_Mowing < End_Spiral_2) {
    targetYawRate = 5600;
    baseOffset = 170;
    spiralStep = '2';
  }
  else if (Loop_Cycle_Mowing < End_Spiral_3) {
    targetYawRate = 4700;
    baseOffset = 145;
    spiralStep = '3';
  }
  else if (Loop_Cycle_Mowing < End_Spiral_4) {
    targetYawRate = 4000;
    baseOffset = 125;
    spiralStep = '4';
  }
  else if (Loop_Cycle_Mowing < End_Spiral_5) {
    targetYawRate = 3300;
    baseOffset = 105;
    spiralStep = '5';
  }
  else if (Loop_Cycle_Mowing < End_Spiral_6) {
    targetYawRate = 3000;
    baseOffset = 95;
    spiralStep = '6';
  }
  else if (Loop_Cycle_Mowing < End_Spiral_7) {
    targetYawRate = 2200;
    baseOffset = 75;
    spiralStep = '7';
  }
  else if (Loop_Cycle_Mowing < Spiral_Exit_Cycles) {
    targetYawRate = 0;
    baseOffset = 0;
    spiralStep = 'X';
  }
  else {
    return;
  }

  // spirale sinistra = yaw negativo
  if (Spiral_Mow == 2) {
    targetYawRate = -targetYawRate;
  }

  int correction = Compute_Spiral_PID(targetYawRate, gyroZrate);

  // Curva forte: la ruota interna viene frenata molto
  if (targetYawRate == 0) {
    pwmRight = PWM_MaxSpeed_RH - correction;
    pwmLeft  = PWM_MaxSpeed_LH + correction;
  }
  else {
    if (Spiral_Mow == 1) {
      // DX interna
      pwmRight = PWM_MaxSpeed_RH - baseOffset - correction;
      pwmLeft  = PWM_MaxSpeed_LH + (correction / 3);
    }
    else {
      // SX interna
      pwmRight = PWM_MaxSpeed_RH - (correction / 3);
      pwmLeft  = PWM_MaxSpeed_LH - baseOffset + correction;
    }
  }

  pwmRight = constrain(pwmRight, 0, PWM_MaxSpeed_RH);
  pwmLeft  = constrain(pwmLeft, 0, PWM_MaxSpeed_LH);

  analogWrite(ENAPin, pwmRight);
  analogWrite(ENBPin, pwmLeft);

  Serial.print(F("Wheel:CIRCLE|"));
  Serial.print(F("Dir:"));
  if (Spiral_Mow == 1) Serial.print(F("DX|"));
  else                 Serial.print(F("SX|"));

  Serial.print(F("Loop:"));
  Serial.print(Loop_Cycle_Mowing);
  Serial.print(F("|Step:"));
  Serial.print(spiralStep);
  Serial.print(F("|TargetYaw:"));
  Serial.print(targetYawRate);
  Serial.print(F("|GyroRate:"));
  Serial.print(gyroZrate);
  Serial.print(F("|Corr:"));
  Serial.print(correction);
  Serial.print(F("|Base:"));
  Serial.print(baseOffset);
  Serial.print(F("|PWM_R:"));
  Serial.print(pwmRight);
  Serial.print(F("|PWM_L:"));
  Serial.println(pwmLeft);

  lcd.setCursor(9,1);
  if (Spiral_Mow == 1) lcd.print("DX");
  else                 lcd.print("SX");
  lcd.print(spiralStep);
}


void Pattern_Mow_Parallel() {
  
  int Turn_90_Delay_LH        = 500 ;      // regola questo numero in modo che il tagliaerba giri di 90 ° a sinistra
  int Turn_90_Delay_RH        = 500 ;      // regola questo numero in modo che il tagliaerba giri di 90 ° a destra
  int Move_to_next_line_delay = 500 ;      // distanza tra le linee
  int Line_Length_Cycles      = 25 ;        // lunghezza del filo falciato
  int Parallel_Compass_Assist = 1 ;         // la bussola cerca di mantenere dritta la linea falciata
  int Turning_Compass_Assist  = 0 ;         // la bussola aiuta a ruotare il tosaerba di 90 ° ad ogni angolo - ANCORA NON FUNZIONA !!!
       


// se la lunghezza della linea non è stata raggiunta, continua ad andare dritto.
  if (Loop_Cycle_Mowing < Line_Length_Cycles)  {
    SetPins_ToGoForwards();

    // Utilizzare la bussola assistita per mantenere il tosaerba in linea retta, si spera parallela all'ultima
    if (Parallel_Compass_Assist == 1) {  
        
     if (Loop_Cycle_Mowing < 3) {
        if ((Compass_Heading_Hold_Enabled == 1 ) && (Compass_Activate == 1 )) {          // usa la funzione di blocco dell'intestazione per il taglio parallelo
           Get_Compass_Reading ();                                                      // Ottiene l'ultima lettura della bussola
           Heading_Lock = Compass_Heading_Degrees;                                     // salva questa lettura della bussola nel blocco della direzione
           Compass_Heading_Locked = 1 ;                                                 // Attiva la funzione di blocco della direzione
           Compass_Last = Heading_Lock;
           Motor_Action_Go_Full_Speed();
           }
        }
    
     if (Loop_Cycle_Mowing >= 3) {
        if ((Compass_Heading_Hold_Enabled == 1) && (Compass_Activate == 1)) {            // se il tagliaerba sta tracciando utilizzando la bussola sterza qui
          if ( (Loop_Cycle_Mowing % 2) == 0 ) {
          Get_Compass_Reading(); 
          Calculate_Compass_Wheel_Compensation();
          Motor_Action_Dynamic_PWM_Steering();              // Rimuove la funzione di velocità massima se il tagliaerba sta cercando di mantenere la direzione della bussola.
          Print_LCD_Parallel_Mowing();
          Serial.print(F("C-Lock:ON_"));
          Serial.print("|");
          }
        }
     }
    }
     
    // Nessun utilizzo della bussola assistita
    if (Parallel_Compass_Assist == 0) {
        Motor_Action_Go_Full_Speed();
        Serial.println("Compass not activated in the settings");
       }
    }

// se la lunghezza della linea è stata raggiunta, girarsi.
  if (Loop_Cycle_Mowing > Line_Length_Cycles) {
    Motor_Action_Stop_Motors();
    delay(300);
    
    // Gira di 90°
    if (Leg == 1) {
      SetPins_ToTurnLeft();
      Motor_Action_Go_Full_Speed();
      delay(Turn_90_Delay_LH);
      Get_Compass_Reading(); 
    }
    if (Leg == 2) {
      SetPins_ToTurnRight();
      Motor_Action_Go_Full_Speed();
      delay(Turn_90_Delay_RH); 
      Get_Compass_Reading(); 
      }

    Motor_Action_Stop_Motors();
    delay(300);
    
    // Vai alla riga successiva
    SetPins_ToGoForwards();
    Motor_Action_Go_Full_Speed();
    delay(Move_to_next_line_delay);
    Get_Compass_Reading(); 
    Motor_Action_Stop_Motors();
    delay(300);
    
    // Ruota la finale di 90 ° per affrontare la direzione parallela successiva utilizzando solo i tempi indicati sulle ruote sinistra e destra
    // questo darà una svolta innaczrate ma viene eseguito stabkle
    if (Turning_Compass_Assist  == 0) {
      if (Leg == 1) {
        SetPins_ToTurnLeft();
        Motor_Action_Go_Full_Speed();
        delay(Turn_90_Delay_LH);
        Get_Compass_Reading(); 
        Motor_Action_Stop_Motors();
      }
      if (Leg == 2) {
        SetPins_ToTurnRight();
        Motor_Action_Go_Full_Speed();
        delay(Turn_90_Delay_RH); 
        Get_Compass_Reading(); 
        Motor_Action_Stop_Motors();
        }
      }

    //Regola la direzione finale del tosaerba utilizzando la funzione di rotazione della bussola
    if (Turning_Compass_Assist  == 1) {
      
    
      // Imposta i gradi della bussola di destinazione a 180 ° dall'ultima riga
      Compass_Target = Heading_Lock + 180;
      if (Compass_Target > 360) (Compass_Target = Compass_Target - 360);

      
      if (Leg == 1) {
        SetPins_ToTurnLeft();
        Motor_Action_Go_Full_Speed();
        delay(Turn_90_Delay_LH);
        Motor_Action_Stop_Motors();
        Get_Compass_Reading(); 
        delay(500);
        lcd.clear();
        lcd.print("Turn Assist");
        lcd.setCursor(0,1);
        lcd.print("Target");
        lcd.print(Compass_Target);
        delay(1000);
        lcd.clear();
        Turn_To_Compass_Heading();
        lcd.clear();
      }
      if (Leg == 2) {
        SetPins_ToTurnRight();
        Motor_Action_Go_Full_Speed();
        delay(Turn_90_Delay_RH); 
        Motor_Action_Stop_Motors();
        Get_Compass_Reading(); 
        delay(500);
        lcd.clear();
        lcd.print("Turn Assist");
        lcd.setCursor(0,1);
        lcd.print("Target");
        lcd.print(Compass_Target);
        delay(1000);
        lcd.clear();
        Turn_To_Compass_Heading();
        lcd.clear();
        }
      }
    
    Motor_Action_Stop_Motors();
    delay(300);
    SetPins_ToGoForwards();


    Loop_Cycle_Mowing   = 0;          // Reimposta il contatore del loop
    lcd.setCursor(13, 1);
    lcd.print("   ");
    Leg = Leg + 1;                    // Fa avanzare la gamba in modo che il tosaerba giri nella direzione opposta.
    if (Leg > 2) Leg = 1;             // Mantiene la variabile di gamba su 1 o 2
     
    }

  
}

    
