# A11y Mouth Mouse — A Mouth-Controlled Accessibility Mouse

![A11y Mouth Mouse Prototype](./mouth-mouse-prototype.png)

## Why this project exists

A computer isn't a luxury anymore — it's a basic need. Education, communication, work, social life, and sometimes even the ability to live independently, all depend on being able to access a computer. But a standard mouse makes that access completely impossible for someone who can't use their hands.

Commercial "mouth-controlled" solutions do exist, but most of them cost **hundreds, sometimes thousands, of dollars** — because they're built for a small market and priced as medical devices. That cost puts this technology out of reach for a lot of people who need it.

**The goal of this project is simple:** build something that does the same job, using around **$10-15** worth of parts (an ESP32-S3 board + a joystick module), at a fraction of the cost of commercial alternatives. The code is fully open, the circuit is simple, and anyone can build it themselves or with a bit of help from someone close to them.

This is a small but concrete contribution to the idea that everyone should be able to use a computer. Hopefully others will copy it, improve it, and adapt it to their own needs.

---

## How it works

The device shows up to the computer as a standard **USB mouse** — no extra drivers, no software to install. Plug it in and it works.

The user steers the joystick with a rod held in their mouth, and the cursor moves accordingly. Pressing the joystick inward (like pressing an R3 button on a game controller) triggers the click functions.

### Movement

The cursor moves in whatever direction the joystick is pushed. Light pushes move the cursor slowly, harder pushes move it faster — giving both fine, precise control and fast, wide movement.

### Click logic

| Action | Result |
|---|---|
| Short press, release immediately | **Left click** |
| Two quick press-releases in a row (≤0.3s apart) | **Double click** |
| Press and hold still for ~0.5s | **Right click** |
| Press and hold, then move the joystick up/down | **Scroll mode** |

In scroll mode the cursor stops moving — only the page scrolls up or down. Releasing the button returns to normal mode.

---

## What you need (parts list)

| Part | Note |
|---|---|
| ESP32-S3 dev board | **Required.** A regular ESP32 (WROOM-32) won't work — native USB support (needed to register as a USB mouse) only exists on the S2/S3 series. |
| Analog joystick module (HW-504 or similar) | Standard module with X/Y axes + a push button (SW) |
| USB-C cable (data-capable) | Must be plugged into the board's **native USB port** (explained below) |
| A few jumper wires | For the connections |

**Total cost:** roughly **$8-15**, depending on where you source the parts — a fraction of what commercial alternatives cost.

---

## Wiring diagram

```
Joystick Module           ESP32-S3
─────────────────────────────────────
GND        ─────────────  GND
VCC        ─────────────  3V3   *
VRx        ─────────────  GPIO1
VRy        ─────────────  GPIO2
SW         ─────────────  GPIO4
```

**\* A note on power:** The joystick module works perfectly fine on **3.3V** — there's no need to connect it to 5V. The ESP32-S3's ADC pins aren't 5V-tolerant, so connecting 5V without a voltage divider in between could damage the pin. To keep things simple, we recommend wiring the module directly to **3V3**. If you'd still rather use 5V, you'll need to add extra circuitry (a voltage divider or level shifter) to protect the ADC input.

### Watch out: two different USB ports

Most ESP32-S3 dev boards have **two separate USB-C ports**:

1. **UART port** — only for flashing code and Serial Monitor. The board will never register as a "mouse" through this port.
2. **Native USB / OTG port** — the port that makes the board show up as a real USB mouse. After flashing, you need to move the cable to **this port**.

Check your board's labeling or documentation to see which port is which.

---

## Setup

1. **Install Arduino IDE** and add the ESP32 board package:
   - `File > Preferences` → add this to Additional Boards Manager URLs:
     ```
     https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
     ```
   - `Tools > Board > Boards Manager` → search "esp32" → install the Espressif Systems package

2. **Configure the board settings:**
   - `Tools > Board` → **ESP32S3 Dev Module**
   - `Tools > USB Mode` → **USB-OTG (TinyUSB)** ← the mouse won't work without this setting

3. **Flash the code** (the `.ino` file in this repo) — flashing happens through the UART port.

4. **Move the cable to the native USB port**, and check that the device shows up on your computer as an "HID-compliant mouse."

5. If needed, fine-tune `DEAD_ZONE`, `SCROLL_ZONE`, `HOLD_MS`, and `DOUBLE_CLICK_MS` in the code to match your own speed and control needs — each one is commented in the source.

---

## Dimensions (prototype enclosure)

- **Base:** 90 mm x 60 mm
- **Height (including joystick):** 85 mm
- **Enclosure height:** 24 mm
- **Weight:** ~160 g

*(Note: these are dimensions for a concept prototype; ergonomics, materials, and electronics layout may change before any production version.)*

---

## Contributing


If you find a bug, have an idea, or built your own version, feel free to open an issue or send a pull request.

---

## Disclaimer

This is a hobby/community project, not a certified medical device. Use at your own risk, and pay particular attention to hygiene and safety for any parts that come into contact with the mouth.
