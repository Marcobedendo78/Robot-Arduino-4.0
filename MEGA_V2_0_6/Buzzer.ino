// ============================================================
// BUZZER
// ============================================================
// Pin definito nello sketch principale:
// #define Buzzer_Pin 12


// ============================================================
// IMPOSTAZIONI BUZZER
// ============================================================

// Intervallo dei 3 beep quando il robot resta parcheggiato.
// Valore espresso direttamente in minuti.
byte Buzzer_Parked_Interval_Min = 5;

// Tempo durante il quale Docked + Charging devono restare stabili
// prima di confermare realmente l'arrivo in base.
const unsigned long BUZZER_DOCK_CONFIRM_MS = 5000UL;


// ============================================================
// VARIABILI DI STATO
// ============================================================

unsigned long Buzzer_Last_Parked_Beep_MS = 0;
unsigned long Buzzer_Docked_Confirm_Start_MS = 0;

bool Buzzer_Parked_Active = false;

// Diventa true dopo il primo suono di ingresso in carica.
// Rimane true anche se Docked o Charging oscillano temporaneamente.
bool Buzzer_Docked_Already_Played = false;

// Indica che è in corso la verifica stabile di Docked + Charging.
bool Buzzer_Docked_Confirm_Active = false;


// ============================================================
// BEEP BASE
// ============================================================

void Buzzer_Beep(unsigned int durata_ms) {

  digitalWrite(Buzzer_Pin, HIGH);
  delay(durata_ms);
  digitalWrite(Buzzer_Pin, LOW);
}


// ============================================================
// CONFERMA SALVATAGGIO MENU
// ============================================================

void Buzzer_Confirm_Save() {

  Buzzer_Beep(80);
  delay(60);
  Buzzer_Beep(200);
}


// ============================================================
// ARRIVO IN BASE E CARICA CONFERMATA
// ============================================================

void Buzzer_Docked() {

  Buzzer_Beep(250);
  delay(150);
  Buzzer_Beep(250);
}


// ============================================================
// PARTENZA DEL ROBOT
// ============================================================

void Buzzer_Running() {

  Buzzer_Beep(100);
}


// ============================================================
// ROBOT PARCHEGGIATO
// Tre beep brevi.
// ============================================================

void Buzzer_Parked() {

  for (byte i = 0; i < 3; i++) {

    Buzzer_Beep(80);

    // Evita la pausa inutile dopo l'ultimo beep.
    if (i < 2) {
      delay(80);
    }
  }
}


// ============================================================
// SEGNALAZIONE ERRORE
// ============================================================

void Buzzer_Error() {

  for (byte i = 0; i < 5; i++) {

    Buzzer_Beep(250);

    // Evita la pausa inutile dopo l'ultimo beep.
    if (i < 4) {
      delay(100);
    }
  }
}


// ============================================================
// RESET TIMER PARCHEGGIO
// ============================================================

void Buzzer_Reset_Parked_Timer() {

  Buzzer_Parked_Active = false;
  Buzzer_Last_Parked_Beep_MS = 0;
}


// ============================================================
// RESET STATO DOCKED
//
// Deve riarmare il beep di ingresso in base solamente quando
// il robot è realmente ripartito.
// ============================================================

void Buzzer_Reset_Docked_State() {

  Buzzer_Docked_Already_Played = false;
  Buzzer_Docked_Confirm_Active = false;
  Buzzer_Docked_Confirm_Start_MS = 0;
}


// ============================================================
// AGGIORNAMENTO AUTOMATICO DELLO STATO BUZZER
//
// Richiamare continuamente nel loop principale:
//
// Buzzer_Update_Status();
// ============================================================

void Buzzer_Update_Status() {

  unsigned long now = millis();


  // ==========================================================
  // ROBOT PARCHEGGIATO
  //
  // Emette 3 beep:
  // - subito quando entra nello stato parcheggiato;
  // - poi ogni numero di minuti impostato in
  //   Buzzer_Parked_Interval_Min.
  //
  // Non suona quando il robot è parcheggiato nella base.
  // ==========================================================

  if ((Mower_Parked == 1) && (Mower_Docked == 0)) {

    if (Buzzer_Parked_Active == false) {

      Buzzer_Parked_Active = true;
      Buzzer_Last_Parked_Beep_MS = now;

      Buzzer_Parked();
    }

    else if (
      (now - Buzzer_Last_Parked_Beep_MS) >=
      ((unsigned long)Buzzer_Parked_Interval_Min * 60000UL)
    ) {

      Buzzer_Last_Parked_Beep_MS = now;

      Buzzer_Parked();
    }
  }

  else {

    Buzzer_Reset_Parked_Timer();
  }


  // ==========================================================
  // INGRESSO IN BASE E INIZIO CARICA
  //
  // Mower_Docked e Charging devono restare validi per almeno
  // BUZZER_DOCK_CONFIRM_MS.
  //
  // Il doppio beep viene riprodotto una sola volta per ogni
  // reale permanenza nella base.
  // ==========================================================

  bool dockedAndCharging =
    ((Mower_Docked == 1) && (Charging == 4));


  if (Buzzer_Docked_Already_Played == false) {

    if (dockedAndCharging == true) {

      // Inizia il conteggio di conferma.
      if (Buzzer_Docked_Confirm_Active == false) {

        Buzzer_Docked_Confirm_Active = true;
        Buzzer_Docked_Confirm_Start_MS = now;
      }

      // Docked + Charging sono rimasti stabili abbastanza a lungo.
      else if (
        (now - Buzzer_Docked_Confirm_Start_MS) >=
        BUZZER_DOCK_CONFIRM_MS
      ) {

        Buzzer_Docked_Already_Played = true;

        Buzzer_Docked_Confirm_Active = false;
        Buzzer_Docked_Confirm_Start_MS = 0;

        Buzzer_Docked();
      }
    }

    else {

      // La condizione non è rimasta stabile.
      // Si annulla solamente il conteggio di conferma.
      //
      // Non viene azzerato Buzzer_Docked_Already_Played,
      // così le oscillazioni notturne non fanno ripetere il beep.
      Buzzer_Docked_Confirm_Active = false;
      Buzzer_Docked_Confirm_Start_MS = 0;
    }
  }


  // ==========================================================
  // RIARMO DEL BEEP DOCKED
  //
  // Il sistema viene riarmato soltanto quando il robot è
  // realmente partito dalla base.
  // ==========================================================

  if (
    (Mower_Running == 1) &&
    (Mower_Docked == 0) &&
    (Charging != 4)
  ) {

    Buzzer_Reset_Docked_State();
  }
}
