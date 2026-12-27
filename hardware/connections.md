# Parts and wiring

Use a classic ESP32 DevKit powered over USB. Disconnect power before changing connections. Follow the printed pin labels on your modules.

| Part | Connection |
|---|---|
| HC-SR04 ultrasonic sensor | VCC to USB 5 V if exposed by the board, GND to common ground, TRIG to GPIO5 |
| HC-SR04 ECHO | Connect ECHO through 10 kΩ to GPIO18. Connect 15 kΩ from that same GPIO18 junction to GND |
| Active-LOW IR proximity module | Use a 3.3 V compatible module. VCC to 3V3, GND to ground and digital OUT to GPIO27 |
| SSD1306 OLED | 128 × 64 I²C module, 3.3 V supply, GND, SDA to GPIO21, SCL to GPIO22. Default address 0x3C |
| SG90 positional servo | Signal to GPIO13. Red to external regulated 5 V, brown to supply negative. Also connect supply negative to ESP32 GND |
| Red LED | GPIO2 through 330 Ω to anode, cathode to GND |
| Active-HIGH buzzer module | 3.3 V module with onboard driver. VCC to 3V3, GND to ground, SIG to GPIO25. Add a 10 kΩ pull-down from SIG to ground |

**Keep the servo supply positive separate from the ESP32 supply.** Size the servo supply for its peak current. Use a servo compatible with a 3.3 V control signal. Never power the motor from a GPIO. The ECHO divider reduces a nominal 5 V pulse to 3 V. Do not connect ECHO directly to the ESP32.

Mount the ultrasonic sensor above the bin, pointing straight down and clear of the walls. Mount the IR sensor outside the opening so the lid does not trigger it. Test with a card first. If the lid stays open, check the IR module polarity and adjust its sensitivity. If the display stays blank, check the address and confirm it uses the SSD1306 controller.

[Wiring diagram](circuit-diagram.svg) · [Ultrasonic pin guide](https://learn.adafruit.com/ultrasonic-sonar-distance-sensors/pinouts) · [ESP32Servo library](https://github.com/madhephaestus/ESP32Servo)
