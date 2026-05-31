import serial
import serial.tools.list_ports
import time
from datetime import datetime
from pathlib import Path

LOG_PATH = Path(__file__).resolve().parent.parent / "logs" / "automation_log.txt"

def find_esp32():
    """Auto-detect ESP32 COM port"""
    ports = serial.tools.list_ports.comports()
    for port in ports:
        if "CH9102" in port.description or "CP210" in port.description or "USB" in port.description:
            return port.device
    return None

def send_command(ser, cmd, timeout=2):
    """Send command, read response"""
    ser.write(f"{cmd}\n".encode())
    start = time.time()
    response = []
    while time.time() - start < timeout:
        if ser.in_waiting:
            line = ser.readline().decode().strip()
            response.append(line)
            # Stop if we got a complete response
            if line.startswith(("OK:", "ERROR:", "STATUS:", "VALUE:")):
                break
    return response

def log_event(message):
    """Add timestamped log entry"""
    timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    log_entry = f"[{timestamp}] {message}"
    print(log_entry)
    
    # Also save to file
    LOG_PATH.parent.mkdir(parents=True, exist_ok=True)
    with open(LOG_PATH, "a", encoding="utf-8") as f:
        f.write(log_entry + "\n")

# Main automation
def main():
    print("Searching for ESP32...")
    port = find_esp32()
    if not port:
        print("ERROR: ESP32 not found. Check USB connection.")
        return
    
    print(f"Found ESP32 on {port}")

    
    try:
        ser = serial.Serial(port, 115200, timeout=1)
        time.sleep(2)  # Wait for ESP32 to reset
        ser.reset_input_buffer()
        
        log_event("Connected to ESP32")
        
        print("\n--- Starting Continuous Distance Logging (Press Ctrl+C to stop) ---")

        while True:
            # 1. Transmit request payload
            resp = send_command(ser, "GET_DISTANCE", timeout=0.05)

            # 2. Extract and evaluate reply
            if resp:
                for line in resp:
                    if line.startswith("VALUE:DISTANCE:"):
                        # Extract the data slice after the second colon
                        raw_value = line.replace("VALUE:DISTANCE:", "")
                        distance_cm = float(raw_value)

                        # Process and evaluate data limits
                        log_entry = f"Distance: {distance_cm:.2f} cm"
                        log_event(log_entry)

            # 3. Deterministic sampling interval (50 Hz refresh rate)
            time.sleep(0.02)

    except KeyboardInterrupt:
        print("\nLogging stopped by operator.")
        if 'ser' in locals() and ser.is_open:
            ser.close()
            print("Serial connection safely closed.")
    except Exception as e:
        log_event(f"ERROR: {str(e)}")
        print(f"Error: {e}")

if __name__ == "__main__":
    main()