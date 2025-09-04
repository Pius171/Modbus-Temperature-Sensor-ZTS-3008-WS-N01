/*
  Software serial multiple serial test

 Receives from the hardware serial, sends to software serial.
 Receives from software serial, sends to hardware serial.

 The circuit:
 * RX is digital pin 10 (connect to TX of other device)
 * TX is digital pin 11 (connect to RX of other device)

 Note:
 Not all pins on the Mega and Mega 2560 support change interrupts,
 so only the following can be used for RX:
 10, 11, 12, 13, 50, 51, 52, 53, 62, 63, 64, 65, 66, 67, 68, 69

 Not all pins on the Leonardo and Micro support change interrupts,
 so only the following can be used for RX:
 8, 9, 10, 11, 14 (MISO), 15 (SCK), 16 (MOSI).

 created back in the mists of time
 modified 25 May 2012
 by Tom Igoe
 based on Mikal Hart's example

 This example code is in the public domain.

 */
#include <SoftwareSerial.h>
int count = 0;
uint8_t buffer[10];  // adjust size if frame is longer
#define RE 2
#define DE 3


SoftwareSerial mySerial(10, 11);  // RX, TX

byte command[] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x02, 0xC4, 0x0B };
void setup() {
  // Open serial communications and wait for port to open:
  Serial.begin(9600);
  pinMode(RE, OUTPUT);
  pinMode(DE, OUTPUT);
  while (!Serial) {
    ;  // wait for serial port to connect. Needed for native USB port only
  }


  Serial.println("Goodnight moon!");

  // set the data rate for the SoftwareSerial port
  mySerial.begin(4800);
  // transmit mode
  digitalWrite(RE, 1);
  digitalWrite(DE, 1);

  mySerial.write(command, sizeof(command));
  mySerial.flush();  // wait until all data is sent
  digitalWrite(RE, 0);
  digitalWrite(DE, 0);
  Serial.println("Command sent to modbus.");
}

void loop() {  // run over and over
  uint16_t humidity = 0;
  uint16_t temp = 0;
  uint8_t data;
  int x =5;

  if (mySerial.available()) {
    byte incomingByte = mySerial.read();
    buffer[count++] = incomingByte;  // store incoming bytes in buffer

    Serial.print("Received: 0x");
    Serial.println(incomingByte);

    if (count >= 7) {
      humidity = ((uint16_t)buffer[3] << 8) | buffer[4];  // 4th = high, 5th = low
      temp = ((uint16_t)buffer[5] << 8) | buffer[6];      // 6th = high, 7th = low

      Serial.print("Humidity (raw): ");
      Serial.println(float(humidity) / 10);

      Serial.print("Temperature (raw): ");
      Serial.println(float(temp) / 10);

      // reset if you only expect one frame
      count = 0;
    }
  }
  // if (Serial.available()) {
  //   mySerial.write(Serial.read());
  // }
}
