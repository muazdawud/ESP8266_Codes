// #include <ESP8266WiFi.h>
// #include <WiFiClient.h>
// #include <ESP8266mDNS.h>
// #include <ESP8266WebServer.h>
// #include<FS.h>
// #include <LittleFS.h>   // *** CHANGE 1: Include the LittleFS library ***
// #include <user_interface.h> // Required for os_get_random() on ESP8266

// const char* ssid = "YieldEx_E3D8";
// const char* password = "25434019yEX";
// const String AUTH_TOKEN = "4293dc47411de2fa447f9d338ec9422a4423277a4b254a6093df43f1351e3340";
// bool isAuthenticated = false;

// ESP8266WebServer server(80);    // Create a webserver object that listens for HTTP request on port 80

// String getContentType(String filename); // convert the file extension to the MIME type
// void handleFileR();       // send the right file to the client (if it exists)
// void handleLogin();
// String streamit(String fileName);
// void handleLoginG();
// String generateSecureToken();
// void handleLoginPage();
// bool checkAuthentication();

// void setup() {
//   Serial.begin(115200);         // Start the Serial communication to send messages to the computer
//   delay(10);
//   Serial.println('\n');

//   // !!! REMEMBER TO ADD YOUR WIFI CREDENTIALS HERE !!!
//   WiFi.begin(ssid, password);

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

//   if (MDNS.begin("esp8266")) {              // Start the mDNS responder for esp8266.local
//     Serial.println("mDNS responder started");
//   } else {
//     Serial.println("Error setting up MDNS responder!");
//   }
  
//   // *** CHANGE 2: Start the LittleFS filesystem instead of SPIFFS ***
//   if (!LittleFS.begin()) {
//     Serial.println("Failed to mount file system");
//     return;
//   }
//   Serial.println("File system mounted successfully");

//   server.on("/", HTTP_GET, []() {
//     String path = "/index.html";

//     String redirected = server.arg("redirected");
//     if (redirected == "3") {
//       String actualpt = streamit(path);
//       path = actualpt;
      
//       String dataToAppend = "<p style='color:red;'>Username or Password is not Correct!</p>";

//       File file = LittleFS.open(path, "a");
//       if (!file) {
//         path = "/index.html";
//         return;
//       }
//       file.print(dataToAppend);
//       file.close();
//     }

//     if (!LittleFS.exists(path)) {
//       server.send(404, "text/html", "<h3>File not found</h3>");
//       return;
//     }
//     String contentType = getContentType(path);
//     File file = LittleFS.open(path, "r");                 // Open it
//     size_t sent = server.streamFile(file, contentType); // And send it to the client
//     file.close();
//   });

//   server.on("/login", HTTP_POST, handleLogin);
//   server.on("/accessGranted", HTTP_POST, handleLoginPage);
//   server.on("/login", HTTP_GET, handleLoginG);
//   server.on("/getFile", HTTP_POST, handleFileR);

//   server.onNotFound([]() {                // send it if it exists
//     server.send(404, "text/plain", "404: Not Found"); // otherwise, respond with a 404 (Not Found) error
//   });
//   server.begin();                           // Actually start the server
//   Serial.println("HTTP server started");
// }

// void loop(void) {
//   server.handleClient();
// }

// String generateSecureToken(){
//   int length_bytes = 32;

//   String hexString = "";

//   uint8_t buffer[length_bytes];

//   os_get_random(buffer, length_bytes);
  
//   for (int i = 0; i < length_bytes; i++) {
//     char hex[3];
//     sprintf(hex, "%02x", buffer[i]); // Format as two-digit hexadecimal
//     hexString += hex;
//   }
//   return hexString;
// }

// void handleLogin() {                         // If a POST request is made to URI /login
//   if( ! server.hasArg("username") || ! server.hasArg("password") || server.arg("username") == NULL || server.arg("password") == NULL) { // If the POST request doesn't have username and password data
//     server.sendHeader("Location","/?redirected=3");        
//     server.send(303);    
//     return;
//   }

//   if(server.arg("username") == "Kibris Order" && server.arg("password") == "Shop@K_O") { // If both the username and the password are correct
//     isAuthenticated = true; // Set flag
//     server.sendHeader("Set-Cookie", "AUTH_SESSION=" + AUTH_TOKEN + "; Path=/");

//     server.sendHeader("Location", "/accessGranted");
//     server.send(302, "text/plain", "Redirecting to secure page.");
//   } else {                                                                              // Username and password don't match
//     server.sendHeader("Location","/?redirected=3");        
//     server.send(303); 
//     return;
//   }
// }

// bool checkAuthentication() {
//     if (!isAuthenticated) return false;

//     String cookieHeader = "";
//     int headerCount = server.headers(); // Get the total number of headers

//     for (int i = 0; i < headerCount; i++) {
//         if (server.headerName(i).equalsIgnoreCase("Cookie")) {
//             cookieHeader = server.header(i); // Read the value of the Cookie header
//             break; // Found it, stop searching
//         }
//     }

//     if (cookieHeader.length() == 0) {
//         return false;
//     }

//     const String searchString = String("AUTH_SESSION="); 
    
//     int startIndex = cookieHeader.indexOf(searchString);

//     if (startIndex == -1) {
//         return false;
//     }

//     startIndex += searchString.length(); 

//     int endIndex = cookieHeader.indexOf(';', startIndex);
//     if (endIndex == -1) {
//         endIndex = cookieHeader.length(); 
//     }

//   String sessionValue = cookieHeader.substring(startIndex, endIndex).trim(); 

//     if (sessionValue == AUTH_TOKEN) {
//       Serial.println("Authentication SUCCESS: Valid cookie found.");
//         return true;
//     }

//     return false;
// }

// void handleLoginPage(){
//   String path = "/loginPage.html";

//   if (!checkAuthentication()) {
//       server.sendHeader("Location", "/"); // Redirect to the login page (root)
//       server.send(302, "text/plain", "Unauthorized. Redirecting to login.");
//       return;
//   }
  
//   String username = server.arg("username");
//   if (!LittleFS.exists(path)) {
//     server.send(404, "text/html", "<h3>index.html not found</h3>");
//   }

//   String contentType = getContentType(path);

//   File htmlFile = LittleFS.open(path, "r");
//   String htmlContent = htmlFile.readString();
//   htmlFile.close();

//   htmlContent.replace("%USERNAME%", username);

//   server.send(200, "text/html", htmlContent);

//   // File file = LittleFS.open(path, "r");                 // Open it
//   // size_t sent = server.streamFile(file, contentType); // And send it to the client
//   // file.close();
// }

// void handleLoginG() {                         // If a GET request is made to URI /login by the redirect URI
//   String path = "/loginPage.html";

//   String redirected = server.arg("redirected");
//   if (redirected == "4") {
//     String actualpt = streamit(path);
//     path = actualpt;

//     String dataToAppend = "<p style='color:red;'>File not Found!</p>";

//     File file = LittleFS.open(path, "a");
//     if (!file) {
//       path = "/loginPage.html";
//       return;
//     }
//     file.print(dataToAppend);
//     file.close();
//   }

//     String contentType = getContentType(path);
//     File file = LittleFS.open(path, "r");                 // Open it
//     size_t sent = server.streamFile(file, contentType); // And send it to the client
//     file.close();
// }

// String streamit(String fileName){
//   const char* sourcePath = fileName.c_str();
//   String newFile = "/Copied.html";

//   File file = LittleFS.open(sourcePath, "r");
//   if (!file) {
//     return "text/plain";
//   }

//   File destFile = LittleFS.open(newFile, "w");
//   if (!destFile) {
//     return "text/plain";
//   }
  
//  size_t bytesCopied = 0;
    
//   uint8_t buf[512]; 
//   size_t readCount;

//   while ((readCount = file.read(buf, sizeof(buf))) > 0) {
//       destFile.write(buf, readCount);
//       bytesCopied += readCount;
//   }

//   file.close();
//   destFile.close();
  
//   if (bytesCopied > 0) {    
//     return newFile; // Return the path of the new file
//   }else {
//     LittleFS.remove(newFile.c_str()); // Optional: clean up the incomplete destination file
//     return "";
//   }
// }

// String getContentType(String filename) { // convert the file extension to the MIME type
//   if (filename.endsWith(".htm") || filename.endsWith(".html")) return "text/html";
//   else if (filename.endsWith(".css")) return "text/css";
//   else if (filename.endsWith(".js")) return "application/javascript";
//   else if (filename.endsWith(".png")) return "image/png";
//   else if (filename.endsWith(".jpg")) return "image/jpeg";
//   else if (filename.endsWith(".ico")) return "image/x-icon";
//   return "text/plain";
// }

// void handleFileR() { // send the right file to the client (if it exists)
//   if( ! server.hasArg("fileName") || server.arg("fileName") == NULL) { // If the POST request doesn't have username and password data
//     server.sendHeader("Location","/login?redirected=4");        
//     server.send(303);    
//     return;
//   }

//   String path = server.arg("fileName");
  
//   if (!LittleFS.exists(path)) {
//     server.sendHeader("Location","/login?redirected=4");        
//     server.send(303);
//     return;
//   }
  
//   if(path.endsWith(".html")){
//     path = "/index.html";
//   }

//   if (path.endsWith("/")) path = "/index.html";         // If a folder is requested, send the index file

//   String contentType = getContentType(path);

//   File file = LittleFS.open(path, "r");                 // Open it
//   size_t sent = server.streamFile(file, contentType); // And send it to the client
//   file.close();                                  // If the file doesn't exist, return false
// }