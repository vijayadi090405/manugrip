#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <LittleFS.h>
#include <ESP8266mDNS.h>
#include <ArduinoJson.h>

const int FSR_PIN = A0;  
const int GREEN_LED_PIN = D1;
const int YELLOW_LED_PIN = D2;
const int RED_LED_PIN = D0;

char ssid[] = "[your wifi name]"; 
char pass[] = "[your wifi pswd]"; 

ESP8266WebServer server(80); 

unsigned long previousMillis = 0; 
const long interval = 750; 
bool isRecordingActive = false; 

String sessionData = "[]"; // Initial empty JSON array for sessions



void sendPressure() {
    if (!isRecordingActive) return; 
    
    int fsrReading = analogRead(FSR_PIN);
    float pressure = calibratePressure(fsrReading);
    
    server.sendHeader("Access-Control-Allow-Origin", "*");
    
    Serial.print("Pressure: ");
    Serial.print(pressure);
    Serial.println(" units");

    if (pressure > 5) { 
        digitalWrite(RED_LED_PIN, HIGH);
    } else {
        digitalWrite(RED_LED_PIN, LOW);  
    }

    String jsonResponse = "{\"pressure\":" + String(pressure, 2) + "}";
    server.send(200, "application/json", jsonResponse);
}

void handleGetSessions() {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "application/json", sessionData);
}

void handleSaveSession() {
    if (server.hasArg("plain") == false) {
        server.send(400, "text/plain", "Bad Request");
        return;
    }

    String body = server.arg("plain");
    DynamicJsonDocument doc(1024);
    deserializeJson(doc, sessionData);
    JsonArray arr = doc.as<JsonArray>();

    DynamicJsonDocument newSession(512);
    deserializeJson(newSession, body);
    arr.add(newSession);

    sessionData = "";
    serializeJson(arr, sessionData);

    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "application/json", "{\"status\": \"success\"}");
}

void handleChoose() {
    isRecordingActive = false; 
    stopFSRReading();
    
    File file = LittleFS.open("/choose.html", "r");
    if (file) {
        server.streamFile(file, "text/html");
        file.close();
    } else {
        server.send(404, "text/plain", "File Not Found");
    }
}

void handleAlogin() {
  isRecordingActive = false; 
  stopFSRReading();
  digitalWrite(GREEN_LED_PIN, HIGH); 
  digitalWrite(YELLOW_LED_PIN, LOW);  
  File file = LittleFS.open("/alogin.html", "r");
  if (file) {
    server.streamFile(file, "text/html");
    file.close();
  } else {
    server.send(404, "text/plain", "File Not Found");
  }
}


void handleUlogin() {
  isRecordingActive = false; 
  stopFSRReading();
  digitalWrite(GREEN_LED_PIN, HIGH); 
  digitalWrite(YELLOW_LED_PIN, LOW);  
  File file = LittleFS.open("/ulogin.html", "r");
  if (file) {
    server.streamFile(file, "text/html");
    file.close();
  } else {
    server.send(404, "text/plain", "File Not Found");
  }
}

void handleUrecord() {
  isRecordingActive = true; 
  digitalWrite(GREEN_LED_PIN, LOW);   
  digitalWrite(YELLOW_LED_PIN, HIGH);  
  File file = LittleFS.open("/urecord.html", "r");
  if (file) {
    server.streamFile(file, "text/html");
    file.close();
  } else {
    server.send(404, "text/plain", "File Not Found");
  }
}

void handleReadings() {
  isRecordingActive = false; 
  stopFSRReading();
  digitalWrite(GREEN_LED_PIN, LOW);   
  digitalWrite(YELLOW_LED_PIN, LOW);  
  File file = LittleFS.open("/readings.html", "r");
  if (file) {
    server.streamFile(file, "text/html");
    file.close();
  } else {
    server.send(404, "text/plain", "File Not Found");
  }
}

void setup() {
    Serial.begin(9600); 

    pinMode(GREEN_LED_PIN, OUTPUT);
    pinMode(YELLOW_LED_PIN, OUTPUT);
    pinMode(RED_LED_PIN, OUTPUT);

    WiFi.begin(ssid, pass);
    while (WiFi.status() != WL_CONNECTED) {
        delay(750);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("Connected to WiFi");
    Serial.print("NodeMCU IP Address: ");
    Serial.println(WiFi.localIP());  

    if (!LittleFS.begin()) {
        Serial.println("LittleFS Mount Failed");
        return;
    }

    if (!MDNS.begin("manugrip")) {
        Serial.println("Error setting up MDNS responder!");
        while (1) {
            delay(1000);
        }
    }
    Serial.println("mDNS responder started. You can open the web page at http://manugrip.local");

    server.on("/", handleChoose);          
    server.on("/choose.html", handleChoose);
    server.on("/alogin.html", handleAlogin);
    server.on("/ulogin.html", handleUlogin);
    server.on("/urecord.html", handleUrecord);
    server.on("/readings.html", handleReadings);
    server.on("/pressure", sendPressure);
    server.on("/getSessions", HTTP_GET, handleGetSessions);     
    server.on("/saveSession", HTTP_POST, handleSaveSession);    
    server.begin();              
    Serial.println("Web server started");
}

void loop() {
    server.handleClient();
    unsigned long currentMillis = millis();
    
    if (isRecordingActive && (currentMillis - previousMillis >= interval)) {
        previousMillis = currentMillis;
        sendPressure();
    }
    
    MDNS.update();
}

float calibratePressure(int reading) {
    float offset = 30;         // Offset to remove baseline noise (adjust based on testing)
    float scaleFactor = 0.015; // Scale factor to increase sensitivity to small changes
    return ((reading - offset) * scaleFactor + 0.3);
 
}
void stopFSRReading() {
  digitalWrite(RED_LED_PIN, LOW); 
  digitalWrite(YELLOW_LED_PIN, LOW); 
}