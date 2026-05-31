# ESP32 LED Serial Control

Control the ESP32 on-board LED through USB serial commands and verify behavior with a Python test sequence.

## Project Layout

- `firmware/led_serial_control/led_serial_control.ino`: Arduino sketch (ESP32 firmware)
- `python/led_serial_controller.py`: Python automation script
- `logs/`: runtime logs (ignored by git)

## Hardware

- ESP32 development board
- USB data cable

## Firmware Setup

1. Open `firmware/led_serial_control/led_serial_control.ino` in Arduino IDE.
2. Select the correct ESP32 board and COM port.
3. Upload the sketch.

The firmware listens for the following commands:

- `LED_ON`
- `LED_OFF`
- `STATUS`
- `BLINK`

## Python Setup

Install the dependency:

```bash
pip install pyserial
```

Run the test sequence:

```bash
python python/led_serial_controller.py
```

The script auto-detects common ESP32 USB bridges (CH9102/CP210) and logs output to `logs/automation_log.txt`.

## Expected Output

You should see `OK:` responses in the console and the LED should reflect the commands.
