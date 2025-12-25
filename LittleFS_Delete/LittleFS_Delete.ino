#include <Arduino.h>
#include <LittleFS.h>

void setup() {
  Serial.begin(115200);
  delay(5);
  Serial.println("Serial Started");

  delay(5000);
  
  LittleFS.begin();
  String format;
  String filename;
  size_t filesize;
  {
    Dir dir = LittleFS.openDir("/");
    while(dir.next()){
      filename = dir.fileName();
      format = "/" + filename;
      filesize = dir.fileSize();
      Serial.printf("\tFile: %s,  Size: %s \n", filename.c_str(), formatBytes(filesize).c_str());
      if(LittleFS.remove(format)){
        Serial.printf("\t\t->%s successfully deleted.\n", filename.c_str());
      }
    }
  }
}

void loop() {
  // put your main code here, to run repeatedly:

}

String formatBytes(size_t bytes) { // convert sizes in bytes to KB and MB
  if (bytes < 1024) {
    return String(bytes) + "B";
  } else if (bytes < (1024 * 1024)) {
    return String(bytes / 1024.0) + "KB";
  } else{
    return String(bytes / 1024.0 / 1024.0) + "MB";
  }
}
