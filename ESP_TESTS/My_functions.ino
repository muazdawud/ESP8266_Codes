// // void handleHomePost(){
// //   String path = "/homepage.html";

// //   if(!server.hasArg("username") || !server.hasArg("password") || server.arg("username" == NULL || server.arg("password") == NULL){
// //     server.sendHeader("Location", "/?redirected=4");
// //     server.send(303);
// //     return;
// //   }else if(server.arg("username") == USERNAME && server.arg("password") == PASSWORD){
// //     String contentType = getContentType(path);

// //     File file = LittleFS.open(path, "r");
// //     size_t sent = server.streamFile(file, contentType);
// //     file.close();
// //     return;
// //   }else{
// //     server.sendHeader("Location", "/?redirected=4");
// //     server.send(303);
// //     return;
// //   }
// // }


// // server.on("/update_firmware", HTTP_POST, [](){
// //   if(!handleFirmware()){
// //     server.sendHeader("Location", "/update_firmware?redirected=4");
// //     server.send(303);
// //   }else{
// //     server.sendHeader("Location", "/success?redirected=11");
// //     server.send(303);
// //   }
// // });


// // server.on("/verify", HTTP_GET, [](){
// //   if(!handleHTMLRead("/verify.html")){
// //     handleNotFound();
// //   }
// // });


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

//void startUDP(){
//  Udp.begin(NTP_PORT);
//  Serial.print("NTP Server Started.");
//  Serial.print("\r\n");
//}



// // #define RED 12
// // #define GREEN 13
// // #define BLUE 15

// // void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) { 
// //   switch (type) {
// //     case WStype_DISCONNECTED:             
// //       Serial.printf("[%u] Disconnected!\n", num);
// //       break;
// //     case WStype_CONNECTED: {              
// //         IPAddress ip = webSocket.remoteIP(num);
// //         Serial.printf("[%u] Connected from %d.%d.%d.%d url: %s\n", num, ip[0], ip[1], ip[2], ip[3], payload);
// //         rainbow = false;                 
// //       }
// //       break;
// //     case WStype_TEXT:                     
// //       Serial.printf("[%u] get Text: %s\n", num, payload);
// //       char*  copy = (char*) payload;
// //       if (payload[0] == 'R'){           
// //         if(strcmp(copy, "R On") == 0){
// //           digitalWrite(RED, HIGH);
// //         }else if(strcmp(copy, "R Off") == 0){
// //           digitalWrite(RED, LOW);
// //         }
// //       } else if (payload[0] == 'G') {             
// //         if(strcmp(copy, "G On") == 0){
// //           digitalWrite(GREEN, HIGH);
// //         }else if(strcmp(copy, "G Off") == 0){
// //           digitalWrite(GREEN, LOW);
// //         }
// //       } else if (payload[0] == 'B') {        
// //         if(strcmp(copy, "B On") == 0){
// //           digitalWrite(BLUE, HIGH);
// //         }else if(strcmp(copy, "B Off") == 0){
// //           digitalWrite(BLUE, LOW);
// //         }
// //       } else if (payload[0] == 'A') {
// //         if(strcmp(copy, "A On") == 0){
// //           digitalWrite(RED, LOW);
// //           digitalWrite(GREEN, LOW);
// //           digitalWrite(BLUE, LOW);
// //           rainbow = true;
// //         }else if(strcmp(copy, "A Off") == 0){
// //           rainbow = false;
// //         }
// //       }
// //       break;
// //   }
// // }

// // void startOTA(){
// //   ArduinoOTA.setHostname(OTAName);
// //   ArduinoOTA.setPassword(OTAPassword);

// //   ArduinoOTA.onStart([]() {
// //     Serial.println("Start...");
// //   });
// //   ArduinoOTA.onEnd([]() {
// //     Serial.println("\r\nEnd.");
// //   });
// //   ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
// //     if(total) Serial.printf("Progress: %u%%\r", (progress * 100) / total);
// //   });
// //   ArduinoOTA.onError([](ota_error_t error) {
// //     Serial.printf("Error[%u]: ", error);
// //     if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
// //     else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
// //     else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
// //     else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
// //     else if (error == OTA_END_ERROR) Serial.println("End Failed");
// //   });

// //   ArduinoOTA.begin();
// //   Serial.print("ArduinoOTA started.");
// //   Serial.print("\r\n");
// // }




// String generateSecureToken();
// bool handleHomePost();

// String SESSION_COOKIE_NAME = "a_diff_dimension"
// String token;
// String setCookieHeader;
// long maxAge;
// String current_token;

// String generateSecureToken(){
//   int length_bytes = 32;

//   String hexString = "";

//   uint8_t buffer[length_bytes];

//   os_get_random(buffer, length_bytes);
  
//   for (int i = 0; i < length_bytes; i++) {
//     char hex[3];
//     sprintf(hex, "%02x", buffer[i]); 
//     hexString += hex;
//   }
//   return hexString;
// }

// bool handleHomePost(){
//   String path = "/homepage.html";

//   if(!server.hasArg("username") || !server.hasArg("password") || server.arg("username") == NULL || server.arg("password") == NULL){ 
//     return false;
//   }else if(server.arg("username") == USERNAME && server.arg("password") == PASSWORD){
//     maxAge = 7 * 24 * 60 * 60;
//     token = generateSecureToken();
//     current_token = token;
//     setCookieHeader = String(SESSION_COOKIE_NAME) + "=" + token + "; Path=/; Max-Age=" + maxAge;
//     server.sendHeader("Set-Cookie", setCookieHeader);

//     bool condition = handleHTMLRead(path); 
//     return condition;  
//   }else{
//     return false;
//   }
// }



// bool compareCookies(const char* cookie){
//   size_t LENGTH = 128;
//   uint8_t buffer[LENGTH];
//   size_t rbytes;

//   size_t cookie_len = strlen(cookie);

//   File file = LittleFS.open(cookie_file, "r");
//   if(!file){
//     return false;
//   }
//   while(file.available()){
//     rbytes = file.readBytesUntil('\r', buffer, LENGTH);
//     file.read(); 
//     file.read();

//     if(rbytes > 0 && rbytes == cookie_len){
//       if(strncmp((const char*)buffer, cookie, cookie_len) == 0){
//         file.close();
//         return true;
//       }
//     }
//   }

//   file.close();
//   return false;
// }

// inline size_t checkLine(){
//   size_t count = 0;
//   size_t TEMP_LENGTH = 128;
//   uint8_t temp_buffer[TEMP_LENGTH];

//   File fls = LittleFS.open(cookie_file, "r");
//   if (!fls) {
//     return 0;
//   }
//   while(file.available()){
//     size_t bytesRead = fls.readBytesUntil('\n', temp_buffer, TEMP_LENGTH);
    
//     if (bytesRead > 0 || fls.available()) {
//         count++;
//     }
//   }

//   return count;
// }

// bool setCookie(){
//   size_t line_count = checkLine();
//   const char* clone_cookie_file = "/cookie_file2.txt";
//   size_t inFile_line_count = 0;
//   const uint8_t NEW_LINE_BYTES[] = {'\r', '\n'};
//   size_t NEW_LINE_SIZE = 2;

//   if(line_count >= 10){
//     size_t LENGTH = 128;
//     uint8_t buffer[LENGTH];
//     size_t recievedBytes;

//     File myFile = LittleFS.open(cookie_file, "r");
//     if(LittleFS.exists(clone_cookie_file)){
//       LittleFS.remove(clone_cookie_file);
//     }
//     File cloneFile = LittleFS.open(clone_cookie_file, "w");

//     if(!myFile || !cloneFile){
//       return false;
//     }

//     while(myFile.available()){
//       recievedBytes = myFile.readBytesUntil('\r', buffer, LENGTH);
//       myFile.read(); myFile.read();
//       inFile_line_count++;
//       if(inFile_line_count < 2){
//         continue;
//       }else{
//         cloneFile.write(buffer, recievedBytes);
//         cloneFile.write(NEW_LINE_BYTES, NEW_LINE_SIZE);
//         delay(2);
//       }
//     }

//     myFile.close();
//     cloneFile.close();
//     LittleFS.remove(cookie_file);
//     LittleFS.rename(clone_cookie_file, cookie_file);
//   }

//   maxAge = 7 * 24 * 60 * 60;
//   Token = generateSecureToken();
//   current_token = Token;

//   File file = LittleFS.open(cookie_file, "a");
  
//   if(!file){
//     return false;
//   }

//   file.write((const uint8_t*)current_token.c_str(), current_token.length());
//   file.write(NEW_LINE_BYTES, NEW_LINE_SIZE);
//   file.close();

//   setCookieHeader = String(SESSION_COOKIE_NAME) + "=" + Token + "; Path=/; Max-Age=" + maxAge + "HttpOnly; SameSite=Strict";
//   server.sendHeader("Set-Cookie", setCookieHeader);

//   return true;
// }