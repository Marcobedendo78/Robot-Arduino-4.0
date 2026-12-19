void CalibraGyroZ() {
  long somma = 0;
  for (int i = 0; i < 500; i++) {
    Wire.beginTransmission(MPU_addr);
    Wire.write(0x47); // GYRO_ZOUT_H
    Wire.endTransmission(false);
    Wire.requestFrom(MPU_addr, 2, true);
    int16_t z = Wire.read() << 8 | Wire.read();
    somma += z;
    delay(2);
  }
  gyroBias = somma / 500;
  Serial.print(F("Bias GYRO Z calcolato: "));
  Serial.println(gyroBias);
}


// → Rotazione su asse Z
void Get_GYRO_Reading() {
  Wire.beginTransmission(MPU_addr);
  Wire.write(0x3B);
  Wire.endTransmission(true);
  Wire.requestFrom(MPU_addr, 14, true);

  if (Wire.available() == 14) {
    // Legge anche accelerometro: serve alla sicurezza ribaltamento/sollevamento
    AcX = Wire.read() << 8 | Wire.read();
    AcY = Wire.read() << 8 | Wire.read();
    AcZ = Wire.read() << 8 | Wire.read();

    Wire.read(); Wire.read(); // Temp
    Wire.read(); Wire.read(); // GyX
    Wire.read(); Wire.read(); // GyY

    // Legge GyZ
    GyZ = Wire.read() << 8 | Wire.read();

    // Calcola velocità angolare in centesimi di grado al secondo
    gyroZrate = ((long)(GyZ - gyroBias) * 100L) / 131;

    // Calcola intervallo di tempo
    unsigned long now = millis();
    unsigned long deltaTime = now - lastTime;
    lastTime = now;

    // Integra per ottenere la direzione in centesimi di grado
    Gyro_Heading += (gyroZrate * (long)deltaTime) / 1000L;

    // Normalizza l’angolo fra 0 e 35999
    if (Gyro_Heading < 0) Gyro_Heading += 36000;
    if (Gyro_Heading >= 36000) Gyro_Heading -= 36000;

    // Debug opzionale
    Serial.print(F("GyZrate: "));
    Serial.print(gyroZrate / 100); Serial.print('.');
    if (abs(gyroZrate % 100) < 10) Serial.print('0');
    Serial.print(abs(gyroZrate % 100));

    Serial.print(F(" | Gyro Heading: "));
    Serial.print(Gyro_Heading / 100); Serial.print('.');
    if (Gyro_Heading % 100 < 10) Serial.print('0');
    Serial.println(Gyro_Heading % 100);
  }
}
