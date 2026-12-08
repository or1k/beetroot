# Beetroot Academy — Embedded Development

PlatformIO-проєкт: ESP32-S3 DevKitC-1 (корінь, Arduino framework) і STM32F411 "Black Pill" (папка `stm32/`, STM32Cube HAL).
У `src/` (і `stm32/`) — поточне завдання, попередні — в `homework/`.

## Поточне ДЗ 4.1: UART-комунікація між мікроконтролерами

- Кнопка на **ESP32** (BOOT) → по UART символ `T` → **STM32** перемикає свій світлодіод (PC13).
- Кнопка на **STM32** (KEY, PA0) → по UART символ `T` → **ESP32** перемикає світлодіод на GPIO4.

| Сторона | Код | UART | Кнопка | Світлодіод |
|---|---|---|---|---|
| ESP32-S3 | [src/main.cpp](src/main.cpp) | `Serial1`: TX GPIO17, RX GPIO18, 115200 8N1 | BOOT (GPIO0), антидребезг 50 мс | GPIO4 → 220 Ом → LED |
| STM32F411 | [stm32/src/main.cpp](stm32/src/main.cpp) | USART2: TX PA2, RX PA3, 115200 8N1, прийом у перериванні | KEY (PA0), EXTI + антидребезг 50 мс | вбудований PC13 |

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
## Попередні завдання (`homework/`)
- `miniproject_automotive_m3/` — міні-проєкт модулів 2 + 3 (фари, дзеркало з енкодером, двигун від потенціометра);
- `buzzer/` — ДЗ 3.4: неблокуючий плеєр для зумера (LEDC, тік 50 мс) — ESP-IDF;
- `pwm/` — ДЗ 3.3: потенціометр керує яскравістю LED і швидкістю двигуна (LEDC);
- `adc_calibration/` — ДЗ 3.2: калібрування ADC, похибка формули, графік нелінійності;
- `sma/` — ДЗ 3.1: SMA-фільтр для LDR на ESP-IDF, гістерезис;
- `miniproject_automotive/` — міні-проєкт (модуль 2, урок 7): замок, аварійка, поворотники, датчик удару; DL → CL → BL;
- `debounce_idf/` — ДЗ 2.6: debounce на ESP-IDF, state-based на апаратному таймері `gptimer`;
- `timers/` — ДЗ 2.5: апаратний таймер керує витяжним вентилятором (реле), watchdog, лог, LED;
- `debounce/` — ДЗ 2.4: 4 методи debounce + RC-фільтр, порівняльна таблиця;
- `superloop/` — ДЗ 2.3: три незалежні LED (200 / 500 / 1000 мс) у superloop на `millis()`;
- `relay/` — вимірювання часу спрацювання реле (`micros()` + переривання), результати 10 вимірювань;
- `motor_control/` — код з уроку: PWM-керування DC-мотором через транзистор, команди off / low / mid / high з Serial;
- `embedded_blink/` — Blink в стилі Embedded C++: `enum class`, `static constexpr`, кнопка через переривання, час `loop()`;
- `headlight_hazard/` — Варіант 2: адаптивна фара (LDR) + аварійна сигналізація, схема та симуляція Wokwi;
- `1.5_bounce.cpp` — дослідження брязкоту кнопки через переривання;
- `1.6_ldr_alt.cpp` — LDR, АЦП і похибка `analogRead()` vs `analogReadMilliVolts()`;
- `police_flasher.cpp` — поліцейська мигалка.
