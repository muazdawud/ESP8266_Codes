#include <LittleFS.h>
#include <Arduino.h>

File file;
String formatBytes(size_t bytes);

void setup(void){
  Serial.begin(115200);
  Serial.println();

  LittleFS.begin();

  delay(2500);
  Serial.printf("Serial Communication Started.\r\n\n");
  
  Dir dir = LittleFS.openDir("/");
  while(dir.next()){
    String filename = dir.fileName();
    size_t filesize = dir.fileSize();
    Serial.printf("File: %s, Size: %s\n", filename.c_str(), formatBytes(filesize).c_str());
    file = LittleFS.open(filename, "r");

    while (file.available()) { 
      Serial.write(file.read()); 
    }
    file.close();
    Serial.printf("\r\n");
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

void loop(){

}

