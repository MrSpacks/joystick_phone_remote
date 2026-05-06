/*
  Hudební ovladač na joysticku — ESP32-C3 + BLE HID
  ---------------------------------------------------
  Ovládání hudby a hovorů na telefonu přes Bluetooth:

    • Stisknutí tlačítka SW        -> Přehrát / Pozastavit / Přijmout hovor / Zavěsit
    • Joystick X doleva            -> Předchozí skladba
    • Joystick X doprava           -> Další skladba
    • Joystick Y nahoru            -> Zvýšení hlasitosti
    • Joystick Y dolů              -> Snížení hlasitosti
*/

#include <Arduino.h>
#include <BleKeyboard.h>

// Piny joysticku a tlačítka
const int PIN_VRX = 4;
const int PIN_VRY = 3;
const int PIN_SW = 2;

// Mrtvá zóna: hodnoty v tomto rozsahu se ignorují (joystick v klidu)
const int DEADZONE = 20;

// Práh pro rozpoznání pohybu joysticku
const int MOVE_THRESH_X = 35;
const int MOVE_THRESH_Y = 35;

// Ochrana proti zákmitům tlačítka (ms)
const int BUTTON_DEBOUNCE_MS = 150;

// Minimální prodleva mezi opakovanými příkazy při držení joysticku (ms)
const int REPEAT_DELAY_MS = 220;

// Prodleva hlavní smyčky (ms)
const int LOOP_DELAY_MS = 50;

// BLE klávesnice — název zařízení viditelný v telefonu
BleKeyboard bleKeyboard("PhoneMediaJoystick", "xAI", 100);

// Čas stisknutí tlačítka (pro debounce)
unsigned long buttonPressStartMs = 0;

// Předchozí stav tlačítka
bool lastButtonState = false;

// Čas posledního pohybu joysticku (pro omezení opakování příkazů)
unsigned long lastMoveTimeMs = 0;

void setup()
{
  Serial.begin(115200);
  delay(1000);

  // Tlačítko s interním pull-up odporem
  pinMode(PIN_SW, INPUT_PULLUP);

  // Spuštění BLE klávesnice
  bleKeyboard.begin();
  Serial.println("PhoneMediaJoystick připraven");
}

void loop()
{
  // Pokud není BLE připojeno, čekáme
  if (!bleKeyboard.isConnected())
  {
    delay(300);
    return;
  }

  // Čtení surových hodnot osy X a Y z joysticku
  int xRaw = analogRead(PIN_VRX);
  int yRaw = analogRead(PIN_VRY);

  // Převod na rozsah -100..100; offset -27 kompenzuje mechanický střed joysticku
  int moveX = map(xRaw, 0, 4095, -100, 100) - 27;
  int moveY = map(yRaw, 0, 4095, -100, 100);

  // Aplikace mrtvé zóny
  if (abs(moveX) < DEADZONE)
    moveX = 0;
  if (abs(moveY) < DEADZONE)
    moveY = 0;

  // Stav tlačítka (LOW = stisknuto díky pull-up)
  bool buttonState = (digitalRead(PIN_SW) == LOW);

  unsigned long now = millis();

  // ── Náběžná hrana tlačítka: zaznamenáme čas stisknutí ───────────────────
  if (buttonState && !lastButtonState)
  {
    if (now - buttonPressStartMs > BUTTON_DEBOUNCE_MS)
      buttonPressStartMs = now;
  }

  // ── Sestupná hrana tlačítka: přehrát/pozastavit, přijmout hovor nebo zavěsit
  if (!buttonState && lastButtonState)
  {
    bleKeyboard.write(KEY_MEDIA_PLAY_PAUSE);
    Serial.println("TLAČÍTKO -> PŘEHRÁT/POZASTAVIT / PŘIJMOUT-ZAVĚSIT HOVOR");
  }

  lastButtonState = buttonState;

  // ── Ovládání joystickem: přepínání skladeb a hlasitost ───────────────────
  if (now - lastMoveTimeMs > REPEAT_DELAY_MS)
  {
    bool moved = false;

    if (moveX < -MOVE_THRESH_X)
    {
      // Joystick doleva -> předchozí skladba
      bleKeyboard.write(KEY_MEDIA_PREVIOUS_TRACK);
      Serial.println("MEDIA -> PŘEDCHOZÍ SKLADBA");
      moved = true;
    }
    else if (moveX > MOVE_THRESH_X)
    {
      // Joystick doprava -> další skladba
      bleKeyboard.write(KEY_MEDIA_NEXT_TRACK);
      Serial.println("MEDIA -> DALŠÍ SKLADBA");
      moved = true;
    }
    else if (moveY < -MOVE_THRESH_Y)
    {
      // Joystick nahoru -> zvýšení hlasitosti
      bleKeyboard.write(KEY_MEDIA_VOLUME_UP);
      Serial.println("MEDIA -> ZVÝŠIT HLASITOST");
      moved = true;
    }
    else if (moveY > MOVE_THRESH_Y)
    {
      // Joystick dolů -> snížení hlasitosti
      bleKeyboard.write(KEY_MEDIA_VOLUME_DOWN);
      Serial.println("MEDIA -> SNÍŽIT HLASITOST");
      moved = true;
    }

    if (moved)
      lastMoveTimeMs = millis();
  }

  delay(LOOP_DELAY_MS);
}
