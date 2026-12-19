// SENSORS SETTINGS MENU


// Test to displyed on the LCD screen when using the membrane key menus
void Print_LCD_Menu_Sensors(byte LCD_Menu_Sensors) {
  if (LCD_Menu_Sensors == 1)  lcd.print(F("SONAR ON/OFF"));
  if (LCD_Menu_Sensors == 2)  lcd.print(F("Distanza SONAR"));
  if (LCD_Menu_Sensors == 3)  lcd.print(F("Sensib. SONAR"));   
  if (LCD_Menu_Sensors == 4)  lcd.print(F("Batteria Min/Max"));
  if (LCD_Menu_Sensors == 5)  lcd.print(F("Batt Sensibilità"));
  if (LCD_Menu_Sensors == 6)  lcd.print(F("FILO ON/OFF"));   
  if (LCD_Menu_Sensors == 7)  lcd.print(F("PIOGGIA ON/OFF"));
  if (LCD_Menu_Sensors == 8)  lcd.print(F("Sensib. PIOGGIA"));
  if (LCD_Menu_Sensors == 9)  lcd.print(F("WIFI ON/OFF"));
  if (LCD_Menu_Sensors == 10) lcd.print(F("PARAURTI ON/OFF"));
  if (LCD_Menu_Sensors == 11) lcd.print(F("RPLidar ON/OFF"));
  if (LCD_Menu_Sensors == 12)  lcd.print(F("Distanza LIDAR"));
  if (LCD_Menu_Sensors == 13)  lcd.print(F("Orologio RTC"));
  if (LCD_Menu_Sensors == 14)  lcd.print(F("Amp min Charge"));
  if (LCD_Menu_Sensors == 15)  lcd.print(F("MPU Safety"));
  if (LCD_Menu_Sensors == 16)  lcd.print(F("MPU Angolo Max"));
  if (LCD_Menu_Sensors == 17)  lcd.print(F("MPU Soglia Z"));
  if (LCD_Menu_Sensors == 18) lcd.print(F("MPU Hits Max"));
  if (LCD_Menu_Sensors == 19) lcd.print(F("MPU Ang Hits Max"));
  if (LCD_Menu_Sensors == 20) lcd.print(F("COUNT Filo Off"));

  Max_Options_Sensors = 20;
  }


void Print_Membrane_Switch_Input_Sensors() {
     Read_Membrane_Keys();
     Menu_Complete = 1;
     Menu_Mode_Selection = 0;
     Menu_View = 0;

      Serial.println();
      Serial.println(F("Sensors Menu Activated"));
      Menu_Complete_Sensors = false;                                // Menu complete will return to the normal loop
      lcd.clear();
      delay(5);
      
      while (Menu_Complete_Sensors == false) {                      // holds the program in a loop until a selection has been made in the membrane button menu
        if (Menu_View == 0) {
          lcd.setCursor(1,0);
          Print_LCD_Menu_Sensors(1);
          lcd.setCursor(1,1);
          Print_LCD_Menu_Sensors(2);
          }
        // Gets the values again from the keys
        Read_Membrane_Keys();
        delay(100);
             
        if(!Start_Key_X){
          Menu_Complete_Sensors = true;
          Serial.println(F("Start key is pressed"));
          Activate_Menu_Option_Sensors();
          lcd.clear();
          
          }
        if(!Plus_Key_X) {
          Serial.println(F("+ key is pressed"));
          Menu_View = Menu_View - 1;
          Run_Menu_Order_Sensors();
          }
        if(!Minus_Key_X) {
          Menu_View = Menu_View + 1;
          Run_Menu_Order_Sensors();
        }
        if(!Stop_Key_X){
          Serial.println(F("Stop key is pressed"));
          Menu_Complete_Sensors = true;
          lcd.clear();
          lcd.setCursor(0,0);
          lcd.print("Uscita Sensori");
          delay(1000);
          lcd.clear();          
          Menu_Mode_Selection = 0;
          }
      }
    }

    


// Code to scroll the menu and print the menu options in the LCD
 void Run_Menu_Order_Sensors() {
     if (Menu_View > Max_Options_Sensors) Menu_View = Menu_View -1;
     if (Menu_View < 0) Menu_View = Menu_View + 1;      
     Serial.print(F("- key is pressed "));
     lcd.clear();
     lcd.setCursor(1,0);
     Print_LCD_Menu_Sensors(Menu_View);
     lcd.setCursor(1,1);
     Print_LCD_Menu_Sensors(Menu_View + 1);
     lcd.setCursor(0,0);
     lcd.print(">");
     Menu_Mode_Selection = Menu_View;
     Serial.print(F("Menu View : "));
     Serial.print(Menu_View);
     Serial.print(F("| Menu Selection"));
     Serial.println(Menu_Mode_Selection);
     delay(100);
     }

     
// Defines the actions when that option is selected with the keypad.
void Activate_Menu_Option_Sensors() {

     if (Menu_Mode_Selection == 1) {
       // SONAR ON/OFF
     
       int Set = 1;
       Menu_Mode_Selection = 0;
       lcd.clear();
       delay(100);
       lcd.setCursor(0,0);
       lcd.print(F("Attiva SONAR Y/N"));
       lcd.setCursor(0,1);
       lcd.print(F(">S2:"));
       if (Sonar_2_Activate == 1) lcd.print("Y");
       if (Sonar_2_Activate == 0) lcd.print("N");
       lcd.print(F(" S1:"));
       if (Sonar_1_Activate == 1) lcd.print("Y");
       if (Sonar_1_Activate == 0) lcd.print("N");
       lcd.print(F(" S3:"));
       if (Sonar_3_Activate == 1) lcd.print("Y");
       if (Sonar_3_Activate == 0) lcd.print("N");
       delay(2000);

       Menu_Complete_Sensors = false;
       while (Menu_Complete_Sensors == false) {
             Read_Membrane_Keys();
             delay(100);
             //Enter Code Here to Cycle until stop key is pressed.
             if(!Start_Key_X){
             
             if (Set == 3) {
               lcd.clear(); 
               lcd.setCursor(0,0);
               lcd.print(F("SONAR"));
               lcd.setCursor(0,1);
               lcd.print(F("Salva Settaggio"));
               Buzzer_Confirm_Save();
               delay(2000);            
               EEPROM.write(37, 1);
               EEPROM.write(38, Sonar_1_Activate);
               EEPROM.write(39, 1);
               EEPROM.write(40, Sonar_2_Activate);
               EEPROM.write(41, 1);
               EEPROM.write(42, Sonar_3_Activate);
               Menu_Mode_Selection = 0;
               Menu_Complete_Sensors = true;
               }

             
             if (Set == 2) { 
                lcd.clear();
                lcd.setCursor(0,0);
                lcd.print(F("S = Si  N = No"));
                lcd.setCursor(0,1);
                lcd.print(F(" S2:"));
                if (Sonar_2_Activate == 1) lcd.print("S");
                if (Sonar_2_Activate == 0) lcd.print("N");
                lcd.print(F(" S1:"));
                if (Sonar_1_Activate == 1) lcd.print("S");
                if (Sonar_1_Activate == 0) lcd.print("N");
                lcd.print(F(">S3:"));
                if (Sonar_3_Activate == 1) lcd.print("S");
                if (Sonar_3_Activate == 0) lcd.print("N");
                Set = Set + 1;         
               }
            
             if (Set == 1) { 
                lcd.clear();
                lcd.setCursor(0,0);
                lcd.print(F("S = Si  N = No"));
                lcd.setCursor(0,1);
                lcd.print(F(" S2:"));
                if (Sonar_2_Activate == 1) lcd.print("S");
                if (Sonar_2_Activate == 0) lcd.print("N");
                lcd.print(F(">S1:"));
                if (Sonar_1_Activate == 1) lcd.print("S");
                if (Sonar_1_Activate == 0) lcd.print("N");
                lcd.print(F(" S3:"));
                if (Sonar_3_Activate == 1) lcd.print("S");
                if (Sonar_3_Activate == 0) lcd.print("N");
                Set = Set + 1;         
               }
             }

             if (!Plus_Key_X) {
               if (Set == 1) {
                 Sonar_2_Activate = 1;
                 if (Sonar_2_Activate > 1) Sonar_2_Activate == 1;
                 lcd.clear();
                 lcd.setCursor(0,0);
                 lcd.print(F("S = Si  N = No"));
                 lcd.setCursor(0,1);
                 lcd.print(F(">S2:"));
                 if (Sonar_2_Activate == 1) lcd.print("S");
                 if (Sonar_2_Activate == 0) lcd.print("N");
                 lcd.print(F(" S1:"));
                 if (Sonar_1_Activate == 1) lcd.print("S");
                 if (Sonar_1_Activate == 0) lcd.print("N");
                 lcd.print(F(" S3:"));
                 if (Sonar_3_Activate == 1) lcd.print("S");
                 if (Sonar_3_Activate == 0) lcd.print("N");
                 }
               if (Set == 2) {
                 Sonar_1_Activate = 1;
                 if (Sonar_1_Activate > 1) Sonar_1_Activate == 1;
                 lcd.clear();
                 lcd.setCursor(0,0);
                 lcd.print(F("S = Si  N = No"));
                 lcd.setCursor(0,1);
                 lcd.print(F(" S2:"));
                 if (Sonar_2_Activate == 1) lcd.print("S");
                 if (Sonar_2_Activate == 0) lcd.print("N");
                 lcd.print(F(">S1:"));
                 if (Sonar_1_Activate == 1) lcd.print("S");
                 if (Sonar_1_Activate == 0) lcd.print("N");
                 lcd.print(F(" S3:"));
                 if (Sonar_3_Activate == 1) lcd.print("s");
                 if (Sonar_3_Activate == 0) lcd.print("N");
                 }
               if (Set == 3) {
                 Sonar_3_Activate = 1;
                 if (Sonar_3_Activate > 1) Sonar_3_Activate == 1;
                 lcd.clear();
                 lcd.setCursor(0,0);
                 lcd.print(F("S = Si  N = No"));
                 lcd.setCursor(0,1);
                 lcd.print(F(" S2:"));
                 if (Sonar_2_Activate == 1) lcd.print("S");
                 if (Sonar_2_Activate == 0) lcd.print("N");
                 lcd.print(F(" S1:"));
                 if (Sonar_1_Activate == 1) lcd.print("S");
                 if (Sonar_1_Activate == 0) lcd.print("N");
                 lcd.print(F(">S3:"));
                 if (Sonar_3_Activate == 1) lcd.print("S");
                 if (Sonar_3_Activate == 0) lcd.print("N");
                 }
             }
             
             if (!Minus_Key_X) {
               if (Set == 1) {
                 Sonar_2_Activate = 0;
                 if (Sonar_2_Activate < 0) Sonar_2_Activate == 0;
                 lcd.clear();
                 lcd.setCursor(0,0);
                 lcd.print(F("S = Si  N = No"));
                 lcd.setCursor(0,1);
                 lcd.print(F(">S2:"));
                 if (Sonar_2_Activate == 1) lcd.print("S");
                 if (Sonar_2_Activate == 0) lcd.print("N");
                 lcd.print(F(" S1:"));
                 if (Sonar_1_Activate == 1) lcd.print("S");
                 if (Sonar_1_Activate == 0) lcd.print("N");
                 lcd.print(F(" S3:"));
                 if (Sonar_3_Activate == 1) lcd.print("S");
                 if (Sonar_3_Activate == 0) lcd.print("N");
                 }
               if (Set == 2) {
                 Sonar_1_Activate = 0;
                 if (Sonar_1_Activate < 0) Sonar_1_Activate == 0;
                 lcd.clear();
                 lcd.setCursor(0,0);
                 lcd.print(F("S = Si  N = No"));
                 lcd.setCursor(0,1);
                 lcd.print(F(" S2:"));
                 if (Sonar_2_Activate == 1) lcd.print("S");
                 if (Sonar_2_Activate == 0) lcd.print("N");
                 lcd.print(F(">S1:"));
                 if (Sonar_1_Activate == 1) lcd.print("S");
                 if (Sonar_1_Activate == 0) lcd.print("N");
                 lcd.print(F(" S3:"));
                 if (Sonar_3_Activate == 1) lcd.print("S");
                 if (Sonar_3_Activate == 0) lcd.print("N");
                 }
               if (Set == 3) {
                 Sonar_3_Activate = 0;
                 if (Sonar_3_Activate < 0) Sonar_3_Activate == 0;
                 lcd.clear();
                 lcd.setCursor(0,0);
                 lcd.print(F("S = Si  N = No"));
                 lcd.setCursor(0,1);
                 lcd.print(F(" S2:"));
                 if (Sonar_2_Activate == 1) lcd.print("S");
                 if (Sonar_2_Activate == 0) lcd.print("N");
                 lcd.print(F(" S1:"));
                 if (Sonar_1_Activate == 1) lcd.print("S");
                 if (Sonar_1_Activate == 0) lcd.print("N");
                 lcd.print(F(">S3:"));
                 if (Sonar_3_Activate == 1) lcd.print("S");
                 if (Sonar_3_Activate == 0) lcd.print("N");
               }         
           }
     }
     }

     if (Menu_Mode_Selection == 2) {
       // SONAR Distance
       Menu_Mode_Selection = 0;
       lcd.clear();
       delay(500);
       lcd.setCursor(0,0);
       lcd.print(F("Distanza Sonar:"));
       lcd.setCursor(0,1);
       lcd.print(F("Cm = "));
       lcd.print(maxdistancesonar);
       Serial.print(F("Sonar Distnace = :"));
       Serial.println(maxdistancesonar);
       Menu_Complete_Sensors = false;
       while (Menu_Complete_Sensors == false) {
             Read_Membrane_Keys();
             delay(100);
             //Enter Code Here to Cycle until stop key is pressed.
             if(!Start_Key_X){
             Serial.println(F("Settings Saved"));
             Buzzer_Confirm_Save();
             Menu_Complete_Sensors = true;
             lcd.clear();
             lcd.setCursor(0,0);
             lcd.print(F("Cm = "));
             lcd.print(maxdistancesonar);
             lcd.setCursor(0,1);
             lcd.print(F("SALVATO"));
             delay(2000);
             lcd.clear();          
             EEPROM.write(65, 1);
             EEPROM.write(66, maxdistancesonar);   
             Menu_Mode_Selection = 0;
             }
             if (!Plus_Key_X) {
               maxdistancesonar = maxdistancesonar + 1;
               if (maxdistancesonar> 100) maxdistancesonar = 100;
               lcd.clear();
               lcd.setCursor(0,0);
               lcd.print(F("Distanza Sonar:"));
               lcd.setCursor(0,1);
               lcd.print(F("Cm = "));
               lcd.print(maxdistancesonar);
               Serial.print(F("Distan Sonar = :"));
               Serial.println(maxdistancesonar);
               }
             if (!Minus_Key_X) {
               maxdistancesonar = maxdistancesonar - 1;
               if (maxdistancesonar < 10) maxdistancesonar = 10;
               lcd.clear();
               lcd.setCursor(0,0);
               lcd.print(F("Distanza Sonar:"));
               lcd.setCursor(0,1);
               lcd.print(F("Cm = "));
               lcd.print(maxdistancesonar);
               Serial.print(F("Distan Sonar = :"));
               Serial.println(maxdistancesonar);
               }
             
             }
     }



     if (Menu_Mode_Selection == 3) {
       // SONAR Sensitivity
       Menu_Mode_Selection = 0;
       lcd.clear();
       delay(500);
       lcd.setCursor(0,0);
       lcd.print(F("Sensib. Sonar:"));
       lcd.setCursor(0,1);
       lcd.print(F("Hits = "));
       lcd.print(Max_Sonar_Hit);
       Serial.print(F("Sensib Sonar = :"));
       Serial.println(Max_Sonar_Hit);
       Menu_Complete_Sensors = false;
       while (Menu_Complete_Sensors == false) {
             Read_Membrane_Keys();
             delay(100);
             //Enter Code Here to Cycle until stop key is pressed.
             if(!Start_Key_X){
             Serial.println(F("Settings Saved"));
             Buzzer_Confirm_Save();
             Menu_Complete_Sensors = true;
             lcd.clear();
             lcd.setCursor(0,0);
             lcd.print("Hits : ");
             lcd.print(Max_Sonar_Hit);
             lcd.setCursor(0,1);
             lcd.print(F("SALVATO"));
             delay(2000);
             lcd.clear();          
             EEPROM.write(63, 1);
             EEPROM.write(64, Max_Sonar_Hit);   
             Menu_Mode_Selection = 0;
             }
             if (!Plus_Key_X) {
               Max_Sonar_Hit = Max_Sonar_Hit + 1;
               if (Max_Sonar_Hit> 10) Max_Sonar_Hit = 10;
               lcd.clear();
               lcd.setCursor(0,0); 
               lcd.print(F("Sensib. Sonar:"));
               lcd.setCursor(0,1);
               lcd.print(F("Hits = "));
               lcd.print(Max_Sonar_Hit);
               Serial.print(F("Sensib Sonar = :"));
               Serial.println(Max_Sonar_Hit);
               }
             if (!Minus_Key_X) {
               Max_Sonar_Hit = Max_Sonar_Hit - 1;
               if (Max_Sonar_Hit < 1) Max_Sonar_Hit = 1;
               lcd.clear();
               lcd.setCursor(0,0); 
               lcd.print(F("Sensib. Sonar:"));
               lcd.setCursor(0,1);
               lcd.print(F("Hits = "));
               lcd.print(Max_Sonar_Hit);
               Serial.print(F("Sonar sensitivity = :"));
               Serial.println(Max_Sonar_Hit);
               }
             
             }
     }


     if (Menu_Mode_Selection == 4) {
       // Battery Min Setting
       Menu_Mode_Selection = 0;
       lcd.clear();
       delay(500);
       lcd.setCursor(0,0);
       lcd.print("Volt Batteria Min");
       lcd.setCursor(0,1);
       lcd.print("V = ");
       lcd.print(Battery_Min, 1);
       Serial.print(F("Battery Minimum Volt = :"));
       Serial.println(Battery_Min, 1);
       Menu_Complete_Sensors = false;

       while (Menu_Complete_Sensors == false) {
             Read_Membrane_Keys();
             delay(100);

             // Salva e chiudi (Start premuto)
             if (!Start_Key_X) {
               Serial.println(F("Settings Saved"));
               Buzzer_Confirm_Save();
               Menu_Complete_Sensors = true;
               lcd.clear();
               lcd.setCursor(0,0);
               lcd.print("V = ");
               lcd.print(Battery_Min, 1);
               lcd.setCursor(0,1);
               lcd.print("SALVATO");
               delay(2000);
               lcd.clear();

               EEPROM.write(25, 1);                                 // flag invariato
               int valueToSave = (int)(Battery_Min * 10.0 + 0.5);   // es. 33.6 -> 336
               EEPROM.put(100, valueToSave);                        // salva su 100-101


               Menu_Mode_Selection = 0;
             }

             // Incrementa di 0.1V (Plus premuto)
             if (!Plus_Key_X) {
               Battery_Min = Battery_Min + 0.1f;
               if (Battery_Min > Battery_Max) Battery_Min = Battery_Max;
               // forza arrotondamento al decimo per evitare errori float
               Battery_Min = ((int)(Battery_Min * 10.0 + 0.5)) / 10.0;

               lcd.setCursor(0,1);
               lcd.print("            "); // pulizia riga
               lcd.setCursor(0,1);
               lcd.print("V = ");
               lcd.print(Battery_Min, 1);
               Serial.print(F("Minimum Battery Voltage = :"));
               Serial.println(Battery_Min, 1);
             }

             // Decrementa di 0.1V (Minus premuto)
             if (!Minus_Key_X) {
               Battery_Min = Battery_Min - 0.1f;
               if (Battery_Min < Battery_Nomin) Battery_Min = Battery_Nomin;
               // forza arrotondamento al decimo
               Battery_Min = ((int)(Battery_Min * 10.0 + 0.5)) / 10.0;

               lcd.setCursor(0,1);
               lcd.print("            "); // pulizia riga
               lcd.setCursor(0,1);
               lcd.print("V = ");
               lcd.print(Battery_Min, 1);
               Serial.print(F("Minimum Battery Voltage = :"));
               Serial.println(Battery_Min, 1);
             }
         }
     }



     if (Menu_Mode_Selection == 5) {
       // Battery to Charge Sensitivity
       Menu_Mode_Selection = 0;
       delay(500);
       lcd.clear();
       lcd.setCursor(0,0);
       lcd.print(F("Sensibilità Batt"));
       lcd.setCursor(0,1);
       lcd.print(F("Hits = "));
       lcd.print(Low_Battery_Instances_Chg);
       Serial.print(F("Sensib Batt = :"));
       Serial.println(Low_Battery_Instances_Chg);
       Menu_Complete_Sensors = false;
       while (Menu_Complete_Sensors == false) {
             Read_Membrane_Keys();
             delay(100);
             //Enter Code Here to Cycle until stop key is pressed.
             if(!Start_Key_X){
             Serial.println(F("Settings Saved"));
             Buzzer_Confirm_Save();
             Menu_Complete_Sensors = true;
             lcd.clear();
             lcd.setCursor(0,0);
             lcd.print("Hits : ");
             lcd.print(Low_Battery_Instances_Chg);
             lcd.setCursor(0,1);
             lcd.print(F("SALVATO"));
             delay(2000);
             lcd.clear();          
             EEPROM.write(85, 1);
             EEPROM.write(86, Low_Battery_Instances_Chg);   
             Menu_Mode_Selection = 0;
             }
             if (!Plus_Key_X) {
               Low_Battery_Instances_Chg = Low_Battery_Instances_Chg + 1;
               if (Low_Battery_Instances_Chg> 50) Low_Battery_Instances_Chg = 50;
               lcd.clear();
               lcd.setCursor(0,0); 
               lcd.print(F("Sensibilità Batt"));
               lcd.setCursor(0,1);
               lcd.print(F("Hits = "));
               lcd.print(Low_Battery_Instances_Chg);
               Serial.print(F("Battery sensitivity = :"));
               Serial.println(Low_Battery_Instances_Chg);
               }
             if (!Minus_Key_X) {
               Low_Battery_Instances_Chg = Low_Battery_Instances_Chg - 1;
               if (Low_Battery_Instances_Chg < 1) Low_Battery_Instances_Chg = 1;
               lcd.clear();
               lcd.setCursor(0,0); 
               lcd.print(F("Sensibilità Batt"));
               lcd.setCursor(0,1);
               lcd.print(F("Hits = "));
               lcd.print(Low_Battery_Instances_Chg);
               Serial.print(F("Battery sensitivity = :"));
               Serial.println(Low_Battery_Instances_Chg);
               }
             
             }
     }



   if (Menu_Mode_Selection == 6) {
       // Wire Sensor ON/OFF
       lcd.clear();
       lcd.print(F("Sensore FILO"));
       delay(1000);
       lcd.clear();
       Menu_Mode_Selection = 0;
       lcd.clear();
       lcd.setCursor(0,0);
       lcd.print(F("Sensore FILO"));
       lcd.setCursor(0,1);
       lcd.print(F("Status : "));
       if (Perimeter_Wire_Enabled == 1) lcd.print(F("ON  "));
       if (Perimeter_Wire_Enabled == 0) lcd.print(F("OFF"));
       
       Menu_Complete_Sensors = false;
       while (Menu_Complete_Sensors == false) {
          Read_Membrane_Keys();
          delay(100);
          //Enter Code Here to Cycle until stop key is pressed.
             if(!Start_Key_X){
               Serial.println(F("Wire Sensor ON/OFF Settings Saved"));
               Buzzer_Confirm_Save();
               Menu_Complete_Sensors = true;
               lcd.clear();
               lcd.setCursor(0,0);
               lcd.print(F("Sensore FILO"));
               lcd.setCursor(0,1);
               lcd.print(F("Salvato: "));
               if (Perimeter_Wire_Enabled == 1) lcd.print(F("ON  "));
               if (Perimeter_Wire_Enabled == 0) lcd.print(F("OFF"));
               Serial.print(F("Sensor:"));
               Serial.println(Perimeter_Wire_Enabled);
               delay(2000);
               lcd.clear();          
               EEPROM.write(67 , 1);
               EEPROM.write(68 , Perimeter_Wire_Enabled);
               Menu_Mode_Selection = 0;
               
               }
             if (!Plus_Key_X) {
               lcd.setCursor(0,1);
               lcd.print(F("Stato : "));
               Perimeter_Wire_Enabled = 1;
               lcd.print(F("ON  "));
               Serial.print(F("Sensor:"));
               Serial.println(Perimeter_Wire_Enabled);
               delay(100);
               }
             if (!Minus_Key_X) {
               lcd.setCursor(0,1);
               lcd.print(F("Stato : "));
               Perimeter_Wire_Enabled = 0;
               lcd.print(F("OFF"));
               Serial.print(F("Sensor:"));
               Serial.println(Perimeter_Wire_Enabled);
               delay(100);
               }
     }
     }

   if (Menu_Mode_Selection == 7) {
       // Rain Sensor ON/OFF
       lcd.clear();
       lcd.print(F("Sensore Pioggia"));
       delay(1000);
       lcd.clear();
       Menu_Mode_Selection = 0;
       lcd.clear();
       lcd.setCursor(0,0);
       lcd.print(F("Sensore Pioggia"));
       lcd.setCursor(0,1);
       lcd.print(F("Status : "));
       if (Rain_Sensor_Installed == 1) lcd.print(F("ON  "));
       if (Rain_Sensor_Installed == 0) lcd.print(F("OFF"));
       
       Menu_Complete_Sensors = false;
       while (Menu_Complete_Sensors == false) {
          Read_Membrane_Keys();
          delay(100);
          //Enter Code Here to Cycle until stop key is pressed.
             if(!Start_Key_X){
               Serial.println(F("Rain Sensor ON/OFF Settings Saved"));
               Buzzer_Confirm_Save();
               Menu_Complete_Sensors = true;
               lcd.clear();
               lcd.setCursor(0,0);
               lcd.print(F("Sensore Pioggia"));
               lcd.setCursor(0,1);
               lcd.print(F("Salvato: "));
               if (Rain_Sensor_Installed == 1) lcd.print(F("ON  "));
               if (Rain_Sensor_Installed == 0) lcd.print(F("OFF"));
               Serial.print(F("Sensor:"));
               Serial.println(Rain_Sensor_Installed);
               delay(2000);
               lcd.clear();          
               EEPROM.write(77 , 1);
               EEPROM.write(78 , Rain_Sensor_Installed);
               Menu_Mode_Selection = 0;
               
               }
             if (!Plus_Key_X) {
               lcd.setCursor(0,1);
               lcd.print(F("Status : "));
               Rain_Sensor_Installed = 1;
               lcd.print(F("ON  "));
               Serial.print(F("Sensor:"));
               Serial.println(Rain_Sensor_Installed);
               delay(100);
               }
             if (!Minus_Key_X) {
               lcd.setCursor(0,1);
               lcd.print(F("Status : "));
               Rain_Sensor_Installed = 0;
               lcd.print(F("OFF"));
               Serial.print(F("Sensor:"));
               Serial.println(Rain_Sensor_Installed);
               delay(100);
               }
     }
     }

     if (Menu_Mode_Selection == 8) {
       // Rain Sensitivity
       Menu_Mode_Selection = 0;
       delay(500);
       lcd.clear();
       lcd.setCursor(0,0);
       lcd.print(F("Sensib. Pioggia:"));
       lcd.setCursor(0,1);
       lcd.print(F("Hits = "));
       lcd.print(Rain_Total_Hits_Go_Home);
       Serial.print(F("Sens Pioggia = :"));
       Serial.println(Rain_Total_Hits_Go_Home);
       Menu_Complete_Sensors = false;
       while (Menu_Complete_Sensors == false) {
             Read_Membrane_Keys();
             delay(100);
             //Enter Code Here to Cycle until stop key is pressed.
             if(!Start_Key_X){
             Serial.println(F("Settings Saved"));
             Buzzer_Confirm_Save();
             Menu_Complete_Sensors = true;
             lcd.clear();
             lcd.setCursor(0,0);
             lcd.print("Hits : ");
             lcd.print(Rain_Total_Hits_Go_Home);
             lcd.setCursor(0,1);
             lcd.print(F("SALVATO"));
             delay(2000);
             lcd.clear();          
             EEPROM.write(79, 1);
             EEPROM.write(80, Rain_Total_Hits_Go_Home);   
             Menu_Mode_Selection = 0;
             }
             if (!Plus_Key_X) {
               Rain_Total_Hits_Go_Home = Rain_Total_Hits_Go_Home + 1;
               if (Rain_Total_Hits_Go_Home> 50) Rain_Total_Hits_Go_Home = 50;
               lcd.clear();
               lcd.setCursor(0,0); 
               lcd.print(F("Sensib Pioggia:"));
               lcd.setCursor(0,1);
               lcd.print(F("Hits = "));
               lcd.print(Rain_Total_Hits_Go_Home);
               Serial.print(F("Sens Pioggia = :"));
               Serial.println(Rain_Total_Hits_Go_Home);
               }
             if (!Minus_Key_X) {
               Rain_Total_Hits_Go_Home = Rain_Total_Hits_Go_Home - 1;
               if (Rain_Total_Hits_Go_Home < 1) Rain_Total_Hits_Go_Home = 1;
               lcd.clear();
               lcd.setCursor(0,0); 
               lcd.print(F("Sensib Pioggia:"));
               lcd.setCursor(0,1);
               lcd.print(F("Hits = "));
               lcd.print(Rain_Total_Hits_Go_Home);
               Serial.print(F("Sens Pioggia = :"));
               Serial.println(Rain_Total_Hits_Go_Home);
               }
             
             }
     }


   if (Menu_Mode_Selection == 9) {
       // WIFI ON/OFF
       lcd.clear();
       lcd.print(F("Funzioni WIFI"));
       delay(1000);
       lcd.clear();
       Menu_Mode_Selection = 0;
       lcd.clear();
       lcd.setCursor(0,0);
       lcd.print(F("Funzioni WIFI"));
       lcd.setCursor(0,1);
       lcd.print(F("Stato: "));
       if (WIFI_Enabled == 1) lcd.print(F("Attivato "));
       if (WIFI_Enabled == 0) lcd.print(F("Disattivato"));
       
       Menu_Complete_Sensors = false;
       while (Menu_Complete_Sensors == false) {
          Read_Membrane_Keys();
          delay(100);
          //Enter Code Here to Cycle until stop key is pressed.
             if(!Start_Key_X){
               Serial.println(F("Rain Sensor ON/OFF Settings Saved"));
               Buzzer_Confirm_Save();
               Menu_Complete_Sensors = true;
               lcd.clear();
               lcd.setCursor(0,0);
               lcd.print(F("Funzioni WIFI"));
               lcd.setCursor(0,1);
               lcd.print(F("Salvato: "));
               if (WIFI_Enabled == 1) lcd.print(F("Attivato"));
               if (WIFI_Enabled == 0) lcd.print(F("Disattivato"));
               Serial.print(F("Stato:"));
               Serial.println(WIFI_Enabled);
               delay(2000);
               lcd.clear();          
               EEPROM.write(81 , 1);
               EEPROM.write(82 , WIFI_Enabled);
               Menu_Mode_Selection = 0;
               
               }
             if (!Plus_Key_X) {
               lcd.setCursor(0,1);
               lcd.print(F("Stato: "));
               WIFI_Enabled = 1;
               lcd.print(F("Attivato "));
               Serial.print(F("Status:"));
               Serial.println(WIFI_Enabled);
               delay(100);
               }
             if (!Minus_Key_X) {
               lcd.setCursor(0,1);
               lcd.print(F("Stato: "));
               Rain_Sensor_Installed = 0;
               lcd.print(F("Disattivato"));
               Serial.print(F("Status:"));
               Serial.println(WIFI_Enabled);
               delay(100);
               }
     }
     }

   if (Menu_Mode_Selection == 10) {
       // Bumper Bar ON/OFF
       lcd.clear();
       lcd.print(F("Paraurti"));
       delay(1000);
       lcd.clear();
       Menu_Mode_Selection = 0;
       lcd.clear();
       lcd.setCursor(0,0);
       lcd.print(F("Paraurti"));
       lcd.setCursor(0,1);
       lcd.print(F("Stato : "));
       if (Bumper_Activate_Frnt == 1) lcd.print(F("ON  "));
       if (Bumper_Activate_Frnt == 0) lcd.print(F("OFF"));
       
       Menu_Complete_Sensors = false;
       while (Menu_Complete_Sensors == false) {
          Read_Membrane_Keys();
          delay(100);
          //Enter Code Here to Cycle until stop key is pressed.
             if(!Start_Key_X){
               Serial.println(F("Wire Sensor ON/OFF Settings Saved"));
               Buzzer_Confirm_Save();
               Menu_Complete_Sensors = true;
               lcd.clear();
               lcd.setCursor(0,0);
               lcd.print(F("Paraurti"));
               lcd.setCursor(0,1);
               lcd.print(F("Salvato: "));
               if (Bumper_Activate_Frnt == 1) {
                  lcd.print(F("ON  "));
                  Setup_Bumper_Bar();
                  }
               if (Bumper_Activate_Frnt == 0) lcd.print(F("OFF"));
               Serial.print(F("Sensor:"));
               Serial.println(Bumper_Activate_Frnt);
               delay(2000);
               lcd.clear();          
               EEPROM.write(90 , 1);
               EEPROM.write(91 , Bumper_Activate_Frnt);
               Menu_Mode_Selection = 0;
               
               }
             if (!Plus_Key_X) {
               lcd.setCursor(0,1);
               lcd.print(F("Stato : "));
               Bumper_Activate_Frnt = 1;
               lcd.print(F("ON  "));
               Serial.print(F("Sensor:"));
               Serial.println(Bumper_Activate_Frnt);
               delay(100);
               }
             if (!Minus_Key_X) {
               lcd.setCursor(0,1);
               lcd.print(F("Stato : "));
               Bumper_Activate_Frnt = 0;
               lcd.print(F("OFF"));
               Serial.print(F("Sensor:"));
               Serial.println(Bumper_Activate_Frnt);
               delay(100);
               }
         }
     }


   if (Menu_Mode_Selection == 11) {
       // Modulo RPLidar ON/OFF
       lcd.clear();
       lcd.print(F("RPLidar"));
       delay(1000);
       lcd.clear();
       Menu_Mode_Selection = 0;
       lcd.clear();
       lcd.setCursor(0,0);
       lcd.print(F("RPLidar"));
       lcd.setCursor(0,1);
       lcd.print(F("Status : "));
       if (RPLIDAR_Enabled == 1) lcd.print(F("ON  "));
       if (RPLIDAR_Enabled == 0) lcd.print(F("OFF"));
       
       Menu_Complete_Sensors = false;
       while (Menu_Complete_Sensors == false) {
          Read_Membrane_Keys();
          delay(100);
          //Enter Code Here to Cycle until stop key is pressed.
             if(!Start_Key_X){
               Serial.println(F("RPlidar ON/OFF Settings Saved"));
               Buzzer_Confirm_Save();
               Menu_Complete_Sensors = true;
               lcd.clear();
               lcd.setCursor(0,0);
               lcd.print(F("RPLidar"));
               lcd.setCursor(0,1);
               lcd.print(F("Salvato: "));
               if (RPLIDAR_Enabled == 1) lcd.print(F("ON  "));
               if (RPLIDAR_Enabled == 0) lcd.print(F("OFF"));
               Serial.print(F("Sensor:"));
               Serial.println(RPLIDAR_Enabled);
               delay(2000);
               lcd.clear();          
               EEPROM.write(159 , 1);
               EEPROM.write(160 , RPLIDAR_Enabled);
               Menu_Mode_Selection = 0;
               
               }
             if (!Plus_Key_X) {
               lcd.setCursor(0,1);
               lcd.print(F("Stato : "));
               RPLIDAR_Enabled = 1;
               lcd.print(F("ON  "));
               Serial.print(F("Sensor:"));
               Serial.println(RPLIDAR_Enabled);
               delay(100);
               }
             if (!Minus_Key_X) {
               lcd.setCursor(0,1);
               lcd.print(F("Stato : "));
               RPLIDAR_Enabled = 0;
               lcd.print(F("OFF"));
               Serial.print(F("Sensor:"));
               Serial.println(RPLIDAR_Enabled);
               delay(100);
               }
     }
     }

     if (Menu_Mode_Selection == 12) {
       // Distanza LIDAR
       Menu_Mode_Selection = 0;
       lcd.clear();
       delay(500);
       lcd.setCursor(0,0);
       lcd.print(F("Distanza LIDAR:"));
       lcd.setCursor(0,1);
       lcd.print(F("Cm = "));
       lcd.print(maxdistanceLIDAR);
       Serial.print(F("Lidar Distance = :"));
       Serial.println(maxdistanceLIDAR);
       Menu_Complete_Sensors = false;
       while (Menu_Complete_Sensors == false) {
             Read_Membrane_Keys();
             delay(100);
             //Enter Code Here to Cycle until stop key is pressed.
             if(!Start_Key_X){
             Serial.println(F("Settings Saved"));
             Buzzer_Confirm_Save();
             Menu_Complete_Sensors = true;
             lcd.clear();
             lcd.setCursor(0,0);
             lcd.print(F("mm = "));
             lcd.print(maxdistanceLIDAR);
             lcd.setCursor(0,1);
             lcd.print(F("SALVATO"));
             delay(2000);
             lcd.clear();          
             EEPROM.write(161, 1);
             EEPROM.write(162, maxdistanceLIDAR);   
             Menu_Mode_Selection = 0;
             }
             if (!Plus_Key_X) {
               maxdistanceLIDAR = maxdistanceLIDAR + 10;
               if (maxdistanceLIDAR> 1000) maxdistanceLIDAR = 1000;
               lcd.clear();
               lcd.setCursor(0,0);
               lcd.print(F("Distanza LIDAR:"));
               lcd.setCursor(0,1);
               lcd.print(F("mm = "));
               lcd.print(maxdistanceLIDAR);
               Serial.print(F("Distan LIDAR = :"));
               Serial.println(maxdistanceLIDAR);
               }
             if (!Minus_Key_X) {
               maxdistanceLIDAR = maxdistanceLIDAR - 10;
               if (maxdistanceLIDAR < 250) maxdistanceLIDAR = 250;
               lcd.clear();
               lcd.setCursor(0,0);
               lcd.print(F("Distanza LIDAR:"));
               lcd.setCursor(0,1);
               lcd.print(F("mm = "));
               lcd.print(maxdistanceLIDAR);
               Serial.print(F("Distan LIDAR = :"));
               Serial.println(maxdistanceLIDAR);
               }
             
             }
     }


   if (Menu_Mode_Selection == 13) {
       // Orologio RTC: DS1302 (0) oppure DS3231 I2C (1)
       lcd.clear();
       lcd.print(F("Orologio RTC"));
       delay(1000);
       lcd.clear();
       Menu_Mode_Selection = 0;
       lcd.setCursor(0,0);
       lcd.print(F("Orologio RTC"));
       lcd.setCursor(0,1);
       if (Clock_use == 0) lcd.print(F("DS1302      "));
       if (Clock_use == 1) lcd.print(F("DS3231 I2C  "));

       Menu_Complete_Sensors = false;
       while (Menu_Complete_Sensors == false) {
          Read_Membrane_Keys();
          delay(100);
             if (!Start_Key_X) {
               Serial.println(F("Clock RTC Settings Saved"));
               Buzzer_Confirm_Save();
               Menu_Complete_Sensors = true;
               lcd.clear();
               lcd.setCursor(0,0);
               lcd.print(F("Orologio RTC"));
               lcd.setCursor(0,1);
               lcd.print(F("SALVATO: "));
               if (Clock_use == 0) lcd.print(F("DS1302"));
               if (Clock_use == 1) lcd.print(F("DS3231"));
               Serial.print(F("Clock_use = "));
               Serial.println(Clock_use);
               delay(2000);
               lcd.clear();
               EEPROM.write(184, 1);
               EEPROM.write(185, Clock_use);
               Menu_Mode_Selection = 0;
               }
             if (!Plus_Key_X) {
               Clock_use = 1;
               lcd.setCursor(0,1);
               lcd.print(F("DS3231 I2C  "));
               Serial.println(F("Clock: DS3231 I2C"));
               delay(100);
               }
             if (!Minus_Key_X) {
               Clock_use = 0;
               lcd.setCursor(0,1);
               lcd.print(F("DS1302      "));
               Serial.println(F("Clock: DS1302"));
               delay(100);
               }
       }
   }

   if (Menu_Mode_Selection == 14) {
       // Amp min Charge
       Menu_Mode_Selection = 0;
       lcd.clear();
       delay(100);
       lcd.setCursor(0,0);
       lcd.print(F("Amp min Charge"));
       lcd.setCursor(0,1);
       lcd.print(Amps_Charge, 1);

       Serial.print(F("Amps Charge: "));
       Serial.println(Max_Cut_Amps);

       Menu_Complete_Motion = false;
       while (Menu_Complete_Motion == false) {
         Read_Membrane_Keys();
         delay(100);

         if(!Start_Key_X){
           Serial.println(F("Amps Charge Saved"));
           Buzzer_Confirm_Save();
           Menu_Complete_Motion = true;
           lcd.clear();
           lcd.setCursor(0,0);
           lcd.print(F("Amps min Charge"));
           lcd.setCursor(0,1);
           lcd.print(F("SALVATO "));
           lcd.print(Amps_Charge, 1);
           delay(2000);
           lcd.clear();

           EEPROM.write(192, 1);
           EEPROM.write(193, (int)(Amps_Charge * 10));

           Menu_Mode_Selection = 0;
         }

         if (!Plus_Key_X) {
           Amps_Charge = Amps_Charge + 0.1;
           if (Amps_Charge > 2.0) Amps_Charge = 2.0;

           lcd.setCursor(0,1);
           lcd.print(F("                "));
           lcd.setCursor(0,1);
           lcd.print(Amps_Charge, 1);

           Serial.print(F("Amps Charge: "));
           Serial.println(Amps_Charge);
         }

         if (!Minus_Key_X) {
           Amps_Charge = Amps_Charge - 0.1;
           if (Amps_Charge < 0.1) Amps_Charge = 0.1;

           lcd.setCursor(0,1);
           lcd.print(F("                "));
           lcd.setCursor(0,1);
           lcd.print(Amps_Charge, 1);

           Serial.print(F("Amps Charge: "));
           Serial.println(Amps_Charge);
         }
       }
     }


   if (Menu_Mode_Selection == 15) {
       // MPU6050 Tip Safety ON/OFF
       Menu_Mode_Selection = 0;
       lcd.clear();
       delay(100);
       lcd.setCursor(0,0);
       lcd.print(F("MPU Safety"));
       lcd.setCursor(0,1);
       if (Tip_Safety == 1) lcd.print(F("ON "));
       if (Tip_Safety == 0) lcd.print(F("OFF"));

       Menu_Complete_Sensors = false;
       while (Menu_Complete_Sensors == false) {
         Read_Membrane_Keys();
         delay(100);

         if(!Start_Key_X){
           Serial.println(F("MPU Safety Saved"));
           Buzzer_Confirm_Save();
           Menu_Complete_Sensors = true;
           lcd.clear();
           lcd.setCursor(0,0);
           lcd.print(F("MPU Safety"));
           lcd.setCursor(0,1);
           lcd.print(F("SALVATO "));
           if (Tip_Safety == 1) lcd.print(F("ON"));
           if (Tip_Safety == 0) lcd.print(F("OFF"));
           delay(2000);
           lcd.clear();
           EEPROM.write(29, 1);
           EEPROM.write(30, Tip_Safety);
           Menu_Mode_Selection = 0;
         }

         if (!Plus_Key_X) {
           Tip_Safety = 1;
           lcd.setCursor(0,1);
           lcd.print(F("ON             "));
           Serial.println(F("MPU Safety ON"));
         }

         if (!Minus_Key_X) {
           Tip_Safety = 0;
           lcd.setCursor(0,1);
           lcd.print(F("OFF            "));
           Serial.println(F("MPU Safety OFF"));
         }
       }
     }

   if (Menu_Mode_Selection == 16) {
    // Angolo massimo MPU6050
    Menu_Mode_Selection = 0;
    lcd.clear();
    delay(100);
    lcd.setCursor(0,0);
    lcd.print(F("MPU Angolo Max"));
    lcd.setCursor(0,1);
    lcd.print(F("Gradi = "));
    lcd.print(MPU_Tip_Angle, 0);

    Menu_Complete_Sensors = false;
    while (Menu_Complete_Sensors == false) {
      Read_Membrane_Keys();
      delay(100);

      if(!Start_Key_X){
        Serial.println(F("MPU Tip Angle Saved"));
        Buzzer_Confirm_Save();
        Menu_Complete_Sensors = true;
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print(F("MPU Angolo Salv."));
        lcd.setCursor(0,1);
        lcd.print(F("Gradi = "));
        lcd.print(MPU_Tip_Angle, 0);
        delay(2000);
        lcd.clear();

        EEPROM.write(194, 1);
        EEPROM.write(195, (byte)MPU_Tip_Angle);

        Menu_Mode_Selection = 0;
      }

      if (!Plus_Key_X) {
        MPU_Tip_Angle = MPU_Tip_Angle + 1;
        if (MPU_Tip_Angle > 60) MPU_Tip_Angle = 60;

        lcd.setCursor(0,1);
        lcd.print(F("                "));
        lcd.setCursor(0,1);
        lcd.print(F("Gradi = "));
        lcd.print(MPU_Tip_Angle, 0);

        Serial.print(F("MPU Tip Angle: "));
        Serial.println(MPU_Tip_Angle);
      }

      if (!Minus_Key_X) {
        MPU_Tip_Angle = MPU_Tip_Angle - 1;
        if (MPU_Tip_Angle < 20) MPU_Tip_Angle = 20;

        lcd.setCursor(0,1);
        lcd.print(F("                "));
        lcd.setCursor(0,1);
        lcd.print(F("Gradi = "));
        lcd.print(MPU_Tip_Angle, 0);

        Serial.print(F("MPU Tip Angle: "));
        Serial.println(MPU_Tip_Angle);
      }
    }
  }

   if (Menu_Mode_Selection == 17) {
       // Soglia Z minima MPU6050
       Menu_Mode_Selection = 0;
       lcd.clear();
       delay(100);
       lcd.setCursor(0,0);
       lcd.print(F("MPU Soglia Z"));
       lcd.setCursor(0,1);
       lcd.print(MPU_Tip_Z_Min);

       Menu_Complete_Sensors = false;
       while (Menu_Complete_Sensors == false) {
         Read_Membrane_Keys();
         delay(100);

         if(!Start_Key_X){
           Serial.println(F("MPU Z Min Saved"));
           Buzzer_Confirm_Save();
           Menu_Complete_Sensors = true;
           lcd.clear();
           lcd.setCursor(0,0);
           lcd.print(F("MPU Z Salvato"));
           lcd.setCursor(0,1);
           lcd.print(MPU_Tip_Z_Min);
           delay(2000);
           lcd.clear();
           EEPROM.write(197, 1);
           EEPROM.put(198, MPU_Tip_Z_Min);
           Menu_Mode_Selection = 0;
         }

         if (!Plus_Key_X) {
           MPU_Tip_Z_Min = MPU_Tip_Z_Min + 500;
           if (MPU_Tip_Z_Min > 14000) MPU_Tip_Z_Min = 14000;
           lcd.setCursor(0,1);
           lcd.print(F("                "));
           lcd.setCursor(0,1);
           lcd.print(MPU_Tip_Z_Min);
           Serial.print(F("MPU Z Min: "));
           Serial.println(MPU_Tip_Z_Min);
         }

         if (!Minus_Key_X) {
           MPU_Tip_Z_Min = MPU_Tip_Z_Min - 500;
           if (MPU_Tip_Z_Min < 4000) MPU_Tip_Z_Min = 4000;
           lcd.setCursor(0,1);
           lcd.print(F("                "));
           lcd.setCursor(0,1);
           lcd.print(MPU_Tip_Z_Min);
           Serial.print(F("MPU Z Min: "));
           Serial.println(MPU_Tip_Z_Min);
         }
       }
     }

     if (Menu_Mode_Selection == 18) {
      // MPU Hits Max
      Menu_Mode_Selection = 0;
      lcd.clear();
      delay(100);
      lcd.setCursor(0,0);
      lcd.print(F("MPU Hits Max"));
      lcd.setCursor(0,1);
      lcd.print(F("Hits = "));
      lcd.print(MPU_Tip_Hits_Max);
      Menu_Complete_Sensors = false;

      while (Menu_Complete_Sensors == false) {
        Read_Membrane_Keys();
        delay(100);

        if (!Start_Key_X) {
          Serial.println(F("MPU Hits Max Saved"));
          Buzzer_Confirm_Save();
          Menu_Complete_Sensors = true;
          lcd.clear();
          lcd.setCursor(0,0);
          lcd.print(F("MPU Hits Salvato"));
          lcd.setCursor(0,1);
          lcd.print(F("Hits = "));
          lcd.print(MPU_Tip_Hits_Max);
          delay(2000);
          lcd.clear();
          EEPROM.write(200, 1);
          EEPROM.write(201, MPU_Tip_Hits_Max);
          Menu_Mode_Selection = 0;
        }

        if (!Plus_Key_X) {
          MPU_Tip_Hits_Max++;
          if (MPU_Tip_Hits_Max > 10) MPU_Tip_Hits_Max = 10;
          lcd.setCursor(0,1);
          lcd.print(F("                "));
          lcd.setCursor(0,1);
          lcd.print(F("Hits = "));
          lcd.print(MPU_Tip_Hits_Max);
          Serial.print(F("MPU Hits Max: "));
          Serial.println(MPU_Tip_Hits_Max);
        }

        if (!Minus_Key_X) {
          if (MPU_Tip_Hits_Max > 1) MPU_Tip_Hits_Max--;
          if (MPU_Tip_Hits_Max < 1) MPU_Tip_Hits_Max = 1;
          lcd.setCursor(0,1);
          lcd.print(F("                "));
          lcd.setCursor(0,1);
          lcd.print(F("Hits = "));
          lcd.print(MPU_Tip_Hits_Max);
          Serial.print(F("MPU Hits Max: "));
          Serial.println(MPU_Tip_Hits_Max);
        }
      }
    }

    if (Menu_Mode_Selection == 19) {
     // MPU Angle Hits Max
     Menu_Mode_Selection = 0;
     lcd.clear();
     delay(100);

     lcd.setCursor(0,0);
     lcd.print(F("MPU Ang Hits Max"));
     lcd.setCursor(0,1);
     lcd.print(F("Hits = "));
     lcd.print(MPU_Angle_Hits_Max);

     Serial.print(F("MPU Ang Hits Max: "));
     Serial.println(MPU_Angle_Hits_Max);

     Menu_Complete_Sensors = false;

     while (Menu_Complete_Sensors == false) {
       Read_Membrane_Keys();
       delay(100);

       if (!Start_Key_X) {
         Serial.println(F("MPU Ang Hits Max Saved"));
         Buzzer_Confirm_Save();

         Menu_Complete_Sensors = true;

         lcd.clear();
         lcd.setCursor(0,0);
         lcd.print(F("MPU Ang Hits Salv."));
         lcd.setCursor(0,1);
         lcd.print(F("Hits = "));
         lcd.print(MPU_Angle_Hits_Max);
         delay(2000);
         lcd.clear();

         EEPROM.write(204, 1);
         EEPROM.write(205, MPU_Angle_Hits_Max);

         Menu_Mode_Selection = 0;
       }

       if (!Plus_Key_X) {
         MPU_Angle_Hits_Max++;

         if (MPU_Angle_Hits_Max > 60) MPU_Angle_Hits_Max = 60;

         lcd.setCursor(0,1);
         lcd.print(F("                "));
         lcd.setCursor(0,1);
         lcd.print(F("Hits = "));
         lcd.print(MPU_Angle_Hits_Max);

         Serial.print(F("MPU Ang Hits Max: "));
         Serial.println(MPU_Angle_Hits_Max);
       }

       if (!Minus_Key_X) {
         MPU_Angle_Hits_Max--;

         if (MPU_Angle_Hits_Max < 1) MPU_Angle_Hits_Max = 1;

         lcd.setCursor(0,1);
         lcd.print(F("                "));
         lcd.setCursor(0,1);
         lcd.print(F("Hits = "));
         lcd.print(MPU_Angle_Hits_Max);

         Serial.print(F("MPU Ang Hits Max: "));
         Serial.println(MPU_Angle_Hits_Max);
       }
     }
   }

    if (Menu_Mode_Selection == 20) {
     // Count Wire Off
     Menu_Mode_Selection = 0;
     lcd.clear();
     delay(100);

     lcd.setCursor(0,0);
     lcd.print(F("Count Filo Off"));
     lcd.setCursor(0,1);
     lcd.print(F("Hits = "));
     lcd.print(Count_Wire_Off);

     Serial.print(F("Count Wire Off: "));
     Serial.println(Count_Wire_Off);

     Menu_Complete_Sensors = false;

     while (Menu_Complete_Sensors == false) {
       Read_Membrane_Keys();
       delay(100);

       if (!Start_Key_X) {
         Serial.println(F("Count Wire Off Saved"));
         Buzzer_Confirm_Save();

         Menu_Complete_Sensors = true;

         lcd.clear();
         lcd.setCursor(0,0);
         lcd.print(F("Count Filo Salv."));
         lcd.setCursor(0,1);
         lcd.print(F("Hits = "));
         lcd.print(Count_Wire_Off);
         delay(2000);
         lcd.clear();

         EEPROM.write(202, 1);
         EEPROM.write(203, Count_Wire_Off);

         Menu_Mode_Selection = 0;
       }

       if (!Plus_Key_X) {
         Count_Wire_Off++;

         if (Count_Wire_Off > 60) Count_Wire_Off = 60;

         lcd.setCursor(0,1);
         lcd.print(F("                "));
         lcd.setCursor(0,1);
         lcd.print(F("Hits = "));
         lcd.print(Count_Wire_Off);

         Serial.print(F("Count Wire Off: "));
         Serial.println(Count_Wire_Off);
       }

       if (!Minus_Key_X) {
         Count_Wire_Off--;

         if (Count_Wire_Off < 1) Count_Wire_Off = 1;

         lcd.setCursor(0,1);
         lcd.print(F("                "));
         lcd.setCursor(0,1);
         lcd.print(F("Hits = "));
         lcd.print(Count_Wire_Off);

         Serial.print(F("Count Wire Off: "));
         Serial.println(Count_Wire_Off);
       }
     }
   }

if (Menu_Complete_Sensors = true) Print_Membrane_Switch_Input_Sensors();
}
