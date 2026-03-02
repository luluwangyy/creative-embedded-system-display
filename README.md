# REALITY ↔ FANTASY

A generative typographic art piece for the **ESP32 TTGO T-Display**. Two seven-letter words — *REALITY* and *FANTASY* —  transform into each other, one letter at a time.

---

![REALITY FANTASY demo](./assets/demo.gif)
*Letters in red are still evolving; white letters have locked into place*

---

## Concept
The choice of words is deliberate. REALITY and FANTASY share the same length and rhythm, but have opposite meanings. As someone who creates art and also studies CS, I always find my mind caught between realistic solutions and fantastical imagination — and more often, somewhere in the grey area in between. This installation uses a very minimalist and direct way to portray this mindset.

---

## Hardware

| Component | Details |
|-----------|---------|
| Board | ESP32 TTGO T-Display (135 × 240 px) |
| Battery | 3.3V|


---

## Software Requirements

- [Arduino IDE](https://www.arduino.cc/en/software) v2.x
- ESP32 board support via Arduino Boards Manager
- **Library:** [`TFT_eSPI`](https://github.com/Bodmer/TFT_eSPI) by Bodmer

### Installing TFT_eSPI

1. In Arduino IDE: `Sketch > Include Library > Manage Libraries`
2. Search **TFT_eSPI** and install




---

## Troubleshooting


**Garbled display / wrong orientation**
→ Try `tft.setRotation(0)` through `(3)` until the orientation is correct for your mount.

**Upload fails**
→ Hold the BOOT button on the board while clicking Upload, then release once upload begins.


