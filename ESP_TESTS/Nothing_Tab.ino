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