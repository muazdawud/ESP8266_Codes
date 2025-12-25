// #include <ESP8266WiFi.h>
// #include <ESP8266WiFiMulti.h>
// #include <ArduinoOTA.h>
// #include <ESP8266mDNS.h>
// #include <ESP8266WebServer.h>
// #include <LittleFS.h>

// //ESP8266WiFiMulti wifiMulti;     // Create an instance of the ESP8266WiFiMulti class, called 'wifiMulti'

// //const byte led = 13;

// ESP8266WebServer server(80);

// const char* ssid = "YieldEx_E3D8";
// const char* password = "25434019yEX";
// // const char* ssid = "Dauda's A12";
// // const char* password = "ABCD1234";

// void setup() {
//   Serial.begin(115200);         // Start the Serial communication to send messages to the computer
//   delay(10);
//   Serial.println('\n');

//   WiFi.begin(ssid, password); // add Wi-Fi networks you want to connect to
//   Serial.println("Connecting ...");
//   int i = 0;
//   while (WiFi.status() != WL_CONNECTED) { // Wait for the Wi-Fi to connect
//     delay(250);
//     Serial.print('.');
//   }
//   Serial.println('\n');
//   Serial.print("Connected to ");
//   Serial.println(WiFi.SSID());              // Tell us what network we're connected to
//   Serial.print("IP address:\t");
//   Serial.println(WiFi.localIP());           // Send the IP address of the ESP8266 to the computer

//   if(!MDNS.begin("esp8266")){
//     Serial.println("Failed to start mDNS");
//   }else{
//     Serial.println("mDNS started");
//   }
  
//   if(!LittleFS.begin()){
//     Serial.println("Failed to begin LittleFS.");
//   }

//   ArduinoOTA.setHostname("ESP8266");
//   ArduinoOTA.setPassword("esp8266");

//   // ArduinoOTA.onStart([]() {
//   //   Serial.println("Start");
//   // });
//   // ArduinoOTA.onEnd([]() {
//   //   Serial.println("\nEnd");
//   // });
//   // ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
//   //   Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
//   // });
//   // ArduinoOTA.onError([](ota_error_t error) {
//   //   Serial.printf("Error[%u]: ", error);
//   //   if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
//   //   else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
//   //   else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
//   //   else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
//   //   else if (error == OTA_END_ERROR) Serial.println("End Failed");
//   // });

//   server.on("/", [](){
//     String path = "/welcome2.html";
//     String contentType = "text/html";

//     File file = LittleFS.open(path, "r");
//     size_t sent = server.streamFile(file, contentType);
//     file.close(); 
//   });
  
//   server.onNotFound([](){
//     server.send(404, "text/plain", "404: Not Found");
//   });

//   server.begin();
//   Serial.println("HTTP server started");
//   ArduinoOTA.begin();
//   Serial.println("OTA ready");

//   pinMode(LED_BUILTIN, OUTPUT);
//   digitalWrite(LED_BUILTIN, 1);
// }

// // unsigned long previousTime = millis();

// // const unsigned long interval = 1000;

// void loop() {
//   MDNS.update(); 
//   server.handleClient();
//   ArduinoOTA.handle();
//   // unsigned long diff = millis() - previousTime;
//   // if(diff > interval) {
//   //   digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));  // Change the state of the LED
//   //   previousTime += diff;
//   // }
// }