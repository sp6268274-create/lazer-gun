#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 10, 9, 8, 7);

const int triggerPin = 2;
const int reloadPin  = 3;
const int muzzleLed  = 4;
const int irLed      = 5;

const int maxAmmo = 10;
int ammo = maxAmmo;

bool lastTriggerState = HIGH;
bool lastReloadState  = HIGH;

void setup() {
  pinMode(triggerPin, INPUT_PULLUP);
  pinMode(reloadPin, INPUT_PULLUP);
  pinMode(muzzleLed, OUTPUT);
  pinMode(irLed, OUTPUT);

  lcd.begin(16, 2);
  updateDisplay("READY");
}

void loop() {
  bool triggerState = digitalRead(triggerPin);
  bool reloadState  = digitalRead(reloadPin);

  // Detect Trigger Press (HIGH -> LOW edge)
  if (lastTriggerState == HIGH && triggerState == LOW) {
    if (ammo > 0) {
      fireShot();
    } else {
      updateDisplay("EMPTY! RELOAD");
    }
    delay(50); // simple debounce
  }

  // Detect Reload Press
  if (lastReloadState == HIGH && reloadState == LOW) {
    ammo = maxAmmo;
    updateDisplay("RELOADED!");
    delay(500);
    updateDisplay("READY");
  }

  lastTriggerState = triggerState;
  lastReloadState  = reloadState;
}

void fireShot() {
  ammo--;
  updateDisplay("PEW!");
  
  digitalWrite(muzzleLed, HIGH);
  digitalWrite(irLed, HIGH);
  delay(100); // muzzle flash duration
  digitalWrite(muzzleLed, LOW);
  digitalWrite(irLed, LOW);

  if (ammo == 0) {
    updateDisplay("EMPTY! RELOAD");
  } else {
    updateDisplay("READY");
  }
}

void updateDisplay(String status) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("AMMO: ");
  lcd.print(ammo);
  lcd.print(" / ");
  lcd.print(maxAmmo);

  lcd.setCursor(0, 1);
  lcd.print(status);
}
