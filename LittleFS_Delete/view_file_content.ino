#include <FS.h>
#include <LittleFS.h>
#include <Arduino.h>
#include <user_interface.h>

const char* oriFile = "/cookies.txt";
// const char* cloFile = "/random.txt";
// void readFile();
// String formatBytes(size_t bytes);
// void generateRandom();
// File vfile;
// File cfile;
// File ofile;
// File file;
// File dfile;

File file;
String formatBytes(size_t bytes);

void setup(void){
  Serial.begin(115200);
  Serial.println();

  LittleFS.begin();

  delay(2500);
  Serial.printf("Serial Communication Started.\r\n\n");
  
  // Dir dir = LittleFS.openDir("/");
  // while(dir.next()){
  //   String filename = dir.fileName();
  //   size_t filesize = dir.fileSize();
  //   Serial.printf("File: %s, Size: %s\n", filename.c_str(), formatBytes(filesize).c_str());
  //   file = LittleFS.open(filename, "r");

  //   while (file.available()) { 
  //     Serial.write(file.read()); 
  //   }
  //   file.close();
  //   Serial.printf("\r\n");
  // }

  file = LittleFS.open(oriFile, "r");
  if(!file){
    return;
  }else{
    while(file.available()){
      Serial.write(file.read());
    }

    file.close();
  }
}



// void setup(){
//   Serial.begin(115200);
//   Serial.println();

//   LittleFS.begin();

//   delay(2500);
//   Serial.printf("Serial Communication Started.\r\n\n");
//   delay(2500);
  
//   generateRandom();
//   {
//     Dir root = LittleFS.openDir("/");
//     Serial.printf("FS Content:\r\n");
//     while(root.next()){
//       String filename = root.fileName();
//       size_t filesize = root.fileSize();
//       Serial.printf("\tFS File: %s,   Size: %s\r\n", filename.c_str(), formatBytes(filesize).c_str());
//     }
//     Serial.printf("\r\n");
//   }

//   readFile();

//   ofile = LittleFS.open(oriFile, "r");
//   cfile = LittleFS.open(cloFile, "w");
  
//   if(!ofile  || !cfile){
//     Serial.println("Opening File Failed.\r\n");
//   }else{
//     size_t LENGTH = 128;
//     uint8_t buf[LENGTH];
//     size_t readFile;
//     size_t bytesCopied = 0;
//     size_t count = 0;
//     size_t thh = 0;

//     Serial.printf("Starting file Read;\r\n");
//     while(ofile.available()){
//       readFile = ofile.readBytesUntil('\r', buf, LENGTH);
//       if(readFile > 0){
//         thh++;
//       }
//       count++;
//       if(count < 2){
//         Serial.print("Skipped.");
//         continue;
//       }else{
//         cfile.write(buf, readFile);
//         Serial.write(buf, readFile);
//         Serial.printf("\r");
//         bytesCopied += readFile;
//         delay(2);
//       }
//     }
//     Serial.printf("\r\n");
//     Serial.printf("Count = %d", thh-1);
//     Serial.printf("\r\n");
//     Serial.printf("File Read Finished.\r\n");

//     cfile.close();
//     ofile.close();
//     LittleFS.remove(oriFile);
//     LittleFS.rename(cloFile, oriFile);

//     if(bytesCopied > 0){
//       file = LittleFS.open(oriFile, "r");
//       if(!file){
//         Serial.print("Copied File Open Fail.\n\r");
//       }else{
//         Serial.printf("\r\n");
//         delay(500);
        
//         while (file.available()) {
//           Serial.write(file.read());
//         }
//         file.close();
//       }
//     }
//   }

//   Serial.println();
//   Serial.printf("Finished.\r\n");  
// }

String formatBytes(size_t bytes) { 
  if (bytes < 1024) {
    return String(bytes) + "B";
  } else if (bytes < (1024 * 1024)) {
    return String(bytes / 1024.0) + "KB";
  } else{
    return String(bytes / 1024.0 / 1024.0) + "MB";
  }
}

// void generateRandom(){
//   dfile = LittleFS.open(oriFile, "w");

//   const uint8_t NEWLINE_BYTES[] = {'\r', '\n'};
//   const size_t NEWLINE_LENGTH = 2; 

//   int length_bytes = 32;

//   String hexString = "";

//   uint8_t buffer[length_bytes];
  
//   for(int i = 0; i < 10; i++){
//     os_get_random(buffer, length_bytes);

//     for (int i = 0; i < length_bytes; i++) {
//       char hex[3];
//       sprintf(hex, "%02x", buffer[i]); 
//       hexString += hex;
//     }
    
//     if(hexString.length() < 32){
//       i--;
//       hexString = String();
//     }else{
//       dfile.write((const uint8_t*)hexString.c_str(), hexString.length());
//       dfile.write(NEWLINE_BYTES, NEWLINE_LENGTH);
//       hexString = String();
//     }
//   }

//   dfile.close();
// }

// void readFile(){
//   Serial.printf("\r\n");
//   Serial.printf("Reading before copying.\r\n");
//   Serial.printf("\r\n");

//   vfile = LittleFS.open(oriFile, "r");

//   if (!vfile) {
//     Serial.println("Failed to open file for reading");
//     return;
//   }

//   size_t LENGTH = 32;
//   uint8_t buf[LENGTH];
//   size_t readFile;

//   while(vfile.available()){
//     readFile = vfile.read(buf, LENGTH);
//     Serial.write(buf, readFile);
//   }

//   vfile.close();
  
//   Serial.printf("\r\n");
//   Serial.printf("Finished.\r\n");
//   Serial.printf("\r\n");
// }

void loop(){
}
