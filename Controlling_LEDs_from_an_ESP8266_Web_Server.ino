#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <ESP8266WebServer.h>

#define Red_led 14
#define Blue_led 5
#define Yellow_led 4

ESP8266WebServer server(80);    // Create a webserver object that listens for HTTP request on port 80

const char* ssid = "The_SSID_of_your_WiFi";
const char* password = "The_Password_of_your_WiFi";

void handleRoot();              // function prototypes for HTTP handlers
void handleRedLED();
void handleBlueLED();
void handleYellowLED();
void handleNotFound();

void setup(void){
  Serial.begin(115200);         // Start the Serial communication to send messages to the computer
  delay(10);
  Serial.println('\n');

  pinMode(Red_led, OUTPUT);
  pinMode(Blue_led, OUTPUT);
  pinMode(Yellow_led, OUTPUT);

  WiFi.begin(ssid, password);

  Serial.println("Connecting ...");
  int i = 0;
  while (WiFi.status() != WL_CONNECTED) { // Wait for the Wi-Fi to connect: scan for Wi-Fi networks, and connect to the strongest of the networks above
    delay(500);
    Serial.print('.');
  }
  
  Serial.println('\n');
  Serial.print("Connected to ");
  Serial.println(WiFi.SSID());              // Tell us what network we're connected to
  Serial.print("IP address:\t");
  Serial.println(WiFi.localIP());           // Send the IP address of the ESP8266 to the computer
  //delay(5);

  if (MDNS.begin("esp8266")) {              // Start the mDNS responder for esp8266.local
    Serial.println("mDNS responder started");
  } else {
    Serial.println("Error setting up MDNS responder!");
  }

  server.on("/", HTTP_GET, handleRoot);     // Call the 'handleRoot' function when a client requests URI "/"
  server.on("/Red_LED", HTTP_POST, handleRedLED);  // Call the 'handleLED' function when a POST request is made to URI "/Red_LED"
  server.on("/Blue_LED", HTTP_POST, handleBlueLED); // Call the 'handleLED' function when a POST request is made to URI "/Blue_LED"
  server.on("/Yellow_LED", HTTP_POST, handleYellowLED); // Call the 'handleLED' function when a POST request is made to URI "/Yellow_LED"
  server.onNotFound(handleNotFound);        // When a client requests an unknown URI (i.e. something other than "/"), call function "handleNotFound"

  server.begin();                           // Actually start the server
  Serial.println("HTTP server started");
}

void loop(void){
  server.handleClient();                    // Listen for HTTP requests from clients
}

void handleRoot() {               // When URI / is requested, send a web page with a button to toggle the LED
  String html = "<form action=\"/Red_LED\" method=\"POST\"><input type=\"submit\" value=\"Toggle Red LED\"></form><br>";
  html += "<form action=\"/Blue_LED\" method=\"POST\"><input type=\"submit\" value=\"Toggle Blue LED\"></form><br>";
  html += "<form action=\"/Yellow_LED\" method=\"POST\"><input type=\"submit\" value=\"Toggle Yellow LED\"></form>";
  server.send(200, "text/html", html);
}   

void handleRedLED() {                          // If a POST request is made to URI /Red_LED
  digitalWrite(Red_led,!digitalRead(Red_led));      // Change the state of the Red LED
  server.sendHeader("Location","/");        // Add a header to respond with a new location for the browser to go to the home page again
  server.send(303);                         // Send it back to the browser with an HTTP status 303 (See Other) to redirect
}

void handleBlueLED() {                          // If a POST request is made to URI /Blue_LED
  digitalWrite(Blue_led,!digitalRead(Blue_led));      // Change the state of the Blue LED
  server.sendHeader("Location","/");        // Add a header to respond with a new location for the browser to go to the home page again
  server.send(303);                         // Send it back to the browser with an HTTP status 303 (See Other) to redirect
}

void handleYellowLED() {                          // If a POST request is made to URI /Yellow_LED
  digitalWrite(Yellow_led,!digitalRead(Yellow_led));      // Change the state of the Yellow LED
  server.sendHeader("Location","/");        // Add a header to respond with a new location for the browser to go to the home page again
  server.send(303);                         // Send it back to the browser with an HTTP status 303 (See Other) to redirect
}

void handleNotFound(){
  server.send(404, "text/plain", "404: Not found"); // Send HTTP status 404 (Not Found) when there's no handler for the URI in the request
}
