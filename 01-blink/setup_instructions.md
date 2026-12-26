**Steps:**

1. Go to wokwi.com → New Project → **ESP32**
2. It opens with a default `diagram.json` already containing just the ESP32 board. Don't paste their JSON wholesale — instead, **drag and drop** an LED and a resistor from the parts panel onto the canvas yourself (there's a "+" or parts list on the left). This matters: physically placing them is the actual lesson, not copy-pasting coordinates.
3. Wire them by dragging from pin to pin: **GPIO2 → resistor leg 1**, **resistor leg 2 → LED anode (A)**, **LED cathode (C) → GND**. Wokwi draws the wire as you drag.
4. In the code editor (`sketch.ino` tab), type out the `setup()`/`loop()` code yourself — don't paste, type it. Typing builds muscle memory for `pinMode`/`digitalWrite`/`delay` syntax that copy-paste skips entirely.
5. Hit ▶ Run. Confirm LED blinks + Serial Monitor prints "LED ON"/"LED OFF".