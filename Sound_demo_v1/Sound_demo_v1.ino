#include "KT403A_Player.h"

#include <SoftwareSerial.h>
SoftwareSerial SSerial(2, 3); // RX, TX
#define COMSerial SSerial
#define ShowSerial Serial
//MP3Player<WT2003S<SoftwareSerial>> Mp3Player;
KT403A<SoftwareSerial> Mp3Player;

static uint8_t recv_cmd[8] = {};

byte neutral[] = {
    B0000,
    B00000,
    B001100,
    B0011100,
    B001100,
    B00000,
    B0000
};

byte blink[] = {
    B0000,
    B00000,
    B000000,
    B0011100,
    B000000,
    B00000,
    B0000
};

byte question[] = {
    B0000,
    B01110,
    B010010,
    B0000100,
    B000100,
    B00000,
    B0010,
};

void setup() {
    // put your setup code here, to run once:

    ShowSerial.begin(9600);
    COMSerial.begin(9600);
    // while (!ShowSerial);
    #if defined(ARDUINO_XIAO_RA4M1) 
    delay(2000);
    #else
    while (!COMSerial);
    #endif
    Mp3Player.init(COMSerial);
    printMenu();
}

void loop() {
    uint8_t len = 0;
    uint8_t i;

    if (Serial.available()) {
        char chr = '\0';
        while (chr != '\n') { // Blockly read data from serial monitor
            chr = Serial.read();
            Serial.print(chr);
            recv_cmd[len++] = chr;
        }
    }

    if (len > 0) {
        // Print reveiced data
        Serial.print("Received cmd: ");
        for(i = 0; i < len; i++) {
            Serial.print(recv_cmd[i]);
            Serial.print(" ");
        }
        Serial.println();

        switch (recv_cmd[0]) {
            case '1':
                Serial.println("Showing emotion 1");
            default:
                printMenu();
                break;
        }

    }
    delay(200);
}

void run_emotions(){
  pixels.clear();  

  switch (emotion) {
    case NEUTRAL:
      if (millis() % 5000 < 150) display_eyes(blink1, 125);
      else if (millis() % 5000 < 300) display_eyes(blink2, 125);
      else if (millis() % 5000 < 450) display_eyes(blink1, 125);
      else display_eyes(neutral, 125);

      if (face_detected) {
        servo1_target = 90.0 + float(face.xCenter - 160) / 320.00 * -50.00;
        servo2_target = 90.0 + float(face.yCenter - 120) / 240.00 * 50.00;
      }
      break;
    case HAPPY:
      display_eyes(happy, 80);
      
      servo1_target = 90 + 10.0 * sin(millis() / 500.00);
      servo2_target = 80 + 15.0 * cos(millis() / 400.00);
      break;
    case SAD:
      display_eyes(sad, 150);
      
      servo1_target = 90 + 3.0 * sin(millis() / 400.00);
      servo2_target = 120 + 20.0 * cos(millis() / 500.00);
      break;
    case ANGRY:
      display_eyes(angry, 0);

      servo1_target = 90 + 10.0 * sin(millis() / 250.00);
      servo2_target = 110 + 15.0 * cos(millis() / 175.00);
      break;
    case SUPRISED:
      display_eyes(suprised, 125);

      servo1_target = 90;
      servo2_target = 80 + 10.0 * cos(millis() / 500.00);
      break;
  }

  pixels.show();
}

void display_eyes(byte arr[], int hue){
   display_eye(arr, hue, true);
   display_eye(arr, hue, false);
}

void display_eye(byte arr[], int hue, bool left) {
  // We will draw a circle on the display
  // It is a hexagonal matrix, which means we have to do some math to know where each pixel is on the screen

  int rows[] = {4, 5, 6, 7, 6, 5, 4};      // The matrix has 4, 5, 6, 7, 6, 5, 4 rows.
  int NUM_COLUMNS = 7;                     // There are 7 columns
  int index = (left) ? 0 : 37;             // If we draw the left eye, we have to add an offset of 37 (4+5+6+7+6=5+4)
  for (int i = 0; i < NUM_COLUMNS; i++) {
    for (int j = 0; j < rows[i]; j++) {
      int brightness = LED_BRIGHTNESS * bitRead(arr[i], (left) ? rows[i] - 1 - j : j);
      pixels.setPixelColor(index, pixels.ColorHSV(hue * 256, 255, brightness));
      index ++;
    }
  }
}

void printMenu() {
    Serial.println("Daggoe - BIT mode");
    Serial.println(
        "Input command:\r\n\r\n"
        "1 - Emotion 1\r\n"
        "\r\n"
    );  
    delay(100);
}
