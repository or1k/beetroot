# ДЗ 4.1: UART-комунікація між мікроконтролерами

ESP32: `esp32_main.cpp` → `src/main.cpp` кореня. STM32: `stm32_main.cpp` → `stm32/src/main.cpp`, `stm32_platformio.ini` → `stm32/platformio.ini`.


- Кнопка на **ESP32** (BOOT) → по UART символ `T` → **STM32** перемикає свій світлодіод (PC13).
- Кнопка на **STM32** (KEY, PA0) → по UART символ `T` → **ESP32** перемикає світлодіод на GPIO4.

| Сторона | Код | UART | Кнопка | Світлодіод |
|---|---|---|---|---|
| ESP32-S3 | [src/main.cpp](esp32_main.cpp) | `Serial1`: TX GPIO17, RX GPIO18, 115200 8N1 | BOOT (GPIO0), антидребезг 50 мс | GPIO4 → 220 Ом → LED |
| STM32F411 | [stm32/src/main.cpp](stm32_main.cpp) | USART2: TX PA2, RX PA3, 115200 8N1, прийом у перериванні | KEY (PA0), EXTI + антидребезг 50 мс | вбудований PC13 |

### Схема
| ESP32-S3 | STM32 | |
|---|---|---|
| GPIO17 (TX) | PA3 (RX) | ESP → STM |
| GPIO18 (RX) | PA2 (TX) | STM → ESP |
| G | G | спільна земля |

Обидві плати працюють на 3.3 В — перетворювач рівнів не потрібен.

### Збірка
- ESP32: корінь проєкту, `Upload and Monitor`.
- STM32: відкрити папку `stm32/` у VS Code (або `pio run -d stm32 -t upload`), прошивка через USB-C (DFU): затиснути BOOT0, натиснути NRST, відпустити BOOT0.

### Результат
Перевірено на платах: кнопка KEY на STM32 перемикає світлодіод на ESP32, кнопка BOOT на ESP32 перемикає синій світлодіод на STM32.
```n[ESP32] received 'T' from STM32 -> LED ON
[ESP32] received 'T' from STM32 -> LED OFF
[ESP32] button -> sent 'T' to STM32
[ESP32] button -> sent 'T' to STM32
```
![Serial Monitor ESP32](docs/uart_result.png)

STM32 прошивався через USB-C у режимі DFU (контакти SWD на платі не розпаяні): `upload_protocol = dfu`, драйвер WinUSB через Zadig.
