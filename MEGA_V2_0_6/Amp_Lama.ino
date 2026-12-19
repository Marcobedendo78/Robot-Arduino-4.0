void Calculate_Cut_Amps() {
  // Calcola Ampere lama da ACS712 30A
  int mVperAmp = 66;       // ACS712 30A
  int ACSoffset = 2500;
  double VoltageAmp = 0;

  VoltageAmp = (RawCutAmp / 1024.0) * 5000;   // mV
  CutAmps = ((VoltageAmp - ACSoffset) / mVperAmp);

  CutAmps = fabs(CutAmps);                    // assorbimento sempre positivo

  if (CutAmps > 30) CutAmps = 0;              // limite sicurezza plausibile per ACS712 30A

  // Filtro esponenziale semplice
  CutAmpsFiltered = (CutAmpsFiltered * 0.8) + (CutAmps * 0.2);

  Serial.print(F("CA:"));
  Serial.print(CutAmps);
  Serial.print(F("|CAF:"));
  Serial.print(CutAmpsFiltered);
  Serial.print(F("|"));
}

void Check_Cut_Amps() {
  Calculate_Cut_Amps();

  if (CutAmpsFiltered >= Max_Cut_Amps) {
    Blade_Blocked_Count = Blade_Blocked_Count + 1;
  }
  else {
    Blade_Blocked_Count = 0;
  }

  Serial.print(F("BladeCnt:"));
  Serial.print(Blade_Blocked_Count);
  Serial.print(F("|"));
}