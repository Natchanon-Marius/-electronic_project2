#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DFRobotDFPlayerMini.h"
#include <Stepper.h>

// OLED Display Settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// RFID & DFPlayer Pins
#define SS_PIN 5   
#define RST_PIN 4  
#define RXD2 17
#define TXD2 16

#define RESET_BTN 14 // reset button

MFRC522 mfrc522(SS_PIN, RST_PIN);
DFRobotDFPlayerMini player;

// Stepper Motor Settings 
const int stepsPerRevolution = 2048;
#define IN1 26
#define IN2 25
#define IN3 33
#define IN4 32

Stepper myStepper(stepsPerRevolution, IN1, IN3, IN2, IN4);

// RFID Card Database (1 card = 1 folder on SD card: /01/, /02/, /03/)
String cardIDS[] = {
  "AB 80 7B 51",  // olivia rodrigo
  "2B 47 16 4B",  // daniel caesar
  "BB D0 68 51"   // Artist 3
};
int numCards = sizeof(cardIDS) / sizeof(cardIDS[0]);

String artistNames[] = {
  "Olivia R.",
  "Daniel C.", 
  "Fade into You" 
};

int albumTrackCounts[] = {
  12,             
  12,           
  2           
};

String currentStatus = "READY";
String currentInfo = "Scan a card";
bool displayNeedsUpdate = true;
bool isPlaying = false;

int activeFolderIndex = -1; 
int currentTrackIndex = 0; 
unsigned long lastScanTime = 0;
const unsigned long scanCooldown = 2000; 
unsigned long trackStartTime = 0; 

void printCentered(String text, int y, int size) {
  display.setTextSize(size);
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, y, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - w) / 2, y);
  display.print(text);
}

void updateOLED(String status, String trackInfo) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Header 
  printCentered("RFID JUKEBOX", 2, 1);

  display.drawRoundRect(4, 14, 120, 48, 4, SSD1306_WHITE);

  printCentered(status, 24, 2);  
  printCentered(trackInfo, 48, 1); 

  display.display();
}

void stopStepperCoils() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void setup() {
  Serial.begin(115200);
  pinMode(RESET_BTN, INPUT_PULLUP);
  myStepper.setSpeed(10); // 10 RPM

  // I2C for OLED
  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    display.ssd1306_command(SSD1306_SETCONTRAST);
    display.ssd1306_command(255); 
    Serial.println(F("SSD1306 allocation failed"));
    while (1);
  }
  
  display.setRotation(2); // Flip the OLED display
  updateOLED("BOOTING", "Initializing...");

  // Initialize SPI & RC522
  SPI.begin();        
  mfrc522.PCD_Init(); 
  mfrc522.PCD_DumpVersionToSerial();

  delay(1000);

  // Initialize DFPlayer Mini
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
  Serial.print("DFMini init");
  updateOLED("INIT MP3", "Connecting...");

  while (!player.begin(Serial2, false)) { 
    Serial.print(".");
    delay(500);
  }

  Serial.println("\nDFMini OK");
  player.volume(30);
  
  currentStatus = "READY";
  currentInfo = "Scan a card";
  updateOLED(currentStatus, currentInfo);
}

void loop() {
  // Check for Reset/Stop
  if (digitalRead(RESET_BTN) == LOW) {
    player.stop();             
    isPlaying = false;
    activeFolderIndex = -1;
    currentTrackIndex = 0;
    stopStepperCoils();         

    currentStatus = "READY";
    currentInfo = "Scan a card";
    displayNeedsUpdate = true; 

    delay(300);
  }

  // Auto-advance song
  if (player.available()) {
    uint8_t type = player.readType();
    uint16_t value = player.read();
    if (type == DFPlayerPlayFinished && isPlaying && (millis() - trackStartTime > 3000)) {
      currentTrackIndex = (currentTrackIndex + 1) % albumTrackCounts[activeFolderIndex];
      player.playFolder(activeFolderIndex + 1, currentTrackIndex + 1);
      trackStartTime = millis();

      Serial.print("Auto-next -> Folder: ");
      Serial.print(activeFolderIndex + 1);
      Serial.print(" | Track: ");
      Serial.println(currentTrackIndex + 1);
    }
  }

  // Refresh OLED only when state changes
  if (displayNeedsUpdate) {
    updateOLED(currentStatus, currentInfo);
    displayNeedsUpdate = false;
  }

  if (isPlaying) {
    myStepper.step(16);
  }

  // Look for new RFID cards
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }

  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // Ignore accidental double-scans
  if (millis() - lastScanTime < scanCooldown) {
    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
    return;
  }
  lastScanTime = millis();

  // Extract UID
  Serial.println();
  Serial.print(" UID tag :");
  String content = "";
  for (byte j = 0; j < mfrc522.uid.size; j++) {
    Serial.print(mfrc522.uid.uidByte[j] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[j], HEX);
    content.concat(String(mfrc522.uid.uidByte[j] < 0x10 ? " 0" : " "));
    content.concat(String(mfrc522.uid.uidByte[j], HEX));
  }
  content.toUpperCase();
  String scannedUID = content.substring(1);
  Serial.println();

  // Check UID against known cards
  int matchedIndex = -1;
  for (int i = 0; i < numCards; ++i) {
    if (scannedUID == cardIDS[i]) {
      matchedIndex = i;
      break;
    }
  }

  if (matchedIndex != -1) {
    if (isPlaying && matchedIndex == activeFolderIndex) {
      // skip to next song
      Serial.println("Manual skip -> Next track");
      player.next();
    } else {
      // New card tapped
      activeFolderIndex = matchedIndex;
      int folderNum = activeFolderIndex + 1;

      Serial.print("Continuous play -> Folder: ");
      Serial.println(folderNum);

      player.loopFolder(folderNum);
    }
    currentStatus = "PLAY";
    currentInfo = artistNames[activeFolderIndex];
    isPlaying = true;
    displayNeedsUpdate = true;
  } else {
    currentStatus = "DENIED";
    currentInfo = "Unknown Card";
    isPlaying = false;
    activeFolderIndex = -1;
    currentTrackIndex = 0;
    stopStepperCoils();
    displayNeedsUpdate = true;
  }

  // Update the screen
  if (displayNeedsUpdate) {
    updateOLED(currentStatus, currentInfo);
    displayNeedsUpdate = false;
  }

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}