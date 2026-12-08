#include <Arduino.h>

// ESP32-S3 як USB-UART "міст" для STM32 (замість адаптера USB-TTL з уроку).
// Усе, що STM32 пише в UART, з'являється в Serial Monitor ESP32,
// а команди, набрані в Serial Monitor (наприклад get-log), ідуть на STM32.
//
// Провідники ті самі, що в ДЗ 4.1:
//   ESP32 GPIO17 (TX) -> STM32 PA3 (RX)
//   ESP32 GPIO18 (RX) <- STM32 PA2 (TX)
//   ESP32 G           -  STM32 G

#define UART_TX_PIN 17
#define UART_RX_PIN 18
#define UART_BAUD 115200

void setup()
{
    Serial.begin(115200);
    Serial1.begin(UART_BAUD, SERIAL_8N1, UART_RX_PIN, UART_TX_PIN);
    Serial.println("ESP32 <-> STM32 UART bridge ready");
}

void loop()
{
    while (Serial1.available())
    {
        Serial.write(Serial1.read()); // STM32 -> монітор
    }
    while (Serial.available())
    {
        Serial1.write(Serial.read()); // монітор -> STM32
    }
}
