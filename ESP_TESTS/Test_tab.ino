// #include <user_interface.h>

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

// void setup(){
//   Serial.begin(115200);
//   delay(5);
// }

// void loop(){
//   Serial.print("Random character: ");
//   String random = generateSecureToken();
//   Serial.println(random);
//   delay(1500);
// }