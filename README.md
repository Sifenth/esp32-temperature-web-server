# ESP32 Temperature Web Server

This is the web version of my temperature sensor board, one of my second-year Mechatronics & Robotics projects at De Montfort University. An LM35 sensor goes through an op-amp amplifier I designed, an ESP32-C6 reads it, and the temperature shows up live on a web page you can open from any device on the same network.

I took it from a written spec all the way to a working product: the circuit and PCB in KiCad, soldering the board myself, and an enclosure designed in Creo Parametric and 3D-printed.

![The soldered amplifier board](images/board.jpg)

*The board I soldered: the LM358 op-amp, the gain and divider resistors, the decoupling capacitors and the header pins.*

![The live temperature web page](images/web-page.png)

*The page the ESP32 serves. It asks for a new reading every 2 seconds, so it updates by itself without reloading.*

## How it works

The main problem was the signal. The LM35 only gives 10 mV per °C, so 0–100 °C is just 0–1 V, which is a small slice of what the ADC can actually read. So I amplified it with an LM358 op-amp in non-inverting mode, with a gain of about 3.7.

But that created the next problem. Amplified, the signal could reach around 3.7 V, and the ESP32-C6 runs at 3.3 V, so it could get damaged. I added a voltage divider with two equal resistors to halve it, then in the code I reversed both steps (×2 for the divider, then ÷ the gain) to get back the real sensor voltage. It felt strange at first to amplify a signal and then cut it in half, but each step fixes a different problem: resolution first, then protection.

After that the code converts the voltage to °C and °F, averages 10 readings every 2 seconds to smooth out the noise, prints everything in the Serial Monitor, and sends the latest value to the web page.

## Hardware

- ESP32-C6
- LM35 temperature sensor
- LM358 op-amp (DIP-8)
- My own PCB with the gain and divider resistors and 100 nF decoupling capacitors

![KiCad 3D view of the PCB](images/pcb-3d.png)

*The KiCad 3D view of the board. It's through-hole and comes out at 35.04 × 23.87 mm.*

![Enclosure designed in Creo Parametric](images/enclosure.png)

*The enclosure I designed in Creo Parametric before 3D-printing it.*

## What I learned

On paper the gain was exactly 3.7, but once I measured the real resistors, their tolerance pushed it to about 3.72. A small difference, but it taught me to measure what I actually built instead of trusting the numbers on paper. That's why `GAIN` is a constant you set yourself in the code.

The hardware taught me the rest. My first replacement sensor gave wrong readings because it wasn't genuine, and a proper one from Farnell fixed it. And pressing the board into my enclosure too hard cracked its display, which was a good lesson in designing around real tolerances, not just what fits on screen.

I wouldn't call it a finished product, but it was the first time I took a circuit from paper to a working board myself.

## Running it yourself

1. Install the ESP32 board package in the Arduino IDE.
2. Set **Tools → USB CDC On Boot → Enabled**, otherwise the Serial Monitor won't work over USB-C.
3. In the `TempSensOnline` folder, copy `secrets_example.h`, rename the copy to `secrets.h`, and put your Wi-Fi name and password in it. It has to be a 2.4 GHz network. `secrets.h` is in the `.gitignore`, so your password never ends up online.
4. Change `GAIN` in the code to the gain you measured from your own resistors.
5. Upload, open the Serial Monitor at 115200 baud, and open the IP address it prints in a browser on the same network.

## Files

- `TempSensOnline/TempSensOnline.ino`: the sketch
- `TempSensOnline/secrets_example.h`: the template for your Wi-Fi details
- `images/`: the photos and renders in this README

## Tools

KiCad · Creo Parametric · Arduino IDE · ESP32-C6
