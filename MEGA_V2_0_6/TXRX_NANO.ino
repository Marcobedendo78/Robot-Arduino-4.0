void Read_Serial1_Nano() {

  String Serial1_RX_Value = "";

  while (Serial1.available() > 0) {

    char recieved = Serial1.read();

    if (recieved != 'Q' && recieved != 'J' && recieved != 'W' && recieved != 'S' && recieved != 'E') {
      Serial1_RX_Value = Serial1_RX_Value + (char)recieved;
    }
    else if (recieved == 'Q') {
      RawValueAmp = Serial1_RX_Value.toInt();
      Serial1_RX_Value = "";
    }
    else if (recieved == 'J') {
      RawValueVolt = Serial1_RX_Value.toInt();
      Serial1_RX_Value = "";
    }
    else if (recieved == 'W') {
      Rain_Detected = Serial1_RX_Value.toInt();
      Serial1_RX_Value = "";
    }
    else if (recieved == 'S') {
      RawWheelAmp = Serial1_RX_Value.toInt();
      Serial1_RX_Value = "";
    }
    else if (recieved == 'E') {
      RawCutAmp = Serial1_RX_Value.toInt();
      Serial1_RX_Value = "";
    }
    else {
      Serial.print(F("No Data Received|"));
    }
  }

  Calculate_Volt_Amp_Charge();
}
