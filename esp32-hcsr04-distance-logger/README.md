# ESP32 HC-SR04 Distance Logger

Request HC-SR04 distance readings over USB serial and log the values continuously with a Python script.

## Project Layout

- `firmware/hcsr04_serial_reader/hcsr04_serial_reader.ino`: Arduino sketch (ESP32 firmware)
- `python/hcsr04_distance_logger.py`: Python logging script
- `media/`: wiring and reference images
- `logs/`: runtime logs (ignored by git)

## Hardware

- ESP32 development board
- HC-SR04 ultrasonic sensor
- Jumper wires
- USB data cable

## Wiring

Firmware uses these pins:

- `TRIG_PIN`: GPIO 12
- `ECHO_PIN`: GPIO 14

## Firmware Setup

1. Open `firmware/hcsr04_serial_reader/hcsr04_serial_reader.ino` in Arduino IDE.
2. Select the correct ESP32 board and COM port.
3. Upload the sketch.

The firmware listens for:

- `GET_DISTANCE`

and responds with:

- `VALUE:DISTANCE:<cm>`

## Python Setup

Install the dependency:

```bash
pip install pyserial
```

Run the logger:

```bash
python python/hcsr04_distance_logger.py
```

The script auto-detects common ESP32 USB bridges (CH9102/CP210) and writes readings to `logs/automation_log.txt`.

## Notes

- The logger runs continuously until you press `Ctrl+C`.
- If you use a 5V HC-SR04 module, ensure the echo signal is level-shifted to 3.3V for the ESP32.
