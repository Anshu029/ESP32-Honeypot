// ESP32 Honeypot - Attack Analysis System
// For educational and authorized penetration testing only

#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <ArduinoJson.h>

// ======================== CONFIGURATION ========================
const char* ssid = "YourWiFiName";         // CHANGE THIS
const char* password = "YourWiFiPassword";  // CHANGE THIS
const long gmtOffset_sec = 0;              // Change for your timezone
const int daylightOffset_sec = 0;

// ======================== GLOBAL VARIABLES ========================
AsyncWebServer server(80);
WiFiServer telnetServer(23);

// Attack log structure
struct AttackLog {
  String timestamp;
  String sourceIP;
  int sourcePort;
  String attackType;
  String method;
  String path;
  String details;
};

const int MAX_LOGS = 100;
AttackLog attackLogs[MAX_LOGS];
int logCount = 0;

// ======================== FUNCTION PROTOTYPES ========================
void addAttack(String ip, int port, String type, String method, String path, String details);
String getTimestamp();
String attacksToJSON();
void setupTelnetServer();
void handleTelnetConnections();
void setupHTTPServer();
void setupBanners();

// ======================== SETUP ========================
void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println();
  Serial.println("=== ESP32 Honeypot Starting ===");
  
  // Connect to WiFi
  Serial.print("Connecting to WiFi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.println("[+] Connected! IP: " + WiFi.localIP().toString());
  } else {
    Serial.println();
    Serial.println("[!] WiFi connection failed. Check credentials.");
  }
  
  // Initialize NTP
  configTime(gmtOffset_sec, daylightOffset_sec, "pool.ntp.org", "time.nist.gov");
  Serial.println("[+] NTP initialized");
  
  // Start services
  setupBanners();
  setupTelnetServer();
  setupHTTPServer();
  
  Serial.println();
  Serial.println("=== Honeypot Ready ===");
  Serial.println("Dashboard: http://" + WiFi.localIP().toString());
}

// ======================== LOOP ========================
void loop() {
  handleTelnetConnections();
  delay(10);
}

// ======================== ATTACK LOGGING ========================
void addAttack(String ip, int port, String type, String method, String path, String details) {
  if (logCount < MAX_LOGS) {
    attackLogs[logCount].timestamp = getTimestamp();
    attackLogs[logCount].sourceIP = ip;
    attackLogs[logCount].sourcePort = port;
    attackLogs[logCount].attackType = type;
    attackLogs[logCount].method = method;
    attackLogs[logCount].path = path;
    attackLogs[logCount].details = details;
    logCount++;
    
    Serial.println("[!] " + getTimestamp() + " | " + ip + ":" + String(port) + " | " + type + " | " + method + " " + path + " | " + details);
  }
}

String getTimestamp() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return "1970-01-01 00:00:00";
  }
  char buffer[20];
  strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
  return String(buffer);
}

String attacksToJSON() {
  String json = "[";
  for (int i = 0; i < logCount; i++) {
    if (i > 0) json += ",";
    json += "{";
    json += "\"timestamp\":\"" + attackLogs[i].timestamp + "\",";
    json += "\"sourceIP\":\"" + attackLogs[i].sourceIP + "\",";
    json += "\"sourcePort\":" + String(attackLogs[i].sourcePort) + ",";
    json += "\"attackType\":\"" + attackLogs[i].attackType + "\",";
    json += "\"method\":\"" + attackLogs[i].method + "\",";
    json += "\"path\":\"" + attackLogs[i].path + "\",";
    json += "\"details\":\"" + attackLogs[i].details + "\"";
    json += "}";
  }
  json += "]";
  return json;
}
