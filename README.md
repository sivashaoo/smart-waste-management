# Smart Waste Management

An ESP32 opens a lightweight model bin when an infrared sensor detects a hand. A downward-facing ultrasonic sensor measures the remaining space. An OLED shows the fill percentage and a progress bar. The red LED and buzzer signal when collection is due.

[Arduino sketch](SmartWaste/SmartWaste.ino) · [Wiring and parts](hardware/connections.md)

![Smart bin wiring with ultrasonic and infrared sensors, servo, OLED and alerts](hardware/circuit-diagram.svg)

## Components Required

| Quantity | Component | Purpose |
| --- | --- | --- |
| 1 | Classic ESP32 DevKit | Controller |
| 1 | HC-SR04 | Fill-height measurement |
| 1 | Active-LOW IR proximity module, 3.3 V compatible | Hand detection |
| 1 | SSD1306 128×64 I²C OLED | Fill display; optional at runtime |
| 1 | SG90 servo compatible with 3.3 V signal | Lightweight lid model |
| 1 | External regulated 5 V supply rated for servo peak current | Separate servo power |
| 1 | Red LED | Collection alert |
| 1 | 330 Ω resistor | LED current limit |
| 2 | 10 kΩ resistors | ECHO divider and buzzer pull-down |
| 1 | 15 kΩ resistor | ECHO divider |
| 1 | 3.3 V active-HIGH buzzer module with driver | Audio alert |
| 1 | Lightweight model bin and lid | Supervised demonstration |
| 1 | USB cable / suitable USB power supply | Board power and programming |
| As needed | Breadboard and jumper wires | Low-voltage bench connections |

## Run the project

1. Wire the circuit with power off. Fit the ECHO divider and use separate servo power. Leave the servo horn disconnected for the first test.
2. In Arduino IDE, install **esp32 by Espressif Systems** and the **ESP32Servo**, **Adafruit SSD1306** and **Adafruit GFX Library** libraries with their dependencies.
3. Open `SmartWaste/SmartWaste.ino`. Select your classic ESP32 DevKit and USB port. Upload, then open Serial Monitor at **115200 baud**.
4. Check the open and closed positions without the linkage. Adjust `CLOSED_ANGLE` and `OPEN_ANGLE` to avoid binding. Disconnect power before fitting a lightweight foam lid. Keep fingers away from the hinge.
5. Set `EMPTY_CM` to the gap from the ultrasonic sensor to the empty floor. Set `FULL_CM` to the gap at the maximum usable fill height. Upload again.

## Bench tests

| Test using the default calibration | Expected response |
|---|---|
| Place a flat target 80 cm below the sensor | Approximately 0% |
| Move the target to 42.5 cm | Approximately 50% |
| Move it to 20 cm | COLLECT at 80%, steady LED and a short beep every 10 seconds |
| Return it to 27.5 cm or farther | Collection alert clears at 70% |
| Trigger the IR sensor for at least 60 ms | Lid opens and fill sampling pauses |
| Clear the IR sensor | Lid closes after 3 seconds. Measurements resume after 1.2 seconds of settling |
| Remove the echo target from range | ECHO FAULT, flashing LED and no fill value |

The sketch uses the median of three valid echoes or the mean of two. Fewer than two usable readings produce a fault. A later valid group restores the display. The OLED is optional at runtime. Serial output works without it.

## Limits

The percentage estimates fill height, not weight or exact volume. Irregular surfaces can scatter echoes. The alerts are local. The IR module requests opening and cannot guarantee obstruction detection. The sketch reports commanded positions without servo feedback. Use only for a supervised tabletop model.

**Author** Sivasahoo · [Original project](https://github.com/sivashaoo/mini-projects/tree/main/smart-waste-management)
