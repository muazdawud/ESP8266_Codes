// #include <Arduino.h>
// #include <ESP8266WebServer.h>
// #include <ESP8266WiFi.h>
// #include <WebSocketsServer.h>
// #include <ESP8266mDNS.h>
// #include <LittleFS.h>
// #include <FS.h>
// #include <Hash.h>

// // #ifndef STASSID
// // #define STASSID "YieldEx_E3D8"
// // #define STAPSK "25434019yEX"
// // #endif

// #ifndef STASSID
// #define STASSID "Dauda's A12"
// #define STAPSK "ABCD1234"
// #endif

// const char* SSID = STASSID;
// const char* PASSWORD = STAPSK;
// const char* name = "esp8266";

// ESP8266WebServer server(80);
// WebSocketsServer webSocket(81);
// IPAddress ip;

// void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length);

// void setup(void){
//   Serial.begin(115200);
//   delay(5);
//   Serial.println("Serial Com Started.");

//   startWifi();

//   startServer();

//   startWebSocket();

//   startMdns();
  
//   startLittleFS();
// }

// void loop(void){
//   server.handleClient();
//   webSocket.loop();
//   MDNS.update();
// }

// void startWifi(){
//   WiFi.begin(SSID, PASSWORD);

//   Serial.println("Connecting...");

//   while(WiFi.status() != WL_CONNECTED){
//     delay(500);
//     Serial.print(".");
//   }
//   Serial.println();
  
//   Serial.printf("Connected to: %s\n", SSID);
//   Serial.printf("IP Address: %s\n", WiFi.localIP().toString().c_str());
// }

// void startServer(){
//   server.on("/", HTTP_GET, handleRoot);
//   server.on("/control_led", HTTP_GET,  [](){
//     handleHTMLRead("/control_led.html");
//     });
//   server.on("/view_file", HTTP_GET, [](){
//     handleHTMLRead("/view_file.html");
//   });

//   server.onNotFound(handleNotFound);

//   server.begin();
//   Serial.println("Web Server Started.");
// }

// void startWebSocket(){
//   webSocket.begin();
//   webSocket.onEvent(webSocketEvent);
//   Serial.println("WebSocket Started.");
// }

// void startLittleFS(){
//   LittleFS.begin();
//   Serial.printf("LittleFS Started./nContents: /n");
//   {
//     Dir dir = LittleFS.openDir("/");
//     while(dir.next()){
//       String filename = dir.fileName();
//       size_t filesize = dir.fileSize();
//       Serial.printf("\tFS File: %s; Size: %s\n", filename.c_str(), formatBytes(filesize).c_str());
//     }
//     Serial.println();
//   }
// }
// void startMdns(){
//   MDNS.begin(name);
//   Serial.println("MDNS Started.");
// }

// String getContentType(String filename){
//   if(filename.endsWith(".html") || filename.endsWith(".hml")) return "text/html";
//   else if(filename.endsWith(".css")) return "text/css";
//   else if(filename.endsWith(".js")) return "application/javascript";
//   else if(filename.endsWith(".txt")) return "text/plain";
//   else if(filename.endsWith(".jpg")) return "image/jpeg";
//   else if(filename.endsWith(".ico")) return "image/x-icon";
//   else if(filename.endsWith(".png")) return "image/png";
//   else if(filename.endsWith(".gif")) return "image/gif";
//   else if(filename.endsWith(".xml")) return "text/xml";
//   else if(filename.endsWith(".pdf")) return "application/x-pdf";
//   else if(filename.endsWith(".zip")) return "application/x-zip";
//   else if(filename.endsWith(".gz")) return "application/x-gzip";
//   return "text/plain";
// }

// void handleNotFound(){
//   if (!handleHTMLRead(server.uri())) {
//     handleHTMLRead("/not_found.html");
//   }
// }

// void handleRoot(){
//   String path = "/index.html";

//   handleHTMLRead(path);
// }

// bool handleHTMLRead(String filename){  
//   String fileName = filename;
  
//   if(filename.endsWith("/")){filename += "index.html";}

//   String pathWithgz = filename + ".gz";

//   if(LittleFS.exists(pathWithgz) || LittleFS.exists(filename)){
//     if(LittleFS.exists(pathWithgz)){
//       filename = pathWithgz;
//     }

//     File file = LittleFS.open(filename, "r");

//     if(!file){
//       return false;
//     }

//     if(filename.endsWith(".gz")){
//       server.sendHeader("Content-Encoding", "gzip");
//     }

//     String contentType = getContentType(fileName);    

//     size_t sent = server.streamFile(file, contentType);
//     file.close();
//     return true;
//   }
  
//   return false;
// }

// String formatBytes(size_t bytes) { // convert sizes in bytes to KB and MB
//   if (bytes < 1024) {
//     return String(bytes) + "B";
//   } else if (bytes < (1024 * 1024)) {
//     return String(bytes / 1024.0) + "KB";
//   } else{
//     return String(bytes / 1024.0 / 1024.0) + "MB";
//   }
// }

// void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
//   switch (type) {
//     case WStype_DISCONNECTED:             
//       Serial.printf("[%u] Disconnected!\n", num);
//       break;
//     case WStype_CONNECTED: {              
//         ip = webSocket.remoteIP(num);
//         Serial.printf("[%u] Connected from %d.%d.%d.%d url: %s\n", num, ip[0], ip[1], ip[2], ip[3], payload);
//       }
//       break;
//     case WStype_TEXT:                     
//       Serial.printf("[%u] get Text: %s\n", num, payload);
//       char* copy = (char*) payload;
//       if (payload[0] == 'R'){           
//         if(strcmp(copy, "R On") == 0){
//           Serial.println("Red LED is HIGH");
//         }else if(strcmp(copy, "R Off") == 0){
//           Serial.println("Red LED is LOW");
//         }
//       } else if (payload[0] == 'G') {             
//         if(strcmp(copy, "G On") == 0){
//           Serial.println("Green LED is HIGH");
//         }else if(strcmp(copy, "G Off") == 0){
//           Serial.println("Green LED is LOW");
//         }
//       } else if (payload[0] == 'B') {        
//         if(strcmp(copy, "B On") == 0){
//           Serial.println("Blue LED is HIGH");
//         }else if(strcmp(copy, "B Off") == 0){
//           Serial.println("Blue LED is LOW");
//         }
//       } else if (payload[0] == 'A') {
//         if(strcmp(copy, "A On") == 0){
//           Serial.println("Red LED is LOW");
//           Serial.println("Green LED is LOW");
//           Serial.println("Blue LED is LOW");
//           Serial.println("Rainbow is HIGH");
//         }else if(strcmp(copy, "A Off") == 0){
//           Serial.println("Rainbow is LOW");
//         }
//       } else if (payload[0] == '/') {
//         Serial.printf("File to be sent: %s\n", payload);
//         const int CHUNK_SIZE = 512; 
//         char buff[CHUNK_SIZE]; 
//         int bytesRead = 0;

//         File file = LittleFS.open(copy, "r");

//         if(!file){
//           Serial.println("File Not Found");
//           webSocket.sendTXT(num, "File Not Found.");
//           webSocket.sendTXT(num, "EOF_SENT");
//           return;
//         }

//         webSocket.sendTXT(num, "Requesting file: ");
        
//         while (file.available()) {
//           bytesRead = file.readBytes(buff, CHUNK_SIZE);
          
//           // buff[bytesRead] = '\0';
//           // String chunkToSend((const char*)buff);
          
//           webSocket.sendBIN(num, (uint8_t*)buff, bytesRead);
//           delay(5);
//         }
//         file.close();
//         webSocket.sendTXT(num, "EOF_SENT");
//       }
//       break;
//   }
// }