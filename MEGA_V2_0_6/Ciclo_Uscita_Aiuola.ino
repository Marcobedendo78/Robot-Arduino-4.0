// La logica di Cycles Max decide di quanto deve seguire il filo il tagliaerba se gira attorno a un'aiuola
// Questo è utile se il tosaerba rileva il filo perimetrale di un'aiuola e non riesce più a seguire il filo del perimetro per tornare alla base di ricarica.
   
void Manouver_Cycles_Max() {
  Serial.println("");
  Serial.println(F("Loop Cycle at Max"));
  Serial.println("");

  // Stop immediato: questa condizione è di recupero/sicurezza
  Motor_Action_Stop_Spin_Blades_Immediate();
  Motor_Action_Stop_Motors();

  lcd.clear();
  Print_Cycles_Max_LCD();

  if (Safety_Delay(2000)) return;

  if (CCW_Tracking_To_Start == 1) {
    Motor_Action_Stop_Motors();

    if (Safety_Check_MPU_Immediate()) return;

    SetPins_ToTurnLeft();
    Motor_Action_Max_Slow_Speed();

    if (Safety_Delay(800)) return;

    Motor_Action_Stop_Motors();

    if (Safety_Delay(2000)) return;

    lcd.clear();

    if (Safety_Check_MPU_Immediate()) return;

    Manouver_Go_To_Charging_Station_2();
    return;
  }

  if (CW_Tracking_To_Start == 1) {
    Motor_Action_Stop_Motors();

    if (Safety_Check_MPU_Immediate()) return;

    SetPins_ToTurnRight();
    Motor_Action_Max_Slow_Speed();

    if (Safety_Delay(800)) return;

    Motor_Action_Stop_Motors();

    if (Safety_Delay(2000)) return;

    lcd.clear();

    if (Safety_Check_MPU_Immediate()) return;

    Manouver_Go_To_Charging_Station_2();
    return;
  }
}
