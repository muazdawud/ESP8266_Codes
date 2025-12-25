// ///.....If a long time passed without touching this code, Read and trace it before establishing anomalies......///
// #include <ESP8266WiFi.h>
// #include <Arduino.h>
// #include <ESP8266HTTPClient.h>
// #include <ArduinoOTA.h>
// #include <ESP8266mDNS.h>
// #include <Hash.h>
// #include <LittleFS.h>
// #include <FS.h>
// #include <ESP8266WebServer.h>
// #include <WiFiUdp.h>
// #include <ESP8266HTTPUpdateServer.h>

// ESP8266WebServer server(80);
// WiFiUDP Udp;
// IPAddress timeServerIP;

// const char* update_username = "admin";
// const char* update_password = "esp_8266@k_O";

// const String USERNAME = "Kibris Order";
// const String PASSWORD = "Shop@K_O";

// const char* ssid = "YieldEx_E3D8";
// const char* password = "25434019yEX";

// const char* OTAName = "ESP_KIBRIS";
// const char* OTAPassword = "Shop@K_O";

// const char* mDNS_name = "esp_kibris";

// const char* NTPServerName = "time.nist.gov";
// const int NTP_PACKET_SIZE = 48;
// byte NTPBuffer[NTP_PACKET_SIZE];
// const int NTP_PORT = 123;

// File fileLFS;
// bool upload_check = false;

// void startWifi();
// void startWebServer();
// void startLittleFS();
// void StartWebSocket();
// void StartmDNS();
// void startOTA();
// void startUDP();

// // void handleFileUpload();
// // void handleFirmwareG();
// // void handleFirmwareP();

// //void handleFileReadP();
// void handleRgbControl();
// void handleBoardInfo();

// void handleNotFound();
// void handleRoot();
// bool handleHTMLRead();
// void handleHomePost();
// bool handleVerification();
// bool handleFileUpload();
// bool handleUpload();

// String formatBytes(size_t bytes);

// String streamit(String filename);
// String getCloneName(String path);
// String getContentType(String filename);

// void setup(void){
//   Serial.begin(115200);
//   delay(5);

//   startWifi();

//   startWebServer();

//   startLittleFS();

//   StartWebSocket();

//   StartmDNS();

//   startOTA();

//   startUDP();
// }

// void startWifi(){
//   Serial.begin("Connecting...");

//   WiFi.begin(ssid, password);

//   while(WiFi.status() != WL_CONNECTED){
//     Serial.print(".");
//     delay(500);
//   }
//   Serial.println("\r\n");

//   Serial.print("Connected to ");
//   Serial.println(WiFi.SSID());
//   Serial.print("IP Address: ");
//   Serial.println(WiFi.localIP());
//   Serial.print("\r\n");
// }

// void startWebServer(){
//   server.on("/", HTTP_GET, handleRoot);
//   server.on("/homepage", HTTP_POST, [](){
//     if(!handleHomePost()){
//       server.sendHeader("Location", "/?redirected=2");
//       server.send(303);
//     }
//   });
//   server.on("/uploadFile", HTTP_GET, [](){
//     if(!handleHTMLRead("/file_upload.html")){
//       handleNotFound();
//     }
//   });
//   server.on("/uploadFile", HTTP_POST, [](){
//     if(!upload_check){
//       server.sendHeader("Location", "/uploadtoserver?redirected=3");
//     }else{
//       server.sendHeader("Location", "/success?redirected=10");
//       server.send(303);
//     } 
//   }, handleFileUpload);
//   server.on("/update_firmware", HTTP_GET, [](){
//     if(!handleHTMLRead("/firmware.html")){
//       handleNotFound();
//     }
//   });
//   server.on("/verify", HTTP_POST, [](){
//     if(!handleVerification()){
//       server.send(403, "text/plain", "FAIL");
//       return;
//     }
    
//     if(!Update.hasError()){
//       server.sendHeader("Location", "/success?redirected=11");
//       server.send(303);
//     }else{
//       Update.printError(Serial);
//       server.sendHeader("Location", "/update_firmware?redirected=7");
//       server.send(303);
//     }
//   }, handleUpload);  
//   server.on("/control_led", HTTP_GET, [](){
//     if(!handleHTMLRead("/led.html")){
//       handleNotFound();
//     }
//   });
//   server.on("/control_led", HTTP_POST, [](){
//     if(!handleRgbControl()){
//       server.send("Location", "/control_led");
//       server.send(303);
//     }
//   });
//   server.on("/view_file", HTTP_GET, [](){
//     if(!handleHTMLRead("/getfile.html")){
//       handleNotFound();
//     }
//   });
//   server.on("/view_file", HTTP_POST, [](){
//     if(!handleFileRead(server.arg("filename"))){
//       server.send("Location", "/view_file?redirected=6");
//       server.send(303);
//     }
//   });
//   server.on("/board_info", HTTP_GET, [](){
//     if(!handleHTMLRead("/board_info.html")){
//       handleNotFound();
//     }
//   });
//   server.on("/success", HTTP_GET, [](){
//     if(!handleHTMLRead("/success.html")){
//       handleNotFound();
//     }
//   });
  
//   server.onNotFound(handleNotFound);

//   server.begin();
//   Serial.print("WebServer Started.");
//   Serial.print("\r\n");
// }

// void startLittleFS(){
//   LittleFS.begin();
//   Serial.print("LittleFS Started./nContents: ");
//   {
//     Dir dir = LittleFS.openDir("/");
//     while(dir.next()){
//       String filename = dir.fileName();
//       size_t filesize = dir.fileSize();
//       Serial.printf("\tFS File: %s, size: %s\r\n", filename.c_str(), formatbytes(filesize).c_str);
//     }
//     Serial.print("\r\n");
//   }
// }

// void startmDNS(){
//   if(!MDNS.begin(mDNS_name)){
//     Serial.print("Failed to start mDNS responder.");
//     Serial.print("\r\n");
//   }else{
//     Serial.print("mDNS responder started.");
//     Serial.print("\r\n");
//   }
// }

// void startOTA(){
//   ArduinoOTA.setHostname(OTAName);
//   ArduinoOTA.setPassword(OTAPassword);

//   ArduinoOTA.onStart([]() {
//     Serial.println("Start...");
//   });
//   ArduinoOTA.onEnd([]() {
//     Serial.println("\r\nEnd.");
//   });
//   ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
//     if(total) Serial.printf("Progress: %u%%\r", (progress * 100) / total);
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
//   Serial.print("ArduinoOTA started.");
//   Serial.print("\r\n");
// }

// void startUDP(){
//   Udp.begin(UDP_PORT);
//   Serial.print("NTP Server Started.");
//   Serial.print("\r\n");
// }

// String getContentType(String filename){
//   if(filename.endsWith(".html") || filename.endsWith(".hml")) return "text/html";
//   else if(filename.endsWith(".css")) return "text/html";
//   else if(filename.endsWith(".js")) return "text/html";
//   else if(filename.endsWith(".txt")) return "text/plain";
//   else if(filename.endsWith(".jpg")) return "image/jpeg";
//   else if(filename.endsWith(".ico")) return "image/x-icon";
//   else if(filename.endsWith(".png")) return "image/png";
//   else if(filename.endsWith(".gif")) return "image/gif";
//   else if(filename.endsWith(".xml")) return "text/xml";
//   else if(filename.endsWith(".pdf")) return "application/x-pdf";
//   else if(filename.endsWith(".zip")) return "application/x-zip";
//   else if(filename.endsWith(".gz")) return "application/x-gzip";
//   return "text/html";
// }

// String getCloneName(String path){
//   String contentType = getContentType(path);

//   if(contentType == "text/html") destFile = "/Clone.html";
//   else if(contentType == "text/html") destFile = "/Clone.html";
//   else if(contentType == "text/plain") destFile = "/Clone.txt";
//   else if(contentType == "image/jpeg") destFile = "/Clone.jpg";
//   else if(contentType == "image/x-icon") destFile = "/Clone.ico";
//   else if(contentType == "image/png") destFile = "/Clone.png";
//   else if(contentType == "image/gif") destFile = "/Clone.gif";
//   else if(contentType == "text/xml") destFile = "/Clone.xml";
//   else if(contentType == "application/x-pdf") destFile = "/Clone.pdf";
//   else if(contentType == "application/x-zip") destFile = "/Clone.zip";
//   else if(contentType == "application/x-gzip") destFile = "/Clone.gz";
//   return "/Clone.txt";
// }

// String streamit(String path){
//   const char* oriFile = path.c_str();
//   String cloneName = getCloneName();
//   char* destFile = cloneName.c_str();

//   File oFile = LittleFS.open(oriFile, "r");
//   File dFile = LittleFS.open(destFile, "w");

//   size_t BYTES_COPIED = 0;

//   uint8_t buf[512];
//   size_t readCount;

//   while((readCount = oFile.read(buf, sizeof(buf))) > 0){
//     dFile.write(buf, readCount);
//     BYTES_COPIED += readCount;
//   }

//   oFile.close();
//   dFile.close();

//   if(BYTES_COPIED > 0){
//     return destFile;
//   }
//   LittleFS.remove(destFile);
//   return "";
// }

// void handleNotFound(){
//   String link = WiFi.localIP();
//   String htmlMessage = 
//         "<!DOCTYPE html>"
//         "<html><head><title>404 Not Found</title>"
//         "<link class=\"head\" rel=\"icon\" type=\"image/jpg\" sizes=\"48x48\" href=\"image/favicon.jpg\"/>"
//         "<style>body { font-family: sans-serif; text-align: center; padding-top: 50px; background-color: rgb(65, 122, 122); color: azure;}</style>"
//         "</head><body>"
//         "<h1>404</h1>"
//         "<p>Sorry, the resource <b>" + server.uri() + "</b> was not found.</p>"
//         "<p>Please check the URL or return to the <a href='https://" + link + "'>homepage</a>.</p>"
//         "</body></html>";

//   server.send(404, "text/html", htmlMessage);
// }

// void handleRoot(){
//   String path = "/index.html";

//   String redirected = server.arg("redirected");
//   if(redirected == "2"){
//     String clone = streamit(path);
//     path = clone;

//     String LINE_TO_APPEND = "<p style='color:rgb(156, 16, 16);'>Username or Password is Incorrect!</p>";

//     File file = LittleFS.open(path, "a");
//     if(!file){
//       path = "/index.html";
//       file.close();
//     }else{
//       file.print(LINE_TO_APPEND);
//       file.close();
//     }
//   }

//   String contentType = getContentType(path);

//   File file = LittleFS.open(path, "r");
//   size_t sent = server.streamFile(file, contentType);
//   file.close();
// }

// bool handleHTMLRead(String filename){  
//   String fileName = filename;
//   String redirected = server.arg("redirected");

//   if(!redirected.isEmpty() && redirected != 1){
//     String clone = streamit(filename);
//     if(clone.length() > 0){
//       filename = clone;
//       String LINE_TO_APPEND;

//       if(redirected == "3"){
//         LINE_TO_APPEND = "<p style='color:rgb(156, 16, 16);'>File Upload Failed!</p>";
//       // }else if(redirected == "4"){
//       //   LINE_TO_APPEND = "<p style='color:red;'>Firmware Update Failed!</p>";
//       }else if(redirected == "6"){
//         LINE_TO_APPEND = "<p style='color:rgb(156, 16, 16);'>File Not Found!</p>";
//       }else if(redirected == "7"){
//         LINE_TO_APPEND = "<p style='color:rgb(156, 16, 16);'>Firmware Update Failed.</p>";
//       }

//       File file = LittleFS.open(filename, "a");
//       if(!file){
//         filename = fileName;
//         //return false;
//       }else{
//         file.print(LINE_TO_APPEND);
//         file.close();
//       }
//     }
//   }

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

//     String contentType = getcontentType(fileName);    

//     size_t sent = server.streamFile(file, contentType);
//     file.close();
//     return true;
//   }
  
//   return false;
// }

// bool handleHomePost(){
//   String path = "/homepage.html";

//   if(!server.hasArg("username") || !server.hasArg("password") || server.arg("username" == NULL || server.arg("password") == NULL){
//     return false;
//   }else if(server.arg("username") == USERNAME && server.arg("password") == PASSWORD){
//     bool condition = handleHTMLRead(path);
//     return condition;
//   }else{
//     return false;
//   }
// }

// bool handleVerification(){
//   if(!server.hasArg("update_password") || server.arg("update_password") == NULL){
//     return false;
//   }else if(server.arg("update_password") == update_password){
//     return true;
//   }else{
//     return false;
//   }
// }

// bool handleUpload(){
//   HTTPUpload& upload = server.upload();
//   if(upload.status == UPLOAD_FILE_START){
//     if(!Update.begin()){
//       Update.printError(Serial);
//       return false;
//     }
//   }else if(upload.status == UPLOAD_FILE_WRITE){
//     if(Update.write(upload.buf, upload.currentSize) != upload.currentSize){
//       Update.printError(Serial);
//       return false;
//     }
//   }else if(upload.status == UPLOAD_FILE_END){
//     if(Update.end(true)){
//       return true;
//     }else{
//       Update.printError(Serial);
//       return false;
//     }
//   }
//   yield();
//   return false;
// }

// bool handleFileUpload(){
//   HTTPUpload& upload = server.upload();
//   if(upload.status == UPLOAD_FILE_START){
//     String filename = upload.filename;
//     if(!filename.startsWith("/")){filename = "/" + filename;}
//     if(LittleFS.exists(filename)){upload_check = false; return upload_check;}
//     fileLFS = LittleFS.open(filename, "w");
//     filename = String();
//   }else if(upload.status == UPLOAD_FILE_WRITE){
//     if(fileLFS){
//       fileLFS.write(upload.buf, upload.currentSize);
//     }
//   }else if(upload.status == UPLOAD_FILE_END){
//     if(fileLFS){
//       fileLFS.close();
//       upload_check = true;
//       return upload_check;
//     }else{
//       upload_check = false;
//       return upload_check;
//     }
//   }
//   yield();
//   upload_check = false;
//   return upload_check;
// }


