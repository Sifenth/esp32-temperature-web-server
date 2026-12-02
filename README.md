# ESP32 Temperature Web Server

A temperature sensor board that reads an LM35 sensor through an op-amp amplifier and shows the live temperature on a web page hosted by an ESP32-C6.

Built as part of a second-year Mechatronics & Robotics Engineering project at De Montfort University. I designed the circuit and PCB in KiCad, soldered the board, and designed a 3D-printed enclosure in Creo Parametric.

## How it works

- The LM35 outputs 10 mV per °C, so 0–100 °C is only 0–1 V. That uses a small part of the ADC's range.
- An LM358 op-amp in non-inverting mode amplifies the signal (gain ≈ 3.7).
- A voltage divider made of two equal resistors halves the amplified signal, so it stays safe for the 3.3 V ESP32-C6.
- The code reverses both steps (×2 for the divider, ÷ gain) to recover the sensor voltage, then converts it to °C and °F.
- It averages 10 readings every 2 seconds, prints them to the Serial Monitor, and serves them to a web page that refreshes on its own.

## Hardware

- ESP32-C6
- LM35 temperature sensor
- LM358 op-amp (DIP-8)
- Custom PCB with gain and divider resistors and 100 nF decoupling capacitors

## Setup

1. Install the ESP32 board package in the Arduino IDE.
2. Set **Tools → USB CDC On Boot → Enabled** so the Serial Monitor works over USB-C.
3. In the `TempSensOnline` folder, copy `secrets_example.h`, rename the copy to `secrets.h`, and enter your Wi-Fi name and password. Use a 2.4 GHz network.
4. Set `GAIN` in the code to the gain you measured from your own resistors.
5. Upload, open the Serial Monitor at 115200 baud, and open the IP address it prints in a browser on the same network.

## Files

- `TempSensOnline/TempSensOnline.ino`: the sketch
- `TempSensOnline/secrets_example.h`: template for your Wi-Fi details

## Tools

KiCad · Creo Parametric · Arduino IDE · ESP32-C6
