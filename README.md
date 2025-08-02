# 🕒 ATmega32A + DS1307 Digital Clock

This project is a real-time digital clock built with an **ATmega32A** microcontroller and a **DS1307 RTC (Real-Time Clock)** module. The current time and date are fetched via I2C and displayed on a **16x2 character LCD**, updated precisely every second using **Timer1 interrupt**.

---

## 🔧 Features

- Real-time clock and calendar display
- Uses DS1307 RTC for accurate timekeeping
- I2C communication with DS1307
- LCD1602 display for date and time
- Timer1-based non-blocking time refresh (every 1 second)
- Efficient flag-based screen update (no flicker)

---

## 📌 Technologies Used

- **AVR Microcontroller:** ATmega32A
- **RTC Module:** DS1307 (with backup battery)
- **Display:** 16x2 Character LCD (HD44780 compatible)
- **Communication Protocol:** I2C (Software implementation)
- **Language:** C (CodeVisionAVR / AVR-GCC compatible)

---

## 🖥️ Circuit Overview

| Component | Connection to ATmega32A |
|----------|-------------------------|
| DS1307 SDA | PB0 (or custom, via software I2C) |
| DS1307 SCL | PB1 |
| LCD RS / E / D4–D7 | Connected to any available digital pins |
| SQW/OUT (optional) | Can be connected to INT0 or Timer input |
| VBAT | Connected to 3V battery (CR2032) for backup |

> **Note:** I2C is implemented via software (`i2c.h`) using arbitrary pins. You can change SDA/SCL pins in the library if needed.

---

## 🚀 How It Works

- **Timer1** is configured in CTC mode to generate an interrupt every 100ms.
- A software counter counts 10 ticks (1 second total).
- When 1 second passes, a flag (`update_flag`) is set.
- In the main loop, if the flag is set, the code:
  - Fetches the latest time and date from DS1307
  - Clears and updates the LCD with the new values

This method ensures smooth, efficient display updates without unnecessary I2C traffic or LCD flickering.

---

## 📷 Demo Preview

> *(Optional: insert an image or GIF of the working setup here)*

---

## 🛠️ Setup & Compilation

You can compile this project using:

- [CodeVisionAVR](https://www.hpinfotech.ro/)
- [AVR-GCC + Makefile](for example, in PlatformIO or AVR toolchain)
- Any compatible ISP programmer to upload the hex file

---

## 🧠 Notes

- Do not update LCD inside interrupt service routines (ISR) — always use a flag.
- If you connect `SQW/OUT` from DS1307 to INT0, you can create an even more precise 1Hz trigger.

---

## 📄 License

This project is open source and available under the MIT License.
