#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <WebServer.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <Update.h>
#include <Preferences.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

// ============================================================
// FORWARD DECLARATIONS
// ============================================================
void setup_wifi();
void reconnect();
void mqtt_callback(char* topic, byte* payload, unsigned int length);

void sendMotionDiscovery();
void sendRobotCommandDiscovery();
void sendManualControlDiscovery();
void sendTimerDiscovery();
void sendOTAUpdateDiscovery();
void sendConfigDiscovery();
void sendConfigResetDiscovery();
void sendFirmwareVersionDiscovery();

void Receive_All_From_MEGA();
void Parse_Timer_From_Mega(const String& packet);
void Update_Home_Assistant_With_Status();
void ForceFullStatePublish();
void ClearRobotModeForcedIfExpired();
bool Publish_Timer_State_To_HA(int id, int hour, int minute, int enabled, int action);
void PublishOTAStatus(const char* statusText);
void Handle_OTA_Update(const char* url);

void LoadConfig();
void SaveConfig(const String& ssid,
                const String& pass,
                const String& mqttHost,
                const String& mqttUser,
                const String& mqttPass);
void ClearConfig();
bool HasConfig();

void StartConfigPortal();
void StopConfigPortal();
void HandleRoot();
void HandleSave();
void HandleReset();
void HandleNotFound();

bool PublishDiscoveryAndStateFloat(
  const String& configTopic,
  const String& stateTopic,
  const char* name,
  const char* uniqueId,
  const char* objectId,
  const char* unit,
  float value,
  char* buf
);

bool PublishDiscoveryAndStateVoltage(
  const String& configTopic,
  const String& stateTopic,
  const char* name,
  const char* uniqueId,
  const char* objectId,
  float value,
  char* buf
);

bool PublishDiscoveryAndStateInt(
  const String& configTopic,
  const String& stateTopic,
  const char* name,
  const char* uniqueId,
  const char* objectId,
  int value
);

bool PublishDiscoveryAndStateText(
  const String& configTopic,
  const String& stateTopic,
  const char* name,
  const char* uniqueId,
  const char* objectId,
  const char* stateText
);

void Transmit_MQTT_Data_to_Mega();
void Transmit_Joystick_To_Mega(int leftPct, int rightPct, int active);
void Transmit_Timer_To_Mega(int timerId, int hour, int minute, int enabled, int action);
void Transmit_Timer_Save_To_Mega();
void Transmit_Timer_Request_To_Mega();

// ============================================================
// GLOBALS
// ============================================================

HardwareSerial NodeMCU(2);

#define RXD2 16
#define TXD2 17
#define LED 2

const char* setup_ap_ssid = "Robot-Setup";
const char* setup_ap_password = "12345678";

Preferences prefs;
WebServer server(80);

String wifi_ssid = "";
String wifi_password = "";
String mqtt_server_cfg = "";
String mqtt_user_cfg = "";
String mqtt_password_cfg = "";

bool configPortalActive = false;
bool shouldRebootAfterSave = false;
unsigned long rebootAfterSaveAt = 0;

const char* mqtt_topic_in = "home/robot/mower/control";
const char* mqtt_topic_out = "home/robot/mower/status";
const char* mqtt_topic_discovery = "homeassistant";
const char* mqtt_topic_joystick = "home/robot/mower/control/joystick";
const char* mqtt_topic_timers = "home/robot/mower/control/timers";
const char* mqtt_topic_ota = "home/robot/mower/control/ota";
const char* mqtt_topic_ota_status = "home/robot/mower/status/ota_status";
const char* mqtt_topic_config = "home/robot/mower/control/config";
const char* mqtt_topic_config_status = "home/robot/mower/status/config_status";

const char* default_ota_url =
  "https://github.com/Marcobedendo78/Robot-Arduino-4.0/releases/latest/download/robot_esp32.bin";

// Versione firmware ESP32 — aggiornare ad ogni release
#define FIRMWARE_VERSION "v2.6"

const char* mqtt_topic_fw_version = "home/robot/mower/status/fw_version";

WiFiClient espClient;
PubSubClient client(espClient);

float val_VoltNow;
float BatteryVoltage;
float BatteryAmps;
float WheelAmps;
int Loop_Cycle_Mowing;
int Mower_Parked;
int Mower_Docked;
int Mower_Running;
int Charge_Detected;
int Tracking_Wire;
int Mower_Error;

int i;
int transmit_MQTT_code = 0;

float Last_BatteryVoltage = -1.0;
float Last_BatteryAmps = -999.0;
float Last_WheelAmps = -999.0;
int Last_Loop_Cycle_Mowing = -9999;
int Last_Mower_Parked = -1;
int Last_Mower_Docked = -1;
int Last_Mower_Running = -1;
int Last_Charge_Detected = -1;
int Last_Tracking_Wire = -1;
int Last_Mower_Error = -1;

// Stati logici pubblicati verso Home Assistant
int Last_StateRunning  = -1;
int Last_StateParked   = -1;
int Last_StateDocked   = -1;
int Last_StateCharge   = -1;
int Last_StateTracking = -1;
int Last_StateError    = -1;
String Last_StateTrackingText = "";

// Latch base: serve quando la carica termina e il Mega spegne Charge_Detected/Mower_Docked
// ma lascia ancora Tracking_Wire o Loop_Cycle_Mowing con valori vecchi.
bool Robot_Base_Latched = false;

// Filtro anti-rimbalzo base/carica.
bool Stable_Charge = false;
bool Stable_BasePresence = false;
bool Last_Raw_Charge = false;
bool Last_Raw_BasePresence = false;
bool Last_Raw_MovingAway = false;
unsigned long Raw_Charge_Changed_At = 0;
unsigned long Raw_Base_Changed_At = 0;
unsigned long Raw_MovingAway_Changed_At = 0;
const unsigned long BASE_CHARGE_STABLE_MS = 3000;
const unsigned long BASE_EXIT_STABLE_MS = 3000;
const float CHARGE_CURRENT_MIN_A = 0.80f;

// Ripubblicazione periodica degli stati logici: evita stati retained vecchi su HA/card
unsigned long Last_Logic_State_Republish = 0;
const unsigned long LOGIC_STATE_REPUBLISH_MS = 10000;

// Stato forzato temporaneo dopo comando MQTT
int Robot_Mode_Forced = 0;
// 0 = nessuno
// 1 = FALCIATURA
// 2 = TRACKING / RITORNO / USCITA
// 3 = PARCHEGGIATO
// 4 = IN_BASE
// 5 = IN_CARICA
// 6 = MANUALE

unsigned long Robot_Mode_Forced_At = 0;
const unsigned long ROBOT_MODE_FORCE_MS = 15000;

bool mqttDiscoverySent = false;
String LastOTAStatus = "BOOT";

String MegaTimerBuffer = "";
String NodeMCU_RX_Value = "";

int TimerHour[7]    = {0,0,0,0,0,0,0};
int TimerMinute[7]  = {0,0,0,0,0,0,0};
int TimerEnabled[7] = {0,0,0,0,0,0,0};
int TimerAction[7]  = {0,0,0,0,0,0,0};

int LastTimerHour[7]    = {-1,-1,-1,-1,-1,-1,-1};
int LastTimerMinute[7]  = {-1,-1,-1,-1,-1,-1,-1};
int LastTimerEnabled[7] = {-1,-1,-1,-1,-1,-1,-1};
int LastTimerAction[7]  = {-1,-1,-1,-1,-1,-1,-1};

// ============================================================
// CONFIGURATION STORAGE
// ============================================================

void LoadConfig() {
  prefs.begin("robotcfg", true);

  wifi_ssid         = prefs.getString("wifi_ssid", "");
  wifi_password     = prefs.getString("wifi_pass", "");
  mqtt_server_cfg   = prefs.getString("mqtt_host", "");
  mqtt_user_cfg     = prefs.getString("mqtt_user", "");
  mqtt_password_cfg = prefs.getString("mqtt_pass", "");

  prefs.end();

  Serial.println("Config caricata da NVS");
  Serial.print("WiFi SSID: ");
  Serial.println(wifi_ssid.length() ? wifi_ssid : "(vuoto)");
  Serial.print("MQTT host: ");
  Serial.println(mqtt_server_cfg.length() ? mqtt_server_cfg : "(vuoto)");
}

void SaveConfig(const String& ssid,
                const String& pass,
                const String& mqttHost,
                const String& mqttUser,
                const String& mqttPass) {
  prefs.begin("robotcfg", false);

  prefs.putString("wifi_ssid", ssid);
  prefs.putString("wifi_pass", pass);
  prefs.putString("mqtt_host", mqttHost);
  prefs.putString("mqtt_user", mqttUser);
  prefs.putString("mqtt_pass", mqttPass);

  prefs.end();

  wifi_ssid = ssid;
  wifi_password = pass;
  mqtt_server_cfg = mqttHost;
  mqtt_user_cfg = mqttUser;
  mqtt_password_cfg = mqttPass;

  Serial.println("Config salvata in NVS");
}

void ClearConfig() {
  prefs.begin("robotcfg", false);
  prefs.clear();
  prefs.end();

  wifi_ssid = "";
  wifi_password = "";
  mqtt_server_cfg = "";
  mqtt_user_cfg = "";
  mqtt_password_cfg = "";

  Serial.println("Config cancellata da NVS");
}

bool HasConfig() {
  return wifi_ssid.length() > 0 &&
         mqtt_server_cfg.length() > 0 &&
         mqtt_user_cfg.length() > 0;
}

// ============================================================
// CONFIG PORTAL
// ============================================================

String HtmlPage(const String& message = "") {
  String html;
  html.reserve(3500);

  html += "<!DOCTYPE html><html><head><meta charset='utf-8'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>Robot Setup</title>";
  html += "<style>";
  html += "body{font-family:Arial,sans-serif;background:#111;color:#eee;margin:0;padding:20px;}";
  html += ".box{max-width:520px;margin:auto;background:#1b1b1b;padding:20px;border-radius:14px;}";
  html += "input{width:100%;padding:12px;margin:8px 0 16px;border-radius:10px;border:1px solid #444;background:#222;color:#fff;box-sizing:border-box;}";
  html += "button{width:100%;padding:12px;border:none;border-radius:10px;background:#0b84ff;color:#fff;font-size:16px;cursor:pointer;}";
  html += ".danger{background:#c62828;margin-top:10px;}";
  html += ".msg{background:#243447;padding:10px;border-radius:10px;margin-bottom:16px;}";
  html += "small{color:#bbb;}";
  html += "</style></head><body><div class='box'>";
  html += "<h2>Robot Setup</h2>";
  html += "<p>Configura WiFi e MQTT. I dati verranno salvati nell'ESP32.</p>";

  if (message.length()) {
    html += "<div class='msg'>" + message + "</div>";
  }

  html += "<form method='POST' action='/save'>";
  html += "<label>WiFi SSID</label>";
  html += "<input name='ssid' value='" + wifi_ssid + "' required>";
  html += "<label>WiFi Password</label>";
  html += "<input name='wifipass' type='password' value='" + wifi_password + "'>";
  html += "<label>MQTT Host</label>";
  html += "<input name='mqtthost' value='" + mqtt_server_cfg + "' required>";
  html += "<label>MQTT User</label>";
  html += "<input name='mqttuser' value='" + mqtt_user_cfg + "' required>";
  html += "<label>MQTT Password</label>";
  html += "<input name='mqttpass' type='password' value='" + mqtt_password_cfg + "' required>";
  html += "<button type='submit'>Salva configurazione</button>";
  html += "</form>";

  html += "<form method='POST' action='/reset'>";
  html += "<button class='danger' type='submit'>Cancella configurazione</button>";
  html += "</form>";

  html += "<p><small>AP setup: " + String(setup_ap_ssid) + " / " + String(setup_ap_password) + "</small></p>";
  html += "</div></body></html>";
  return html;
}

void HandleRoot() {
  server.send(200, "text/html", HtmlPage());
}

void HandleSave() {
  if (!server.hasArg("ssid") || !server.hasArg("mqtthost") || !server.hasArg("mqttuser") || !server.hasArg("mqttpass")) {
    server.send(400, "text/html", HtmlPage("Campi mancanti."));
    return;
  }

  String ssid = server.arg("ssid");
  String wifipass = server.arg("wifipass");
  String mqtthost = server.arg("mqtthost");
  String mqttuser = server.arg("mqttuser");
  String mqttpass = server.arg("mqttpass");

  ssid.trim();
  wifipass.trim();
  mqtthost.trim();
  mqttuser.trim();
  mqttpass.trim();

  SaveConfig(ssid, wifipass, mqtthost, mqttuser, mqttpass);

  server.send(200, "text/html", HtmlPage("Configurazione salvata. Riavvio tra 3 secondi..."));
  shouldRebootAfterSave = true;
  rebootAfterSaveAt = millis() + 3000;
}

void HandleReset() {
  ClearConfig();
  server.send(200, "text/html", HtmlPage("Configurazione cancellata. Riavvio tra 3 secondi..."));
  shouldRebootAfterSave = true;
  rebootAfterSaveAt = millis() + 3000;
}

void HandleNotFound() {
  server.send(404, "text/plain", "Not found");
}

void StartConfigPortal() {
  if (configPortalActive) return;

  Serial.println("Avvio AP di configurazione...");
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(setup_ap_ssid, setup_ap_password);

  IPAddress ip = WiFi.softAPIP();
  Serial.print("AP IP: ");
  Serial.println(ip);

  server.on("/", HTTP_GET, HandleRoot);
  server.on("/save", HTTP_POST, HandleSave);
  server.on("/reset", HTTP_POST, HandleReset);
  server.onNotFound(HandleNotFound);
  server.begin();

  configPortalActive = true;
  Serial.println("Portale config attivo");
  Serial.println("Apri http://192.168.4.1");
}

void StopConfigPortal() {
  if (!configPortalActive) return;
  server.stop();
  WiFi.softAPdisconnect(true);
  configPortalActive = false;
  Serial.println("Portale config fermato");
}

// ============================================================
// SETUP / LOOP
// ============================================================

void setup_wifi() {
  if (wifi_ssid.length() == 0) {
    Serial.println("WiFi non configurato");
    return;
  }

  delay(10);
  Serial.println();
  Serial.print("Connecting to WiFi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(wifi_ssid.c_str(), wifi_password.c_str());

  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 20000) {
    delay(250);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi connected");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("WiFi connection timeout");
  }
}

void reconnect() {
  static unsigned long lastAttempt = 0;

  if (client.connected()) return;
  if (millis() - lastAttempt < 5000) return;
  if (mqtt_server_cfg.length() == 0) return;
  if (WiFi.status() != WL_CONNECTED) return;

  lastAttempt = millis();

  Serial.print("Attempting MQTT connection...");

  String clientID = "ESP32_Client_" + String((uint32_t)ESP.getEfuseMac(), HEX);

  bool ok = false;

  if (mqtt_user_cfg.length() > 0) {
    ok = client.connect(
      clientID.c_str(),
      mqtt_user_cfg.c_str(),
      mqtt_password_cfg.c_str()
    );
  } else {
    ok = client.connect(clientID.c_str());
  }

  if (ok) {
    Serial.println("connected");

    client.subscribe(mqtt_topic_in);
    client.subscribe(mqtt_topic_joystick);
    client.subscribe(mqtt_topic_timers);
    client.subscribe(mqtt_topic_ota);
    client.subscribe(mqtt_topic_config);

    Serial.print("Subscribed to: ");
    Serial.println(mqtt_topic_in);
    Serial.print("Subscribed to: ");
    Serial.println(mqtt_topic_joystick);
    Serial.print("Subscribed to: ");
    Serial.println(mqtt_topic_timers);
    Serial.print("Subscribed to: ");
    Serial.println(mqtt_topic_ota);
    Serial.print("Subscribed to: ");
    Serial.println(mqtt_topic_config);

    if (!mqttDiscoverySent) {
      sendMotionDiscovery();
      sendRobotCommandDiscovery();
      sendManualControlDiscovery();
      sendTimerDiscovery();
      sendOTAUpdateDiscovery();
      sendConfigDiscovery();
      sendConfigResetDiscovery();
      sendFirmwareVersionDiscovery();
      mqttDiscoverySent = true;
    }

    PublishOTAStatus("ONLINE");
    client.publish(mqtt_topic_fw_version, FIRMWARE_VERSION, true);
    client.publish(mqtt_topic_config_status, "READY", true);

    ForceFullStatePublish();
    Update_Home_Assistant_With_Status();

    Transmit_Timer_Request_To_Mega();
  } else {
    Serial.print("failed, rc=");
    Serial.println(client.state());
  }
}

void setup() {
  Serial.begin(115200);
  NodeMCU.begin(115200, SERIAL_8N1, RXD2, TXD2);
  delay(1000);

  Serial.println();
  Serial.println("Setting up ESP32........");
  Serial.println("ESP32 SETUP PORTAL + OTA");
  Serial.println("");

  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);

  LoadConfig();

  if (!HasConfig()) {
    Serial.println("NESSUNA CONFIGURAZIONE SALVATA");
    StartConfigPortal();
  } else {
    setup_wifi();

    if (mqtt_server_cfg.length() > 0) {
      client.setServer(mqtt_server_cfg.c_str(), 1883);
    }
  }

  client.setCallback(mqtt_callback);
  client.setBufferSize(4096);

  val_VoltNow = 0.0;
  BatteryVoltage = 0.0;
  BatteryAmps = 0.0;
  WheelAmps = 0.0;
  Loop_Cycle_Mowing = 0;
  Mower_Parked = 0;
  Mower_Docked = 0;
  Mower_Running = 0;
  Charge_Detected = 0;
  Tracking_Wire = 0;
  Mower_Error = 0;
  Robot_Base_Latched = false;
}

void loop() {
  if (configPortalActive) {
    server.handleClient();
  }

  if (shouldRebootAfterSave && millis() >= rebootAfterSaveAt) {
    ESP.restart();
  }

  if (HasConfig() && WiFi.status() != WL_CONNECTED && !configPortalActive) {
    setup_wifi();
  }

  if (HasConfig() && mqtt_server_cfg.length() > 0 && client.getBufferSize() > 0) {
    if (WiFi.status() == WL_CONNECTED && !client.connected()) {
      if (mqtt_server_cfg.length() > 0) {
        client.setServer(mqtt_server_cfg.c_str(), 1883);
      }
      reconnect();
    }
  }

  client.loop();

  Receive_All_From_MEGA();
  Update_Home_Assistant_With_Status();
}

// ============================================================
// AUTO DISCOVERY + MQTT CALLBACK
// ============================================================

void sendMotionDiscovery() {
  const char* discovery_topic = "homeassistant/binary_sensor/motion_sensor/config";
  const char* payload = R"rawliteral({
    "name": "Motion Sensor",
    "state_topic": "home/motion/state",
    "device_class": "motion",
    "payload_on": "ON",
    "payload_off": "OFF",
    "unique_id": "motion_sensor_01",
    "device": {
      "identifiers": ["motion_sensor_01"],
      "name": "Motion Sensor Node",
      "model": "PIR-Sensor",
      "manufacturer": "Custom"
    }
  })rawliteral";
  client.publish(discovery_topic, payload, true);
}

void sendRobotCommandDiscovery() {
  struct CommandInfo {
    const char* id;
    const char* name;
    const char* payload;
  } commands[] = {
    {"motion_start",    "Start Robot", "start"},
    {"motion_pause",    "Pause Robot", "pause"},
    {"motion_dock",     "Dock Robot",  "dock"},
    {"motion_exitdock", "Exit Dock",   "Exit Dock"}
  };

  for (const CommandInfo& cmd : commands) {
    String topic = "homeassistant/button/" + String(cmd.id) + "/config";
    String payload = R"rawliteral({
      "name": "NAME",
      "command_topic": "home/robot/mower/control",
      "payload_press": "PAYLOAD",
      "unique_id": "ID",
      "device": {
        "identifiers": ["motion_sensor_01"],
        "name": "Motion Robot",
        "model": "Mower-X",
        "manufacturer": "Custom"
      }
    })rawliteral";
    payload.replace("NAME", cmd.name);
    payload.replace("PAYLOAD", cmd.payload);
    payload.replace("ID", cmd.id);
    client.publish(topic.c_str(), payload.c_str(), true);
  }
}

void sendManualControlDiscovery() {
  struct CommandInfo {
    const char* id;
    const char* name;
    const char* payload;
  } manualCmds[] = {
    {"manual_mode",   "Manual Mode",    "manuale"},
    {"auto_mode",     "Automatic Mode", "automatico"},
    {"move_forward",  "Move Forward",   "avanti"},
    {"move_backward", "Move Backward",  "indietro"},
    {"turn_left",     "Turn Left",      "sinistra"},
    {"turn_right",    "Turn Right",     "destra"},
    {"stop",          "Stop",           "pause"}
  };

  for (const CommandInfo& cmd : manualCmds) {
    String topic = "homeassistant/button/" + String(cmd.id) + "/config";
    String payload = R"rawliteral({
      "name": "NAME",
      "command_topic": "home/robot/mower/control",
      "payload_press": "PAYLOAD",
      "unique_id": "ID",
      "device": {
        "identifiers": ["motion_sensor_01"],
        "name": "Motion Robot",
        "model": "Mower-X",
        "manufacturer": "Custom"
      }
    })rawliteral";
    payload.replace("NAME", cmd.name);
    payload.replace("PAYLOAD", cmd.payload);
    payload.replace("ID", cmd.id);
    client.publish(topic.c_str(), payload.c_str(), true);
  }
}

void sendTimerDiscovery() {
  for (int id = 1; id <= 6; id++) {
    String base = String(mqtt_topic_out) + "/timer" + String(id);

    StaticJsonDocument<256> doc;
    String payload;

    doc.clear();
    doc["name"] = "Timer " + String(id) + " Hour";
    doc["state_topic"] = base + "/hour";
    doc["unique_id"] = "mower_timer_" + String(id) + "_hour";
    doc["object_id"] = "mower_timer_" + String(id) + "_hour";
    doc["device"]["name"] = "Mower";
    doc["device"]["manufacturer"] = "Marco Bedendo";
    doc["device"]["model"] = "Mower Sensor";
    doc["device"]["identifiers"] = "BedendoMower";
    doc["device"]["sw_version"] = FIRMWARE_VERSION;
    payload = "";
    serializeJson(doc, payload);
    client.publish((String(mqtt_topic_discovery) + "/sensor/mower_timer_" + String(id) + "_hour/config").c_str(), payload.c_str(), true);

    doc.clear();
    doc["name"] = "Timer " + String(id) + " Minute";
    doc["state_topic"] = base + "/minute";
    doc["unique_id"] = "mower_timer_" + String(id) + "_minute";
    doc["object_id"] = "mower_timer_" + String(id) + "_minute";
    doc["device"]["name"] = "Mower";
    doc["device"]["manufacturer"] = "Marco Bedendo";
    doc["device"]["model"] = "Mower Sensor";
    doc["device"]["identifiers"] = "BedendoMower";
    doc["device"]["sw_version"] = FIRMWARE_VERSION;
    payload = "";
    serializeJson(doc, payload);
    client.publish((String(mqtt_topic_discovery) + "/sensor/mower_timer_" + String(id) + "_minute/config").c_str(), payload.c_str(), true);

    doc.clear();
    doc["name"] = "Timer " + String(id) + " Enabled";
    doc["state_topic"] = base + "/enabled";
    doc["unique_id"] = "mower_timer_" + String(id) + "_enabled";
    doc["object_id"] = "mower_timer_" + String(id) + "_enabled";
    doc["device"]["name"] = "Mower";
    doc["device"]["manufacturer"] = "Marco Bedendo";
    doc["device"]["model"] = "Mower Sensor";
    doc["device"]["identifiers"] = "BedendoMower";
    doc["device"]["sw_version"] = FIRMWARE_VERSION;
    payload = "";
    serializeJson(doc, payload);
    client.publish((String(mqtt_topic_discovery) + "/sensor/mower_timer_" + String(id) + "_enabled/config").c_str(), payload.c_str(), true);

    doc.clear();
    doc["name"] = "Timer " + String(id) + " Action";
    doc["state_topic"] = base + "/action";
    doc["unique_id"] = "mower_timer_" + String(id) + "_action";
    doc["object_id"] = "mower_timer_" + String(id) + "_action";
    doc["device"]["name"] = "Mower";
    doc["device"]["manufacturer"] = "Marco Bedendo";
    doc["device"]["model"] = "Mower Sensor";
    doc["device"]["identifiers"] = "BedendoMower";
    doc["device"]["sw_version"] = FIRMWARE_VERSION;
    payload = "";
    serializeJson(doc, payload);
    client.publish((String(mqtt_topic_discovery) + "/sensor/mower_timer_" + String(id) + "_action/config").c_str(), payload.c_str(), true);
  }
}

void sendOTAUpdateDiscovery() {
  String buttonTopic = String(mqtt_topic_discovery) + "/button/mower_ota_update/config";
  String sensorTopic = String(mqtt_topic_discovery) + "/sensor/mower_ota_status/config";

  StaticJsonDocument<512> buttonDoc;
  buttonDoc["name"] = "ESP32 Firmware Update";
  buttonDoc["command_topic"] = mqtt_topic_ota;
  buttonDoc["payload_press"] = "update";
  buttonDoc["unique_id"] = "mower_ota_update_button";
  buttonDoc["object_id"] = "mower_ota_update_button";
  buttonDoc["device"]["name"] = "Mower";
  buttonDoc["device"]["manufacturer"] = "Marco Bedendo";
  buttonDoc["device"]["model"] = "Mower Sensor";
  buttonDoc["device"]["identifiers"] = "BedendoMower";
  buttonDoc["device"]["sw_version"] = FIRMWARE_VERSION;
  String buttonPayload;
  serializeJson(buttonDoc, buttonPayload);
  client.publish(buttonTopic.c_str(), buttonPayload.c_str(), true);

  StaticJsonDocument<512> sensorDoc;
  sensorDoc["name"] = "ESP32 OTA Status";
  sensorDoc["state_topic"] = mqtt_topic_ota_status;
  sensorDoc["unique_id"] = "mower_ota_status";
  sensorDoc["object_id"] = "mower_ota_status";
  sensorDoc["icon"] = "mdi:update";
  sensorDoc["device"]["name"] = "Mower";
  sensorDoc["device"]["manufacturer"] = "Marco Bedendo";
  sensorDoc["device"]["model"] = "Mower Sensor";
  sensorDoc["device"]["identifiers"] = "BedendoMower";
  sensorDoc["device"]["sw_version"] = FIRMWARE_VERSION;
  String sensorPayload;
  serializeJson(sensorDoc, sensorPayload);
  client.publish(sensorTopic.c_str(), sensorPayload.c_str(), true);

  PublishOTAStatus(LastOTAStatus.c_str());
}

void sendConfigDiscovery() {
  String sensorTopic = String(mqtt_topic_discovery) + "/sensor/mower_config_status/config";

  StaticJsonDocument<512> sensorDoc;
  sensorDoc["name"] = "ESP32 Config Status";
  sensorDoc["state_topic"] = mqtt_topic_config_status;
  sensorDoc["unique_id"] = "mower_config_status";
  sensorDoc["object_id"] = "mower_config_status";
  sensorDoc["icon"] = "mdi:cog";
  sensorDoc["device"]["name"] = "Mower";
  sensorDoc["device"]["manufacturer"] = "Marco Bedendo";
  sensorDoc["device"]["model"] = "Mower Sensor";
  sensorDoc["device"]["identifiers"] = "BedendoMower";
  sensorDoc["device"]["sw_version"] = FIRMWARE_VERSION;
  String sensorPayload;
  serializeJson(sensorDoc, sensorPayload);
  client.publish(sensorTopic.c_str(), sensorPayload.c_str(), true);

  client.publish(mqtt_topic_config_status, HasConfig() ? "READY" : "MISSING", true);
}

void sendConfigResetDiscovery() {
  String buttonTopic = String(mqtt_topic_discovery) + "/button/mower_config_reset/config";

  StaticJsonDocument<512> buttonDoc;
  buttonDoc["name"] = "ESP32 Reset Config";
  buttonDoc["command_topic"] = mqtt_topic_config;
  buttonDoc["payload_press"] = "reset";
  buttonDoc["unique_id"] = "mower_config_reset_button";
  buttonDoc["object_id"] = "mower_config_reset_button";
  buttonDoc["icon"] = "mdi:restore";
  buttonDoc["device"]["name"] = "Mower";
  buttonDoc["device"]["manufacturer"] = "Marco Bedendo";
  buttonDoc["device"]["model"] = "Mower Sensor";
  buttonDoc["device"]["identifiers"] = "BedendoMower";
  buttonDoc["device"]["sw_version"] = FIRMWARE_VERSION;

  String buttonPayload;
  serializeJson(buttonDoc, buttonPayload);
  client.publish(buttonTopic.c_str(), buttonPayload.c_str(), true);
}

void sendFirmwareVersionDiscovery() {
  String configTopic = String(mqtt_topic_discovery) + "/sensor/mower_fw_version/config";

  StaticJsonDocument<512> doc;
  doc["name"] = "ESP32 Firmware Version";
  doc["state_topic"] = mqtt_topic_fw_version;
  doc["unique_id"] = "mower_fw_version";
  doc["object_id"] = "mower_fw_version";
  doc["icon"] = "mdi:tag-outline";
  doc["entity_category"] = "diagnostic";
  doc["device"]["name"] = "Mower";
  doc["device"]["manufacturer"] = "Marco Bedendo";
  doc["device"]["model"] = "Mower Sensor";
  doc["device"]["identifiers"] = "BedendoMower";
  doc["device"]["sw_version"] = FIRMWARE_VERSION;

  String payload;
  serializeJson(doc, payload);
  client.publish(configTopic.c_str(), payload.c_str(), true);

  client.publish(mqtt_topic_fw_version, FIRMWARE_VERSION, true);

  Serial.print("FW Version published: ");
  Serial.println(FIRMWARE_VERSION);
}

void mqtt_callback(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("Received message: ");
  Serial.println(message);
  Serial.print("From topic: ");
  Serial.println(topic);

  String topicStr = String(topic);
  message.trim();

  if (topicStr == mqtt_topic_config) {
    if (message.equalsIgnoreCase("reset")) {
      ClearConfig();
      PublishOTAStatus("CONFIG_RESET");
      if (client.connected()) client.publish(mqtt_topic_config_status, "RESET", true);
      delay(500);
      ESP.restart();
    }

    if (message.startsWith("SET:")) {
      int p1 = message.indexOf(',', 4);
      int p2 = message.indexOf(',', p1 + 1);
      int p3 = message.indexOf(',', p2 + 1);
      int p4 = message.indexOf(',', p3 + 1);

      if (p1 < 0 || p2 < 0 || p3 < 0 || p4 < 0) {
        Serial.println("CONFIG payload non valido");
        PublishOTAStatus("CONFIG_INVALID");
        if (client.connected()) client.publish(mqtt_topic_config_status, "INVALID", true);
        return;
      }

      String new_ssid      = message.substring(4, p1);
      String new_pass      = message.substring(p1 + 1, p2);
      String new_mqtt_host = message.substring(p2 + 1, p3);
      String new_mqtt_user = message.substring(p3 + 1, p4);
      String new_mqtt_pass = message.substring(p4 + 1);

      new_ssid.trim();
      new_pass.trim();
      new_mqtt_host.trim();
      new_mqtt_user.trim();
      new_mqtt_pass.trim();

      SaveConfig(new_ssid, new_pass, new_mqtt_host, new_mqtt_user, new_mqtt_pass);

      Serial.println("Configurazione salvata, riavvio...");
      PublishOTAStatus("CONFIG_SAVED");
      if (client.connected()) client.publish(mqtt_topic_config_status, "SAVED", true);
      delay(500);
      ESP.restart();
    }

    return;
  }

  if (topicStr == mqtt_topic_ota) {
    if (message.equalsIgnoreCase("update")) {
      Handle_OTA_Update(default_ota_url);
    } else if (message.startsWith("http://") || message.startsWith("https://")) {
      Handle_OTA_Update(message.c_str());
    } else {
      PublishOTAStatus("INVALID_OTA_PAYLOAD");
      Serial.println("OTA payload non valido");
    }
    return;
  }

  if (topicStr == mqtt_topic_joystick) {
    StaticJsonDocument<256> doc;
    DeserializationError error = deserializeJson(doc, message);

    if (error) {
      Serial.print("JOYSTICK JSON ERROR: ");
      Serial.println(error.c_str());
      return;
    }

    const char* type = doc["type"] | "";
    if (String(type) != "joystick") {
      Serial.println("JOYSTICK ignorato: type diverso da joystick");
      return;
    }

    int leftPct  = doc["left"]   | 0;
    int rightPct = doc["right"]  | 0;
    int active   = doc["active"] | 0;

    leftPct  = constrain(leftPct,  -100, 100);
    rightPct = constrain(rightPct, -100, 100);
    active   = constrain(active, 0, 1);

    Serial.print("JOYSTICK parsed -> L=");
    Serial.print(leftPct);
    Serial.print(" R=");
    Serial.print(rightPct);
    Serial.print(" A=");
    Serial.println(active);

    Transmit_Joystick_To_Mega(leftPct, rightPct, active);
    return;
  }

  if (topicStr == mqtt_topic_timers) {
    StaticJsonDocument<2048> doc;
    DeserializationError error = deserializeJson(doc, message);

    if (error) {
      Serial.print("Timer JSON ERROR: ");
      Serial.println(error.c_str());
      return;
    }

    const char* type = doc["type"] | "";
    if (String(type) != "set_timers") {
      Serial.println("Timer JSON ignorato: type diverso da set_timers");
      return;
    }

    JsonArray timers = doc["timers"].as<JsonArray>();
    if (timers.isNull()) {
      Serial.println("Timer JSON senza array timers");
      return;
    }

    for (JsonObject t : timers) {
      int id      = t["id"]      | 0;
      int hour    = t["hour"]    | 0;
      int minute  = t["minute"]  | 0;
      int enabled = t["enabled"] | 0;
      int action  = t["action"]  | 1;

      id      = constrain(id, 1, 6);
      hour    = constrain(hour, 0, 23);
      minute  = constrain(minute, 0, 59);
      enabled = constrain(enabled, 0, 1);
      action  = constrain(action, 1, 5);

      Transmit_Timer_To_Mega(id, hour, minute, enabled, action);
    }

    int save = doc["save"] | 0;
    if (save == 1) {
      Transmit_Timer_Save_To_Mega();
    }

    delay(50);
    Transmit_Timer_Request_To_Mega();
    return;
  }

  if (topicStr == mqtt_topic_in) {

    if (message == "start") {
      Serial.println("Starting Mower");
      transmit_MQTT_code = 13;
      Transmit_MQTT_Data_to_Mega();

      Robot_Mode_Forced = 1;
      Robot_Mode_Forced_At = millis();
      Robot_Base_Latched = false;

    } else if (message == "stop" || message == "pause" || message == "fermo") {
      Serial.println("Stopping Mower");
      transmit_MQTT_code = 11;
      Transmit_MQTT_Data_to_Mega();

      Robot_Mode_Forced = 3;
      Robot_Mode_Forced_At = millis();
      Robot_Base_Latched = false;

    } else if (message == "dock") {
      Serial.println("Going Home");
      transmit_MQTT_code = 12;
      Transmit_MQTT_Data_to_Mega();

      Robot_Mode_Forced = 2;
      Robot_Mode_Forced_At = millis();
      Robot_Base_Latched = false;

    } else if (message == "exit_dock" || message == "Exit Dock") {
      Serial.println("Exit Dock");
      transmit_MQTT_code = 14;
      Transmit_MQTT_Data_to_Mega();

      Robot_Mode_Forced = 2;
      Robot_Mode_Forced_At = millis();
      Robot_Base_Latched = false;

    } else if (message == "manual_mode" || message == "manuale") {
      Serial.println("Switching to manual mode");
      transmit_MQTT_code = 15;
      Transmit_MQTT_Data_to_Mega();

      Robot_Mode_Forced = 6;
      Robot_Mode_Forced_At = millis();
      Robot_Base_Latched = false;

    } else if (message == "auto_mode" || message == "automatico") {
      Serial.println("Switching to automatic mode");
      transmit_MQTT_code = 16;
      Transmit_MQTT_Data_to_Mega();

      Robot_Mode_Forced = 3;
      Robot_Mode_Forced_At = millis();
      Robot_Base_Latched = false;

    } else if (message == "avanti") {
      Serial.println("Moving forward");
      transmit_MQTT_code = 17;
      Transmit_MQTT_Data_to_Mega();

    } else if (message == "indietro") {
      Serial.println("Moving backward");
      transmit_MQTT_code = 18;
      Transmit_MQTT_Data_to_Mega();

    } else if (message == "sinistra") {
      Serial.println("Turning left");
      transmit_MQTT_code = 19;
      Transmit_MQTT_Data_to_Mega();

    } else if (message == "destra") {
      Serial.println("Turning right");
      transmit_MQTT_code = 20;
      Transmit_MQTT_Data_to_Mega();
    }
  }
}

// ============================================================
// RX FUNCTIONS
// ============================================================

void Receive_All_From_MEGA() {
  while (NodeMCU.available() > 0) {
    char received = NodeMCU.read();

    if (received == ';') {
      MegaTimerBuffer.trim();

      if (MegaTimerBuffer.length() > 0) {
        Serial.print("RX TIMER FROM MEGA: ");
        Serial.println(MegaTimerBuffer);

        if (MegaTimerBuffer.startsWith("TS,")) {
          Parse_Timer_From_Mega(MegaTimerBuffer);
        }
      }

      MegaTimerBuffer = "";
      continue;
    }

    if (received == 'T' || MegaTimerBuffer.length() > 0) {
      MegaTimerBuffer += received;

      if (MegaTimerBuffer.length() > 80) {
        MegaTimerBuffer = "";
      }
      continue;
    }

    if (received != 'g' && received != 'a' && received != 'w' &&
        received != 'c' && received != 'd' && received != 'z' &&
        received != 'y' && received != 'o' && received != 'm' &&
        received != 'r') {
      NodeMCU_RX_Value += received;
      continue;
    }

    if (received == 'g') {
      BatteryVoltage = NodeMCU_RX_Value.toFloat();
      NodeMCU_RX_Value = "";
    }
    else if (received == 'a') {
      BatteryAmps = NodeMCU_RX_Value.toFloat();
      NodeMCU_RX_Value = "";
    }
    else if (received == 'w') {
      WheelAmps = NodeMCU_RX_Value.toFloat();
      NodeMCU_RX_Value = "";
    }
    else if (received == 'c') {
      Loop_Cycle_Mowing = NodeMCU_RX_Value.toInt();
      NodeMCU_RX_Value = "";
    }
    else if (received == 'd') {
      Mower_Docked = NodeMCU_RX_Value.toInt();
      NodeMCU_RX_Value = "";
    }
    else if (received == 'z') {
      Mower_Running = NodeMCU_RX_Value.toInt();
      NodeMCU_RX_Value = "";
    }
    else if (received == 'y') {
      Mower_Parked = NodeMCU_RX_Value.toInt();
      NodeMCU_RX_Value = "";
    }
    else if (received == 'o') {
      Charge_Detected = NodeMCU_RX_Value.toInt();
      NodeMCU_RX_Value = "";
    }
    else if (received == 'm') {
      Tracking_Wire = NodeMCU_RX_Value.toInt();
      NodeMCU_RX_Value = "";
    }
    else if (received == 'r') {
      Mower_Error = NodeMCU_RX_Value.toInt();
      NodeMCU_RX_Value = "";
    }
  }
}

void Parse_Timer_From_Mega(const String& packet) {
  int timerId = 0;
  int hourVal = 0;
  int minuteVal = 0;
  int enabledVal = 0;
  int actionVal = 0;

  int parsed = sscanf(packet.c_str(), "TS,%d,%d,%d,%d,%d",
                      &timerId, &hourVal, &minuteVal, &enabledVal, &actionVal);

  if (parsed != 5) {
    Serial.println("Timer packet da Mega non valido");
    return;
  }

  timerId    = constrain(timerId, 1, 6);
  hourVal    = constrain(hourVal, 0, 23);
  minuteVal  = constrain(minuteVal, 0, 59);
  enabledVal = constrain(enabledVal, 0, 1);
  actionVal  = constrain(actionVal, 1, 5);

  TimerHour[timerId]    = hourVal;
  TimerMinute[timerId]  = minuteVal;
  TimerEnabled[timerId] = enabledVal;
  TimerAction[timerId]  = actionVal;

  Serial.print("Parsed Timer ");
  Serial.print(timerId);
  Serial.print(": ");
  Serial.print(hourVal);
  Serial.print(":");
  if (minuteVal < 10) Serial.print("0");
  Serial.print(minuteVal);
  Serial.print(" EN=");
  Serial.print(enabledVal);
  Serial.print(" ACT=");
  Serial.println(actionVal);
}

bool PublishDiscoveryAndStateFloat(
  const String& configTopic,
  const String& stateTopic,
  const char* name,
  const char* uniqueId,
  const char* objectId,
  const char* unit,
  float value,
  char* buf
) {
  StaticJsonDocument<512> discovery;
  String mqtt_data;
  mqtt_data.reserve(512);

  discovery["name"] = name;
  if (unit && strlen(unit) > 0) {
    discovery["unit_of_measurement"] = unit;
  }
  discovery["state_class"] = "measurement";
  discovery["value_template"] = "{{ value | float }}";
  discovery["suggested_display_precision"] = 2;
  discovery["state_topic"] = stateTopic;
  discovery["unique_id"] = uniqueId;
  discovery["object_id"] = objectId;
  discovery["device"]["name"] = "Mower";
  discovery["device"]["manufacturer"] = "Marco Bedendo";
  discovery["device"]["model"] = "Mower Sensor";
  discovery["device"]["identifiers"] = "BedendoMower";
  discovery["device"]["sw_version"] = FIRMWARE_VERSION;

  mqtt_data = "";
  serializeJson(discovery, mqtt_data);

  client.publish(configTopic.c_str(), mqtt_data.c_str(), true);

  dtostrf(value, 0, 2, buf);
  return client.publish(stateTopic.c_str(), buf, true);
}

bool PublishDiscoveryAndStateVoltage(
  const String& configTopic,
  const String& stateTopic,
  const char* name,
  const char* uniqueId,
  const char* objectId,
  float value,
  char* buf
) {
  StaticJsonDocument<512> discovery;
  String mqtt_data;
  mqtt_data.reserve(512);

  discovery["name"] = name;
  discovery["device_class"] = "voltage";
  discovery["unit_of_measurement"] = "V";
  discovery["state_class"] = "measurement";
  discovery["value_template"] = "{{ value | float }}";
  discovery["suggested_display_precision"] = 2;
  discovery["state_topic"] = stateTopic;
  discovery["unique_id"] = uniqueId;
  discovery["object_id"] = objectId;
  discovery["device"]["name"] = "Mower";
  discovery["device"]["manufacturer"] = "Marco Bedendo";
  discovery["device"]["model"] = "Mower Sensor";
  discovery["device"]["identifiers"] = "BedendoMower";
  discovery["device"]["sw_version"] = FIRMWARE_VERSION;

  mqtt_data = "";
  serializeJson(discovery, mqtt_data);

  client.publish(configTopic.c_str(), mqtt_data.c_str(), true);

  dtostrf(value, 0, 2, buf);
  return client.publish(stateTopic.c_str(), buf, true);
}

bool PublishDiscoveryAndStateInt(
  const String& configTopic,
  const String& stateTopic,
  const char* name,
  const char* uniqueId,
  const char* objectId,
  int value
) {
  StaticJsonDocument<384> discovery;
  String mqtt_data;
  mqtt_data.reserve(384);

  discovery["name"] = name;
  discovery["state_topic"] = stateTopic;
  discovery["unique_id"] = uniqueId;
  discovery["object_id"] = objectId;
  discovery["state_class"] = "measurement";
  discovery["value_template"] = "{{ value | int }}";
  discovery["device"]["name"] = "Mower";
  discovery["device"]["manufacturer"] = "Marco Bedendo";
  discovery["device"]["model"] = "Mower Sensor";
  discovery["device"]["identifiers"] = "BedendoMower";
  discovery["device"]["sw_version"] = FIRMWARE_VERSION;

  mqtt_data = "";
  serializeJson(discovery, mqtt_data);

  client.publish(configTopic.c_str(), mqtt_data.c_str(), true);

  String payload = String(value);
  return client.publish(stateTopic.c_str(), payload.c_str(), true);
}

bool PublishDiscoveryAndStateText(
  const String& configTopic,
  const String& stateTopic,
  const char* name,
  const char* uniqueId,
  const char* objectId,
  const char* stateText
) {
  StaticJsonDocument<384> discovery;
  String mqtt_data;
  mqtt_data.reserve(384);

  discovery["name"] = name;
  discovery["state_topic"] = stateTopic;
  discovery["unique_id"] = uniqueId;
  discovery["object_id"] = objectId;
  discovery["device"]["name"] = "Mower";
  discovery["device"]["manufacturer"] = "Marco Bedendo";
  discovery["device"]["model"] = "Mower Sensor";
  discovery["device"]["identifiers"] = "BedendoMower";
  discovery["device"]["sw_version"] = FIRMWARE_VERSION;

  mqtt_data = "";
  serializeJson(discovery, mqtt_data);

  client.publish(configTopic.c_str(), mqtt_data.c_str(), true);

  return client.publish(stateTopic.c_str(), stateText, true);
}

void ForceFullStatePublish() {
  Last_BatteryVoltage = -999.0f;
  Last_BatteryAmps = -999.0f;
  Last_WheelAmps = -999.0f;
  Last_Loop_Cycle_Mowing = -9999;

  Last_StateRunning  = -1;
  Last_StateParked   = -1;
  Last_StateDocked   = -1;
  Last_StateCharge   = -1;
  Last_StateTracking = -1;
  Last_StateError    = -1;
  Last_Mower_Error   = -1;
  Last_StateTrackingText = "";
  Last_Logic_State_Republish = 0;

  for (int id = 1; id <= 6; id++) {
    LastTimerHour[id]    = -1;
    LastTimerMinute[id]  = -1;
    LastTimerEnabled[id] = -1;
    LastTimerAction[id]  = -1;
  }
}

void ClearRobotModeForcedIfExpired() {
  if (Robot_Mode_Forced != 0 && millis() - Robot_Mode_Forced_At > ROBOT_MODE_FORCE_MS) {
    Robot_Mode_Forced = 0;
  }
}

void Update_Home_Assistant_With_Status() {
  if (!client.connected()) return;

  ClearRobotModeForcedIfExpired();

  char buf[16];

  if (fabs(BatteryVoltage - Last_BatteryVoltage) >= 0.05f) {
    if (PublishDiscoveryAndStateVoltage(
      String(mqtt_topic_discovery) + "/sensor/mower/battery/config",
      String(mqtt_topic_out) + "/battery",
      "Battery",
      "robotmowerbattery",
      "robotmowerbattery",
      BatteryVoltage,
      buf
    )) {
      Last_BatteryVoltage = BatteryVoltage;
    }
  }

  if (fabs(BatteryAmps - Last_BatteryAmps) >= 0.05f) {
    if (PublishDiscoveryAndStateFloat(
      String(mqtt_topic_discovery) + "/sensor/mower/battery_amps/config",
      String(mqtt_topic_out) + "/battery_amps",
      "Battery Amps",
      "robotmowerbatteryamps",
      "robotmowerbatteryamps",
      "A",
      BatteryAmps,
      buf
    )) {
      Last_BatteryAmps = BatteryAmps;
    }
  }

  if (fabs(WheelAmps - Last_WheelAmps) >= 0.05f) {
    if (PublishDiscoveryAndStateFloat(
      String(mqtt_topic_discovery) + "/sensor/mower/wheel_amps/config",
      String(mqtt_topic_out) + "/wheel_amps",
      "Wheel Amps",
      "robotmowerwheelamps",
      "robotmowerwheelamps",
      "A",
      WheelAmps,
      buf
    )) {
      Last_WheelAmps = WheelAmps;
    }
  }

  // ============================================================
  // FILTRO BASE / CARICA
  // ============================================================

  bool rawBasePresenceInstant = (Mower_Docked == 1 || Charge_Detected == 4);
  bool rawChargeInstant = (Charge_Detected == 4 && fabs(BatteryAmps) >= CHARGE_CURRENT_MIN_A);
  bool rawSearchInstant = (Loop_Cycle_Mowing == 111 || Loop_Cycle_Mowing == 222);

  bool rawMovingAwayInstant =
    (Mower_Running == 1 || rawSearchInstant) &&
    !rawChargeInstant &&
    (Mower_Parked != 1);

  if (rawChargeInstant != Last_Raw_Charge) {
    Last_Raw_Charge = rawChargeInstant;
    Raw_Charge_Changed_At = millis();
  }

  if (rawBasePresenceInstant != Last_Raw_BasePresence) {
    Last_Raw_BasePresence = rawBasePresenceInstant;
    Raw_Base_Changed_At = millis();
  }

  if (rawMovingAwayInstant != Last_Raw_MovingAway) {
    Last_Raw_MovingAway = rawMovingAwayInstant;
    Raw_MovingAway_Changed_At = millis();
  }

  if (millis() - Raw_Charge_Changed_At >= BASE_CHARGE_STABLE_MS) {
    Stable_Charge = rawChargeInstant;
  }

  if (millis() - Raw_Base_Changed_At >= BASE_CHARGE_STABLE_MS) {
    Stable_BasePresence = rawBasePresenceInstant;
  }

  if (Stable_BasePresence || Stable_Charge) {
    Robot_Base_Latched = true;
  }

  if (rawMovingAwayInstant && (millis() - Raw_MovingAway_Changed_At >= BASE_EXIT_STABLE_MS)) {
    Robot_Base_Latched = false;
    Stable_BasePresence = false;
    Stable_Charge = false;
  }

  if (Robot_Mode_Forced == 1 || Robot_Mode_Forced == 3 || Robot_Mode_Forced == 6) {
    Robot_Base_Latched = false;
    Stable_BasePresence = false;
    Stable_Charge = false;
  }

  int loopToPublish = Loop_Cycle_Mowing;
  if (Robot_Base_Latched || Mower_Parked == 1 || Stable_BasePresence || Stable_Charge) {
    loopToPublish = 0;
  }

  if (loopToPublish != Last_Loop_Cycle_Mowing) {
    if (PublishDiscoveryAndStateInt(
      String(mqtt_topic_discovery) + "/sensor/mower/loop/config",
      String(mqtt_topic_out) + "/loop",
      "loop",
      "mowerloop",
      "mowerloop",
      loopToPublish
    )) {
      Last_Loop_Cycle_Mowing = loopToPublish;
    }
  }

  // ============================================================
  // STATI LOGICI ROBOT
  // ============================================================

  bool rawError    = (Mower_Error == 1);
  bool rawParked   = (Mower_Parked == 1);
  bool rawDocked   = Stable_BasePresence || Robot_Base_Latched;
  bool rawCharge   = Stable_Charge;
  bool rawSearch   = (Loop_Cycle_Mowing == 111 || Loop_Cycle_Mowing == 222);
  bool rawTracking = (Tracking_Wire == 1 || rawSearch);
  bool rawRunning  = (Mower_Running == 1);

  bool stateError    = false;
  bool stateParked   = false;
  bool stateDocked   = false;
  bool stateCharge   = false;
  bool stateTracking = false;
  bool stateRunning  = false;
  bool stateSearch   = false;

  // Errore da Mega: priorità massima. Attualmente Mower_Error indica robot sollevato.
  if (rawError) {
    stateError = true;
    Robot_Mode_Forced = 0;
    Robot_Base_Latched = false;
    Stable_BasePresence = false;
    Stable_Charge = false;
  }

  if (!stateError && Robot_Mode_Forced != 0) {
    switch (Robot_Mode_Forced) {

      case 3:
      case 6:
        stateParked = true;
        Robot_Base_Latched = false;
        Stable_BasePresence = false;
        Stable_Charge = false;
        break;

      case 1:
        if (!rawDocked && !rawCharge && !rawParked) {
          stateRunning = true;
          Robot_Base_Latched = false;
          Stable_BasePresence = false;
          Stable_Charge = false;
        }
        break;

      case 2:
        if (!rawDocked && !rawCharge && !rawParked && !Robot_Base_Latched) {
          stateTracking = true;
          stateSearch = rawSearch;
        }
        break;

      case 4:
        stateDocked = true;
        Robot_Base_Latched = true;
        Stable_BasePresence = true;
        Stable_Charge = false;
        break;

      case 5:
        stateCharge = true;
        Robot_Base_Latched = true;
        Stable_BasePresence = true;
        break;
    }
  }

  if (!stateError && !stateParked && !stateCharge && !stateDocked && !stateTracking && !stateRunning) {

    if (rawParked) {
      stateParked = true;
      Robot_Base_Latched = false;
      Stable_BasePresence = false;
      Stable_Charge = false;
    }
    else if (rawCharge) {
      stateCharge = true;
      Robot_Base_Latched = true;
    }
    else if (rawDocked || Robot_Base_Latched) {
      stateDocked = true;
      stateCharge = false;
    }
    else if (rawTracking) {
      stateTracking = true;
      stateSearch = rawSearch;
    }
    else if (rawRunning) {
      stateRunning = true;
    }
  }

  // Sicurezza finale: verso HA/card deve vincere un solo stato principale.
  if (stateError) {
    stateParked   = false;
    stateCharge   = false;
    stateDocked   = false;
    stateTracking = false;
    stateRunning  = false;
    stateSearch   = false;
  }
  else if (stateParked) {
    stateCharge   = false;
    stateDocked   = false;
    stateTracking = false;
    stateRunning  = false;
    stateSearch   = false;
  }
  else if (stateCharge) {
    stateDocked   = false;
    stateTracking = false;
    stateRunning  = false;
    stateSearch   = false;
  }
  else if (stateDocked) {
    stateCharge   = false;
    stateTracking = false;
    stateRunning  = false;
    stateSearch   = false;
  }
  else if (stateTracking) {
    stateRunning = false;
  }

  bool forceLogicStatePublish = (millis() - Last_Logic_State_Republish >= LOGIC_STATE_REPUBLISH_MS);

  if (forceLogicStatePublish || (int)stateRunning != Last_StateRunning) {
    if (PublishDiscoveryAndStateText(
      String(mqtt_topic_discovery) + "/sensor/mower/running/config",
      String(mqtt_topic_out) + "/running",
      "running",
      "mowerrunning",
      "mowerrunning",
      stateRunning ? "FALCIATURA" : "OFF"
    )) {
      Last_StateRunning = (int)stateRunning;
    }
  }

  if (forceLogicStatePublish || (int)stateParked != Last_StateParked) {
    if (PublishDiscoveryAndStateText(
      String(mqtt_topic_discovery) + "/sensor/mower/parked/config",
      String(mqtt_topic_out) + "/parked",
      "parked",
      "mowerparked",
      "mowerparked",
      stateParked ? "PARCHEGGIATO" : "OFF"
    )) {
      Last_StateParked = (int)stateParked;
    }
  }

  if (forceLogicStatePublish || (int)stateDocked != Last_StateDocked) {
    if (PublishDiscoveryAndStateText(
      String(mqtt_topic_discovery) + "/sensor/mower/docked/config",
      String(mqtt_topic_out) + "/docked",
      "docked",
      "mowerdocked",
      "mowerdocked",
      stateDocked ? "IN BASE" : "OFF"
    )) {
      Last_StateDocked = (int)stateDocked;
    }
  }

  if (forceLogicStatePublish || (int)stateCharge != Last_StateCharge) {
    if (PublishDiscoveryAndStateText(
      String(mqtt_topic_discovery) + "/sensor/mower/charge/config",
      String(mqtt_topic_out) + "/charge",
      "charge",
      "mowercharge",
      "mowercharge",
      stateCharge ? "IN CARICA" : "OFF"
    )) {
      Last_StateCharge = (int)stateCharge;
    }
  }

  const char* trackingText = "OFF";
  if (stateTracking && stateSearch) {
    trackingText = "RICERCA FILO";
  } else if (stateTracking) {
    trackingText = "TRACCIATURA FILO";
  }

  if (forceLogicStatePublish || (int)stateTracking != Last_StateTracking || Last_StateTrackingText != String(trackingText)) {
    if (PublishDiscoveryAndStateText(
      String(mqtt_topic_discovery) + "/sensor/mower/tracking/config",
      String(mqtt_topic_out) + "/tracking",
      "tracking",
      "mowertracking",
      "mowertracking",
      trackingText
    )) {
      Last_StateTracking = (int)stateTracking;
      Last_StateTrackingText = String(trackingText);
    }
  }

  if (forceLogicStatePublish || (int)stateError != Last_StateError) {
    if (PublishDiscoveryAndStateText(
      String(mqtt_topic_discovery) + "/sensor/mower/error/config",
      String(mqtt_topic_out) + "/error",
      "error",
      "mowererror",
      "mowererror",
      stateError ? "ERROR" : "OFF"
    )) {
      Last_StateError = (int)stateError;
    }
  }

  if (forceLogicStatePublish) {
    Last_Logic_State_Republish = millis();
  }

  for (int id = 1; id <= 6; id++) {
    if (TimerHour[id] != LastTimerHour[id] ||
        TimerMinute[id] != LastTimerMinute[id] ||
        TimerEnabled[id] != LastTimerEnabled[id] ||
        TimerAction[id] != LastTimerAction[id]) {

      if (Publish_Timer_State_To_HA(
        id,
        TimerHour[id],
        TimerMinute[id],
        TimerEnabled[id],
        TimerAction[id]
      )) {
        LastTimerHour[id]    = TimerHour[id];
        LastTimerMinute[id]  = TimerMinute[id];
        LastTimerEnabled[id] = TimerEnabled[id];
        LastTimerAction[id]  = TimerAction[id];
      }
    }
  }
}

bool Publish_Timer_State_To_HA(int id, int hour, int minute, int enabled, int action) {
  String base = String(mqtt_topic_out) + "/timer" + String(id);

  bool ok = true;
  ok = ok && client.publish((base + "/hour").c_str(), String(hour).c_str(), true);
  ok = ok && client.publish((base + "/minute").c_str(), String(minute).c_str(), true);
  ok = ok && client.publish((base + "/enabled").c_str(), String(enabled).c_str(), true);
  ok = ok && client.publish((base + "/action").c_str(), String(action).c_str(), true);

  Serial.print("PUB TIMER ");
  Serial.print(id);
  Serial.print(": ");
  Serial.print(hour);
  Serial.print(":");
  if (minute < 10) Serial.print("0");
  Serial.print(minute);
  Serial.print(" en=");
  Serial.print(enabled);
  Serial.print(" act=");
  Serial.println(action);
  return ok;
}

void PublishOTAStatus(const char* statusText) {
  LastOTAStatus = statusText;
  if (client.connected()) {
    client.publish(mqtt_topic_ota_status, statusText, true);
  }
}

void Handle_OTA_Update(const char* url) {
  if (WiFi.status() != WL_CONNECTED) {
    PublishOTAStatus("OTA_WIFI_DISCONNECTED");
    Serial.println("OTA abort: WiFi non connesso");
    return;
  }

  PublishOTAStatus("OTA_START");
  Serial.println("OTA update requested");
  Serial.print("Downloading: ");
  Serial.println(url);
  digitalWrite(LED, HIGH);

  WiFiClientSecure otaClient;
  otaClient.setInsecure();

  HTTPClient http;
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.setTimeout(60000);

  if (!http.begin(otaClient, url)) {
    PublishOTAStatus("OTA_HTTP_BEGIN_FAILED");
    Serial.println("HTTP begin failed");
    digitalWrite(LED, LOW);
    return;
  }

  int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) {
    Serial.print("HTTP GET failed, code: ");
    Serial.println(httpCode);
    PublishOTAStatus((String("OTA_HTTP_") + String(httpCode)).c_str());
    http.end();
    digitalWrite(LED, LOW);
    return;
  }

  int contentLength = http.getSize();
  if (contentLength <= 0) {
    PublishOTAStatus("OTA_INVALID_SIZE");
    Serial.println("Invalid content length");
    http.end();
    digitalWrite(LED, LOW);
    return;
  }

  Serial.print("Firmware size: ");
  Serial.println(contentLength);

  if (!Update.begin(contentLength)) {
    PublishOTAStatus("OTA_NOT_ENOUGH_SPACE");
    Serial.println("Not enough space for OTA");
    http.end();
    digitalWrite(LED, LOW);
    return;
  }

  WiFiClient* stream = http.getStreamPtr();
  size_t written = Update.writeStream(*stream);

  Serial.print("Written: ");
  Serial.print(written);
  Serial.print(" / ");
  Serial.println(contentLength);

  if (written != (size_t)contentLength) {
    PublishOTAStatus("OTA_WRITE_INCOMPLETE");
    Serial.println("OTA write incomplete");
    Update.abort();
    http.end();
    digitalWrite(LED, LOW);
    return;
  }

  if (!Update.end()) {
    Serial.print("Update error: ");
    Serial.println(Update.getError());
    PublishOTAStatus((String("OTA_ERROR_") + String(Update.getError())).c_str());
    http.end();
    digitalWrite(LED, LOW);
    return;
  }

  if (!Update.isFinished()) {
    PublishOTAStatus("OTA_NOT_FINISHED");
    Serial.println("Update not finished");
    http.end();
    digitalWrite(LED, LOW);
    return;
  }

  PublishOTAStatus("OTA_SUCCESS_RESTART");
  Serial.println("OTA update completed. Rebooting...");
  http.end();
  delay(1000);
  ESP.restart();
}

// ============================================================
// TX FUNCTIONS
// ============================================================

void Transmit_MQTT_Data_to_Mega() {
  i = transmit_MQTT_code;
  NodeMCU.print(i);
  NodeMCU.print('p');

  Serial.print("TX_Code_to_MEGA: ");
  Serial.print(i);
  Serial.println("p");
}

void Transmit_Joystick_To_Mega(int leftPct, int rightPct, int active) {
  leftPct  = constrain(leftPct,  -100, 100);
  rightPct = constrain(rightPct, -100, 100);
  active   = constrain(active, 0, 1);

  NodeMCU.print("J,L=");
  NodeMCU.print(leftPct);
  NodeMCU.print(",R=");
  NodeMCU.print(rightPct);
  NodeMCU.print(",A=");
  NodeMCU.print(active);
  NodeMCU.print('p');

  Serial.print("TX_JOYSTICK_TO_MEGA: J,L=");
  Serial.print(leftPct);
  Serial.print(",R=");
  Serial.print(rightPct);
  Serial.print(",A=");
  Serial.print(active);
  Serial.println("p");
}

void Transmit_Timer_To_Mega(int timerId, int hour, int minute, int enabled, int action) {
  timerId = constrain(timerId, 1, 6);
  hour    = constrain(hour, 0, 23);
  minute  = constrain(minute, 0, 59);
  enabled = constrain(enabled, 0, 1);
  action  = constrain(action, 1, 5);

  NodeMCU.print("T,");
  NodeMCU.print(timerId);
  NodeMCU.print(",");
  NodeMCU.print(hour);
  NodeMCU.print(",");
  NodeMCU.print(minute);
  NodeMCU.print(",");
  NodeMCU.print(enabled);
  NodeMCU.print(",");
  NodeMCU.print(action);
  NodeMCU.print(';');

  Serial.print("TX_TIMER_TO_MEGA: T,");
  Serial.print(timerId);
  Serial.print(",");
  Serial.print(hour);
  Serial.print(",");
  Serial.print(minute);
  Serial.print(",");
  Serial.print(enabled);
  Serial.print(",");
  Serial.print(action);
  Serial.println(";");

  delay(25);
}

void Transmit_Timer_Save_To_Mega() {
  NodeMCU.print("TSAVE;");
  Serial.println("TX_TIMER_TO_MEGA: TSAVE;");
  delay(25);
}

void Transmit_Timer_Request_To_Mega() {
  NodeMCU.print("TREQ;");
  Serial.println("TX_TIMER_TO_MEGA: TREQ;");
  delay(25);
}
