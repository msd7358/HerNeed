#include <SPI.h>
#include <MFRC522.h>   // Library for NFC reader

#define RST_PIN 9
#define SS_PIN 10
#define DISPENSE_PIN 3   // Motor or solenoid pin

MFRC522 mfrc522(SS_PIN, RST_PIN);

int napkinCost = 5;
int emergencyLimit = 3;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  pinMode(DISPENSE_PIN, OUTPUT);
}

void loop() {
  // Look for NFC card
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  // Example: read balance stored on card (simplified)
  int balance = readBalanceFromCard();

  if (balance >= napkinCost) {
    balance -= napkinCost;
    writeBalanceToCard(balance);
    dispenseNapkin();
    Serial.println("Napkin dispensed. Balance deducted.");
  } else {
    // Emergency mode
    int emergencyCount = readEmergencyCountFromCard();
    if (emergencyCount < emergencyLimit) {
      emergencyCount++;
      writeEmergencyCountToCard(emergencyCount);
      dispenseNapkin();
      Serial.println("Emergency napkin dispensed. Balance negative.");
    } else {
      Serial.println("Emergency limit reached. Please recharge card.");
    }
  }
}

// Function to simulate dispensing napkin
void dispenseNapkin() {
  digitalWrite(DISPENSE_PIN, HIGH);
  delay(1000); // run motor for 1 second
  digitalWrite(DISPENSE_PIN, LOW);
}

// Placeholder functions for card read/write
int readBalanceFromCard() {
  // In real implementation, read from NFC card memory
  return 10; // Example balance
}

void writeBalanceToCard(int balance) {
  // Write updated balance back to card
}

int readEmergencyCountFromCard() {
  return 0; // Example
}

void writeEmergencyCountToCard(int count) {
  // Write updated emergency usage back to card
}
