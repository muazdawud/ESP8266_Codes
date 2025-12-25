// #include <ESP8266WiFi.h>
// #include <ESP8266WiFiMulti.h>
// #include <WiFiUdp.h>
// #include <ArduinoOTA.h>

// const char *ssid = "YieldEx_E3D8"; // The name of the Wi-Fi network that will be created
// const char *password = "25434019yEX";   // The password required to connect to it, leave blank for an open network

// ESP8266WiFiMulti wifiMulti;      // Create an instance of the ESP8266WiFiMulti class, called 'wifiMulti'

// WiFiUDP UDP;                     // Create an instance of the WiFiUDP class to send and receive

// IPAddress timeServerIP;          // time.nist.gov NTP server address
// const char* NTPServerName = "time.nist.gov";

// const int NTP_PACKET_SIZE = 48;  // NTP time stamp is in the first 48 bytes of the message

// byte NTPBuffer[NTP_PACKET_SIZE]; // buffer to hold incoming and outgoing packets

// void sendNTPpacket(IPAddress& address);

// /*__________________________________________________________SETUP__________________________________________________________*/

// void setup() {
//   Serial.begin(115200);          // Start the Serial communication to send messages to the computer
//   delay(10);
//   Serial.println("\r\n");

//   startWiFi();                   // Try to connect to some given access points. Then wait for a connection

//   startOTA();

//   startUDP();

//   if(!WiFi.hostByName(NTPServerName, timeServerIP)) { // Get the IP address of the NTP server
//     Serial.println("DNS lookup failed. Rebooting.");
//     Serial.flush();
//     ESP.restart();
//   }
//   Serial.print("Time server IP:\t");
//   Serial.println(timeServerIP);
  
//   Serial.println("\r\nSending NTP request ...");
//   sendNTPpacket(timeServerIP);  
// }

// /*__________________________________________________________LOOP__________________________________________________________*/

// unsigned long intervalNTP = 60000; // Request NTP time every minute
// unsigned long prevNTP = 0;
// unsigned long lastNTPResponse = millis();
// uint32_t timeUNIX = 0;

// unsigned long prevActualTime = 0;

// void loop() {
//   ArduinoOTA.handle();

//   unsigned long currentMillis = millis();

//   if (currentMillis - prevNTP > intervalNTP) { // If a minute has passed since last NTP request
//     prevNTP = currentMillis;
//     Serial.println("\r\nSending NTP request ...");
//     sendNTPpacket(timeServerIP);               // Send an NTP request
//   }

//   uint32_t time = getTime();                   // Check if an NTP response has arrived and get the (UNIX) time
//   if (time) {                                  // If a new timestamp has been received
//     timeUNIX = time;
//     Serial.print("NTP response:\t");
//     Serial.println(timeUNIX);
//     lastNTPResponse = currentMillis;
//   } else if ((currentMillis - lastNTPResponse) > 3600000) {
//     Serial.println("More than 1 hour since last NTP response. Rebooting.");
//     Serial.flush();
//     ESP.restart();
//   }

//   uint32_t actualTime = timeUNIX + (currentMillis - lastNTPResponse)/1000;
//   if (actualTime != prevActualTime && timeUNIX != 0) { // If a second has passed since last print
//     prevActualTime = actualTime;
//     Serial.printf("\rActual time: %d \t->   UTC time:\t%d:%d:%d   ", actualTime, getHours(actualTime), getMinutes(actualTime), getSeconds(actualTime));
//   }  
// }

// /*__________________________________________________________SETUP_FUNCTIONS__________________________________________________________*/

// void startWiFi() { // Try to connect to some given access points. Then wait for a connection
//   Serial.println("Connecting...");

//   WiFi.begin(ssid, password);
//   while(WiFi.status() != WL_CONNECTED){
//     Serial.print(".");
//     delay(500);
//   }

//   Serial.print("\nConnected to ");
//   Serial.println(WiFi.SSID());             // Tell us what network we're connected to
//   Serial.print("IP address:\t");
//   Serial.println(WiFi.localIP());
// }

// void startOTA() {
//   ArduinoOTA.setHostname("Kibris_Order");
//   ArduinoOTA.setPassword("Shop@K_O");

//   ArduinoOTA.onStart([]() {
//     Serial.println("Start");
//   });
//   ArduinoOTA.onEnd([]() {
//     Serial.println("\nEnd");
//   });
//   ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
//     Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
//   });
//   ArduinoOTA.onError([](ota_error_t error) {
//     Serial.printf("Error[%u]: ", error);
//     if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
//     else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
//     else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
//     else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
//     else if (error == OTA_END_ERROR) Serial.println("End Failed");
//   });

//   ArduinoOTA.begin();
//   Serial.println("Arduino OTA started.");
// }

// void startUDP() {
//   Serial.println("Starting UDP");
//   UDP.begin(123);                          // Start listening for UDP messages on port 123
//   Serial.print("Local port:\t");
//   Serial.println(UDP.localPort());
//   Serial.println();
// }

// /*__________________________________________________________HELPER_FUNCTIONS__________________________________________________________*/

// uint32_t getTime() {
//   if (UDP.parsePacket() == 0) { // If there's no response (yet)
//     return 0;
//   }
//   UDP.read(NTPBuffer, NTP_PACKET_SIZE); // read the packet into the buffer
//   // Combine the 4 timestamp bytes into one 32-bit number
//   uint32_t NTPTime = (NTPBuffer[40] << 24) | (NTPBuffer[41] << 16) | (NTPBuffer[42] << 8) | NTPBuffer[43];
//   // Convert NTP time to a UNIX timestamp:
//   // Unix time starts on Jan 1 1970. That's 2208988800 seconds in NTP time:
//   const uint32_t seventyYears = 2208988800UL;
//   // subtract seventy years:
//   uint32_t UNIXTime = NTPTime - seventyYears;
//   return UNIXTime;
// }

// void sendNTPpacket(IPAddress& address) {
//   memset(NTPBuffer, 0, NTP_PACKET_SIZE);  // set all bytes in the buffer to 0
//   // Initialize values needed to form NTP request
//   NTPBuffer[0] = 0b11100011;   // LI, Version, Mode

//   // send a packet requesting a timestamp:
//   UDP.beginPacket(address, 123); // NTP requests are to port 123
//   UDP.write(NTPBuffer, NTP_PACKET_SIZE);
//   UDP.endPacket();
// }

// inline int getSeconds(uint32_t UNIXTime) {
//   return UNIXTime % 60;
// }

// inline int getMinutes(uint32_t UNIXTime) {
//   return UNIXTime / 60 % 60;
// }

// inline int getHours(uint32_t UNIXTime) {
//   return (UNIXTime / 3600 % 24) + 1;
// }