#include <Arduino.h>

// ДЗ 4.1: UART-комунікація між мікроконтролерами — сторона ESP32-S3.
//   Кнопка BOOT на ESP32  -> по UART відправляємо 'T' -> STM32 перемикає свій світлодіод.
//   STM32 надсилає 'T'    -> ESP32 перемикає світлодіод на GPIO4.
//
// Схема:
//   ESP32 GPIO17 (TX) -> STM32 PA3 (RX)
//   ESP32 GPIO18 (RX) <- STM32 PA2 (TX)
//   ESP32 G           -  STM32 G (спільна земля обов'язково)
//   ESP32 GPIO4 -> 220 Ом -> LED -> GND

#define UART_TX_PIN 17
#define UART_RX_PIN 18
#define UART_BAUD 115200

#define BUTTON_PIN 0 // вбудована кнопка BOOT
#define LED_PIN 4

#define CMD_TOGGLE 'T' // команда "перемкни світлодіод"
#define DEBOUNCE_MS 50

bool ledOn = false;

// Кнопка з антидребезгом: повертає true один раз на кожне натискання
bool buttonPressed()
{
    static bool stablePressed = false;
    static bool lastRead = false;
    static u32_t lastChange = 0;

    bool pressedNow = digitalRead(BUTTON_PIN) == LOW;
    if (pressedNow != lastRead)
    {
        lastRead = pressedNow;
        lastChange = millis();
    }

    if (millis() - lastChange >= DEBOUNCE_MS && pressedNow != stablePressed)
    {
        stablePressed = pressedNow;
        return stablePressed; // спрацьовуємо лише на натискання, не на відпускання
    }
    return false;
}

void setup()
{
    Serial.begin(115200);                                          // лог у Serial Monitor
    Serial1.begin(UART_BAUD, SERIAL_8N1, UART_RX_PIN, UART_TX_PIN); // UART до STM32

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    Serial.println("ESP32 UART ready: BOOT -> STM32 LED, STM32 KEY -> ESP32 LED");
}

void loop()
{
    // 1) Кнопка ESP32 -> команда на STM32
    if (buttonPressed())
    {
        Serial1.write(CMD_TOGGLE);
        Serial.println("[ESP32] button -> sent 'T' to STM32");
    }

    // 2) Команда від STM32 -> світлодіод ESP32
    while (Serial1.available())
    {
        char c = Serial1.read();
        if (c == CMD_TOGGLE)
        {
            ledOn = !ledOn;
            digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
            Serial.printf("[ESP32] received 'T' from STM32 -> LED %s\n", ledOn ? "ON" : "OFF");
        }
    }
}
