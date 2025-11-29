#include <ESP8266WiFi.h>
#include <Arduino.h>
#include <user_interface.h>
#include <ESP8266mDNS.h>
#include <Hash.h>
#include <LittleFS.h>
#include <ESP8266WebServer.h>
#include <ESP8266HTTPUpdateServer.h>
#include <WebSocketsServer.h>


#define LED_RED     12          
#define LED_GREEN   13
#define LED_BLUE    15
#define EEPROM_SIZE 128
#define SSID_AD     0
#define PASS_AD     64


IPAddress ip;
ESP8266WebServer server(80);
WebSocketsServer webSocket(81);


const char* cookie_file = "/secure/cookies.txt";
const char* path_to_wifi = "/secure/wifi.txt";
String SESSION_COOKIE_NAME = "a_diff_dimension";
bool upload_check = false;
String setCookieHeader;
size_t check_start = 1;
String current_token;
bool rainbow = false;
String Token = "";
size_t prevMillis;
size_t time_ch;
size_t hue = 0;
File fileLFS;
long maxAge;


const char* update_password = "1234A678";
const char* mDNS_name = "esp";
const String USERNAME = "Admin";
const String PASSWORD = "admin";
String password;
String ssid;


void StartmDNS();
void startWifi();
void startLittleFS();
void startWebServer();
void StartWebSocket();


void handleRoot();
bool handleUpload();
void handleNotFound();
void handleHomePost();
void handleFileUpload();
bool handleVerification();
bool handleHTMLRead(String filename);
void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length);


bool checkAuth();
bool setCookie();
void setHue(size_t hue);
inline size_t checkLine();
String generateSecureToken();
String formatBytes(size_t bytes);
String getContentType(String filename);
bool compareCookies(const char* cookie);


void setup(void){
  Serial.begin(115200);
  delay(5);
  Serial.printf("\r\n");
  Serial.printf("\r\n");
  Serial.println("Serial Communication started.");
  Serial.println("This is an Updated Firmware.");

  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);

  startLittleFS();

  startWifi();

  startWebServer();

  startWebSocket();

  startmDNS();

  if(check_start == 1){
    File f = LittleFS.open("/secure/cookies.txt", "w");
    if(f){
      f.close();
      Serial.println("Cookies File has been erased.");
    }else{
      Serial.println("Cookies File erase failed.");
    }
  }

  time_ch = millis();
  prevMillis = millis();
}

void loop(){
  server.handleClient();
  webSocket.loop();
  MDNS.update();

  if(millis() > (time_ch+60000)){
    Serial.printf("\r\n");
    time_ch = millis();
    Serial.println("Checking Connection");
    if(WiFi.status() != WL_CONNECTED){
      Serial.println("Re-establishing connection.");
      startWifi();
    }
    Serial.println("Connected.");
  }

  if(rainbow) {                               
    if(millis() > prevMillis + 30) {          
      if(++hue == 360){
        hue = 0;
      }
      setHue(hue);                         
      prevMillis = millis();
    }
  }
}

void startWifi(){
  Serial.printf("\r\n");
  Serial.println("Starting WiFi.");
  Serial.println("Connecting...");
  

    size_t LENGTH = 64;
    char buffer[LENGTH + 1];
    size_t rbytes;
    int cnt = 0; 

    Serial.print("Attempting to open path: ");
    Serial.println(path_to_wifi);

    File file = LittleFS.open(path_to_wifi, "r");

    if(!file){
      Serial.println("File not found.");
      return;
    }else{
      Serial.println("File found.");

      while(file.available()){
        rbytes = file.readBytesUntil('\n', buffer, LENGTH);
        buffer[rbytes] = '\0';
        ssid = String(buffer);
        ssid.trim();

        if(ssid.length() > 0){
          Serial.print("SSID (Value): [");
          Serial.print(ssid); 
          Serial.println("]");
          break;
        }
      }
      
      while(file.available()){
        rbytes = file.readBytesUntil('\n', buffer, LENGTH);
        buffer[rbytes] = '\0';
        password = String(buffer);
        password.trim();

        if(password.length() > 0){
          Serial.print("PASSWORD (Value): [");
          Serial.print(password); 
          Serial.println("]");
          break;
        }
      }
      file.close();
    }

  WiFi.begin(ssid.c_str(), password.c_str());

  while(WiFi.status() != WL_CONNECTED){
    Serial.print(".");
    delay(500);
  }
  Serial.println("\r\n");

  Serial.print("Connected to ");
  Serial.println(WiFi.SSID());
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void startWebServer(){
  server.on("/", HTTP_GET, handleRoot);

  server.on("/login", HTTP_POST, handleHomePost);
  server.on("/homepage", HTTP_GET, []{
    if(!handleHTMLRead("/homepage.html")){
      handleNotFound();
    }
  });

  server.on("/update_firmware", HTTP_POST, [](){
    if(!handleHTMLRead("/update_firmware.html")){
      handleNotFound();
    }
  });
  server.on("/verify", HTTP_POST, [](){
    Serial.printf("\r\n");
    if(!handleVerification()){
      server.sendHeader("Location", "/update_firmware");
      server.send(307, "text/plain", "FAIL");
      return;
    }
    
    if(!Update.hasError()){
      Serial.println("Firmware update done successfully.");
      server.sendHeader("Location", "/success");
      server.send(303);
    }else{
      Serial.println("`Firmware Update Error.` Aborting...");
      Update.printError(Serial);
      server.sendHeader("Location", "/update_firmware");
      server.send(307, "text/plain", "FAIL");
    }
  }, handleUpload);

  server.on("/file_upload", HTTP_POST, [](){
    if(!handleHTMLRead("/file_upload.html")){
      handleNotFound();
    }
  });
  
  server.on("/_upload", HTTP_POST, [](){
    Serial.printf("\r\n");
    if(!upload_check){
      Serial.println("`LittleFS Upload Error.` Aborting...");
      server.sendHeader("Location", "/file_upload");
      server.send(307, "text/plain", "FAIL");
    }else{
      Serial.println("LittleFS Upload done successfully.");
      server.sendHeader("Location", "/success");
      server.send(303);
    } 
  }, handleFileUpload);  

  server.on("/control_led", HTTP_POST, [](){
    if(!handleHTMLRead("/control_led.html")){
      handleNotFound();
    }
  });

  server.on("/view_file", HTTP_POST, [](){
    if(!handleHTMLRead("/view_file.html")){
      handleNotFound();
    }
  });

  server.on("/change_credential", HTTP_POST, [](){
    if(!handleHTMLRead("/change__credentials.html")){
      handleNotFound();
    }
  });

  server.on("/update_cred", HTTP_POST, [](){
    Serial.printf("\r\n");
    Serial.println("Updating Connection Credentials.");

    if(server.hasArg("ssid") && server.hasArg("password")){
      if(server.hasArg("verify")){
        if(server.arg("verify") == update_password){
          String new_ssid = server.arg("ssid");
          String new_password = server.arg("password");

          new_ssid.trim();
          new_password.trim();

          const uint8_t NEW_LINE_BYTES[] = {'\r', '\n'};
          size_t NEW_LINE_SIZE = 2;

          File file = LittleFS.open(path_to_wifi, "w");
          if(!file){
            Serial.println("Credentials Update Failed.");
            server.sendHeader("Location", "/change_credential");
            server.send(307, "text/plain", "Credentials couldn';'t be updated.");
            return;
          }
          file.write((const char*)new_ssid.c_str(), new_ssid.length());
          file.write(NEW_LINE_BYTES, NEW_LINE_SIZE);
          file.write((const char*)new_password.c_str(), new_password.length());
          file.write(NEW_LINE_BYTES, NEW_LINE_SIZE);
          file.close();
          
          Serial.println("Credentials Updated Successfully.");

          server.sendHeader("Location", "/success");
          server.send(303);
        }else{
          Serial.println("Credentials Update Failed.");
          server.sendHeader("Location", "/change_credential");
          server.send(307, "text/plain", "Credentials couldn't be updated.");
          return;
        }
      }else{
        Serial.println("Credentials Update Failed.");
        server.sendHeader("Location", "/change_credential");
        server.send(307, "text/plain", "Credentials couldn't be updated.");
      }
    }else{
      Serial.println("Credentials Update Failed.");
      server.sendHeader("Location", "/change_credential");
      server.send(307, "text/plain", "Credentials couldn't be updated.");
    }
  });

  server.on("/success", HTTP_GET, [](){
    if(!handleHTMLRead("/success.html")){
      handleNotFound();
    }
  });
  
  server.onNotFound(handleNotFound);
  server.collectHeaders("User-Agent", "Cookie");

  server.begin();
  Serial.println("WebServer Started.");
}

void startWebSocket(){
  Serial.printf("\r\n");
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  Serial.println("WebSocket Responder started.");
}
void startmDNS(){
  Serial.printf("\r\n");
  if(!MDNS.begin(mDNS_name)){
    Serial.println("Failed to start mDNS responder.");
  }else{
    Serial.println("mDNS responder started.");
  }
}

void startLittleFS(){
  Serial.printf("\r\n");
  LittleFS.begin();
  Serial.print("LittleFS Started.\nContents: \r\n");
  {
    Dir dir = LittleFS.openDir("/");
    while(dir.next()){
      String filename = dir.fileName();
      size_t filesize = dir.fileSize();

      if(filename == "secure"){
        Serial.printf("\t   FS File: %s, size: %s\r\n", filename.c_str(), formatBytes(filesize).c_str());
        Dir root = LittleFS.openDir("/secure");
        while(root.next()){
          filename = root.fileName();
          filesize = root.fileSize();

          Serial.printf("\t\t   FS File: %s, size: %s\r\n", filename.c_str(), formatBytes(filesize).c_str());
        }
      }else{
        Serial.printf("\t   FS File: %s, size: %s\r\n", filename.c_str(), formatBytes(filesize).c_str());
      }
    }
  }
}

String formatBytes(size_t bytes) { 
  if (bytes < 1024) {
    return String(bytes) + "B";
  } else if (bytes < (1024 * 1024)) {
    return String(bytes / 1024.0) + "KB";
  } else{
    return String(bytes / 1024.0 / 1024.0) + "MB";
  }
}

String getContentType(String filename){
  if(filename.endsWith(".html") || filename.endsWith(".hml")) return "text/html";
  else if(filename.endsWith(".css")) return "text/css";
  else if(filename.endsWith(".js")) return "application/javascript";
  else if(filename.endsWith(".txt")) return "text/plain";
  else if(filename.endsWith(".jpg")) return "image/jpeg";
  else if(filename.endsWith(".ico")) return "image/ico";
  else if(filename.endsWith(".png")) return "image/png";
  else if(filename.endsWith(".gif")) return "image/gif";
  else if(filename.endsWith(".xml")) return "text/xml";
  else if(filename.endsWith(".pdf")) return "application/x-pdf";
  else if(filename.endsWith(".zip")) return "application/x-zip";
  else if(filename.endsWith(".gz")) return "application/x-gzip";
  return "text/plain";
}

bool checkAuth(){
  Serial.printf("\r\n");

  if(server.hasHeader("Cookie")){
    String cookieHeader = server.header("Cookie");
    String receivedToken;
  
    Serial.println("Checking Authentication cookie");
    Serial.print("Cookie header: ");
    Serial.println(cookieHeader);
    
    if (cookieHeader.length() > 0) {
      Serial.println("Collecting Cookie from client.");
      Serial.println();
      int tokenIndex = cookieHeader.indexOf(SESSION_COOKIE_NAME + "=");
      if (tokenIndex != -1) {
        receivedToken = cookieHeader.substring(tokenIndex + String(SESSION_COOKIE_NAME).length() + 1);
  
        int endOfToken = receivedToken.indexOf(';');
        if (endOfToken != -1) {
          receivedToken = receivedToken.substring(0, endOfToken);
        }
        receivedToken.trim();
      }
      Serial.printf("Recieved Cookie: %s\r\n", receivedToken.c_str());
    }
  
    if (compareCookies(receivedToken.c_str())) {
      Serial.println("Validation is true.");
      return true; 
    }

    Serial.println("Validation is false.");
    return false;
  }else{
    Serial.println("Cookie Header not Found.");
    return false;
  }
}

String generateSecureToken(){
  int length_bytes = 32;

  String hexString = "";

  uint8_t buffer[length_bytes];

  os_get_random(buffer, length_bytes);
  
  for (int i = 0; i < length_bytes; i++) {
    char hex[3];
    sprintf(hex, "%02x", buffer[i]); 
    hexString += hex;
  }
  return hexString;
}

inline size_t checkLine(){
  Serial.printf("\r\n");
  Serial.println("Checking cookie count.");
  size_t count = 0;
  size_t TEMP_LENGTH = 64;
  uint8_t temp_buffer[TEMP_LENGTH];

  File fls = LittleFS.open(cookie_file, "r");
  if (!fls) {
    Serial.println("File not found.");
    return 0;
  }
  while(fls.available()){
    size_t bytesRead = fls.read(temp_buffer, TEMP_LENGTH);
    fls.read();fls.read();
    Serial.print("Readed Byte from file while count: ");
    Serial.write(temp_buffer, bytesRead);
    Serial.printf("\r\n");
    
    if ((bytesRead > 0) && (bytesRead == TEMP_LENGTH)) {
        count++;
    }
    Serial.printf("Line Count: %d\r\n", count);
  }

  fls.close();
  return count;
}

bool setCookie(){
  Serial.printf("\r\n");
  Serial.println("Setting Cookie.");
  size_t line_count = checkLine();
  const char* clone_cookie_file = "/cookie_file2.txt";
  size_t inFile_line_count = 0;
  const uint8_t NEW_LINE_BYTES[] = {'\r', '\n'};
  size_t NEW_LINE_SIZE = 2;

  if(line_count >= 10){
    Serial.println("Line count is = 10. Performing minus cookie.");
    size_t LENGTH = 64;
    uint8_t buffer[LENGTH];
    size_t recievedBytes;

    File myFile = LittleFS.open(cookie_file, "r");
    File cloneFile = LittleFS.open(clone_cookie_file, "w");

    if(!myFile || !cloneFile){
      Serial.println("File not found.");
      return false;
    }

    while(myFile.available()){
      recievedBytes = myFile.read(buffer, LENGTH);
      myFile.read();myFile.read();
      Serial.printf("Buffer : ");
      Serial.write(buffer, recievedBytes);
      Serial.printf("\r\n");
      inFile_line_count++;
      if(inFile_line_count < 2 || recievedBytes == 0){
        Serial.println("Skipped line 1.");
        continue;
      }else{
        Serial.print("Writing to clone. Buffer: ");
        Serial.write(buffer, recievedBytes);
        Serial.println();
        cloneFile.write(buffer, recievedBytes);
        cloneFile.write(NEW_LINE_BYTES, NEW_LINE_SIZE);
        delay(2);
      }
    }

    myFile.close();
    cloneFile.close();
    LittleFS.remove(cookie_file);
    LittleFS.rename(clone_cookie_file, cookie_file);
    Serial.println("Removing cookie done.");
  }
  Serial.println("Adding Cookie to server and to file.");
  maxAge = 7 * 24 * 60 * 60;
  Token = generateSecureToken();
  Serial.printf("Secure Token: %s, Size: %d\r\n", Token.c_str(), Token.length());

  if(Token.length() != 64){
    Serial.printf("Cookie Generator provided an incompatible cookie, Size: %d, Cookie: %s\r\n", Token.length(), Token.c_str());
    return false;
  }

  current_token = Token;

  File file = LittleFS.open(cookie_file, "a");
  
  if(!file){
    Serial.println("File not found.");
    return false;
  }

  file.write((const uint8_t*)current_token.c_str(), current_token.length());
  file.write(NEW_LINE_BYTES, NEW_LINE_SIZE);
  file.close();

  setCookieHeader = String(SESSION_COOKIE_NAME) + "=" + Token + "; Path=/; Max-Age=" + maxAge + "HttpOnly; SameSite=Strict";
  server.sendHeader("Set-Cookie", setCookieHeader);
  Serial.println("Setting and saving header done successfuly.");
  return true;
}

bool compareCookies(const char* cookie){
  Serial.printf("\r\n");
  Serial.println("Comparing Cookies.");
  size_t LENGTH = 64;
  uint8_t buffer[LENGTH];
  size_t rbytes;

  size_t cookie_len = strlen(cookie);

  if(cookie_len != LENGTH){
    Serial.printf("Cookie length: %d, not valid for the 64byte check.\r\n", cookie_len);
    return false;
  }

  File file = LittleFS.open(cookie_file, "r");
  if(!file){
    Serial.println("File not found.");
    return false;
  }
  while(file.available()){
    Serial.print("In for cookie comparison. Buffer: ");
    rbytes = file.read(buffer, LENGTH);
    file.read(); file.read(); 
    Serial.write(buffer, rbytes);
    Serial.printf("\r\n");
    Serial.printf("Received (from file) Length: %d,    Cookie Length: %d\r\n", rbytes, cookie_len);
    if(rbytes > 0 && rbytes == cookie_len){
      Serial.println("Cookie Length are the same.");
      if(strncmp((const char*)buffer, cookie, cookie_len) == 0){
        Serial.println("Comparison is correct");
        file.close();
        return true;
      }
    }

    Serial.println("Iterated but without a valid cookie.");
  }

  file.close();
  Serial.println("Cookie not found.");
  return false;
}

void handleNotFound(){
  Serial.printf("\r\n");
 if (!handleHTMLRead(server.uri())) {
    Serial.printf("Error: `Resource not Found`.\r\n");
    handleHTMLRead("/not_found.html");
 }
}

void handleRoot(){
  Serial.printf("\r\n");
  Serial.println("Inside Root'/' post.");
  
  String path = "/index.html";

  String contentType = "text/html";

  File file = LittleFS.open(path, "r");
  size_t sent = server.streamFile(file, contentType);
  file.close();
  Serial.println("Index Page sent.");
}

void handleHomePost(){
  Serial.printf("\r\n");
  Serial.println("Inside Homepage post.");
  if(!server.hasArg("username") || !server.hasArg("password") || server.arg("username") == NULL || server.arg("password") == NULL){ 
    Serial.println("Wrong Information passed.");
    server.send(401, "text/plain", "Unauthorized");
    return;
  }else if(server.arg("username") == USERNAME && server.arg("password") == PASSWORD){
    if(setCookie()){
      Serial.println("Cookie set successfully.");
      server.sendHeader("Location", "/homepage");
      server.send(200, "text/plain", "Login Successful. Redirecting...");
      return;
    }else{
      Serial.println("Server Error.");
      server.send(500, "text/plain", "Server Error.");
      return;
    }
  }else{
    Serial.println("Wrong Information passed.");
    server.send(401, "text/plain", "Unauthorized");
    return;
  }
}

bool handleHTMLRead(String filename){  
  Serial.printf("\r\n");
  Serial.println("Inside HTML Read Function");
  Serial.printf("Sending %s information to server.\r\n", filename.c_str());
  String fileName = filename;

  if(!checkAuth()){
    Serial.println("Validation is false.");
    server.sendHeader("Location", "/");
    server.send(303, "text/plain", "Unauthorized Access");
    return true;
  }

  Serial.println("Validation is true.");
  if(filename.endsWith("/")){fileName += "index.html";}

  String pathWithgz = filename + ".gz";

  if(LittleFS.exists(pathWithgz) || LittleFS.exists(fileName)){
    if(LittleFS.exists(pathWithgz)){
      fileName = pathWithgz;
    }

    File file = LittleFS.open(fileName, "r");

    if(!file){
      Serial.println("File not found.");
      return false;
    }
    Serial.println("File found.");
    if(fileName.endsWith(".gz")){
      server.sendHeader("Content-Encoding", "gzip");
    }

    String contentType = getContentType(fileName);    

    size_t sent = server.streamFile(file, contentType);
    file.close();
    Serial.printf("%s information sent.", filename.c_str());
    Serial.printf("\r\n");
    return true;
  }

  Serial.printf("%s information not sent found.", filename.c_str());
  Serial.printf("\r\n");
  return false;
}

bool handleUpload(){
  Serial.printf("\r\n");
  Serial.println("Updating firmware...");
  HTTPUpload& upload = server.upload();
  uint32_t maxSketchSpace = (ESP.getFreeSketchSpace() - 0x1000) & 0xFFFFF000;
  if(upload.status == UPLOAD_FILE_START){
    if(!Update.begin(maxSketchSpace)){
      Update.printError(Serial);
      return false;
    }
  }else if(upload.status == UPLOAD_FILE_WRITE){
    if(Update.write(upload.buf, upload.currentSize) != upload.currentSize){
      Update.printError(Serial);
      return false;
    }
  }else if(upload.status == UPLOAD_FILE_END){
    if(Update.end(true)){
      return true;
    }else{
      Update.printError(Serial);
      return false;
    }
  }
  yield();
  return false;
}

void handleFileUpload(){
  Serial.printf("\r\n");
  Serial.println("Uploading File to LittleFS...");
  HTTPUpload& upload = server.upload();
  String filename = upload.filename;
  filename.trim();
  if(filename.length() < 1){
    Serial.println("File is invalid. `File Empty`");
    upload_check = false;
    return;
  }
  Serial.printf("File to be uploaded: %s\r\n.", filename.c_str());
  if(upload.status == UPLOAD_FILE_START){
    if(!filename.startsWith("/")){filename = "/" + filename;}
    
    fileLFS = LittleFS.open(filename, "w");
    filename = String();
  }else if(upload.status == UPLOAD_FILE_WRITE){
    if(fileLFS){
      fileLFS.write(upload.buf, upload.currentSize);
    }else{
      upload_check = false;
      return;
    }
  }else if(upload.status == UPLOAD_FILE_END){
    if(fileLFS){
      fileLFS.close();
      upload_check = true;
      return;
    }else{
      upload_check = false;
      return;
    }
  }
  yield();
  upload_check = false;
  return;
}

bool handleVerification(){
  Serial.printf("\r\n");
  Serial.println("Verification for Firmware Update.");
  if(!server.hasArg("password") || server.arg("password") == NULL){
    Serial.println("Verification failed.");
    return false;
  }
  if(server.arg("password") == update_password){
    Serial.println("Verification is Good.");
    return true;
  }

  Serial.println("Verification failed.");

  return false;
}

void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  Serial.printf("\r\n");
  switch (type) {
    case WStype_DISCONNECTED:             
      Serial.printf("[%u] Disconnected!\n", num);
      break;
    case WStype_CONNECTED: {              
        ip = webSocket.remoteIP(num);
        Serial.printf("[%u] Connected from %d.%d.%d.%d url: %s\n", num, ip[0], ip[1], ip[2], ip[3], payload);
      }
      break;
    case WStype_TEXT:                     
      Serial.printf("[%u] get Text: %s\n", num, payload);
      char* copy = (char*) payload;
      if (payload[0] == 'R'){           
        if(strcmp(copy, "R On") == 0){
          digitalWrite(LED_GREEN, LOW);
          digitalWrite(LED_BLUE, LOW);
          digitalWrite(LED_RED, HIGH);
          Serial.println("Red LED is HIGH");
        }else if(strcmp(copy, "R Off") == 0){
          digitalWrite(LED_RED, LOW);
          Serial.println("Red LED is LOW");
        }
      } else if (payload[0] == 'G') {             
        if(strcmp(copy, "G On") == 0){
          digitalWrite(LED_RED, LOW);
          digitalWrite(LED_BLUE, LOW);
          digitalWrite(LED_GREEN, HIGH);
          Serial.println("Green LED is HIGH");
        }else if(strcmp(copy, "G Off") == 0){
          digitalWrite(LED_GREEN, LOW);
          Serial.println("Green LED is LOW");
        }
      } else if (payload[0] == 'B') {        
        if(strcmp(copy, "B On") == 0){
          digitalWrite(LED_RED, LOW);
          digitalWrite(LED_GREEN, LOW);
          digitalWrite(LED_BLUE, HIGH);
          Serial.println("Blue LED is HIGH");
        }else if(strcmp(copy, "B Off") == 0){
          digitalWrite(LED_BLUE, LOW);
          Serial.println("Blue LED is LOW");
        }
      } else if (payload[0] == 'A') {
        if(strcmp(copy, "A On") == 0){
          digitalWrite(LED_RED, LOW);
          digitalWrite(LED_GREEN, LOW);
          digitalWrite(LED_BLUE, LOW);
          rainbow = true;
          Serial.println("Red LED is LOW");
          Serial.println("Green LED is LOW");
          Serial.println("Blue LED is LOW");
          Serial.println("Rainbow is HIGH");
        }else if(strcmp(copy, "A Off") == 0){
          rainbow = false;
          Serial.println("Rainbow is LOW");
        }
      } else if (payload[0] == '/') {
        Serial.printf("File to be sent: %s\n", payload);
        const int CHUNK_SIZE = 512; 
        char buff[CHUNK_SIZE]; 
        int bytesRead = 0;

        String contentType = getContentType(copy);

        if(contentType != "text/plain"){
          Serial.println("Client requested `Resource File`. Aborting file transfer...");
          webSocket.sendTXT(num, "File Not Found.");
          webSocket.sendTXT(num, "EOF_SENT");
          return;
        }

        File file = LittleFS.open(copy, "r");

        if(!file){
          Serial.println("File Not Found");
          webSocket.sendTXT(num, "File Not Found.");
          webSocket.sendTXT(num, "EOF_SENT");
          return;
        }

        Serial.printf("Sending %s....\r\n", payload);
        webSocket.sendTXT(num, "Requesting file: ");
        
        while (file.available()) {
          bytesRead = file.readBytes(buff, CHUNK_SIZE);
          
          webSocket.sendBIN(num, (uint8_t*)buff, bytesRead);
          delay(5);
        }
        file.close();
        webSocket.sendTXT(num, "EOF_SENT");
      }
      break;
  }
}

void setHue(size_t hue) { 
  hue %= 360;                  
  float radH = hue*3.142/180;   
  float rf, gf, bf;
  
  if(hue>=0 && hue<120){           
    rf = cos(radH*3/4);
    gf = sin(radH*3/4);
    bf = 0;
  } else if(hue>=120 && hue<240){
    radH -= 2.09439;
    gf = cos(radH*3/4);
    bf = sin(radH*3/4);
    rf = 0;
  } else if(hue>=240 && hue<360){
    radH -= 4.188787;
    bf = cos(radH*3/4);
    rf = sin(radH*3/4);
    gf = 0;
  }
  int r = rf*rf*1023;
  int g = gf*gf*1023;
  int b = bf*bf*1023;
  
  analogWrite(LED_RED,   r);   
  analogWrite(LED_GREEN, g);
  analogWrite(LED_BLUE,  b);
}