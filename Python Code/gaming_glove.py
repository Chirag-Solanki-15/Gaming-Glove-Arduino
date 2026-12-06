
import serial
from pynput.keyboard import Controller

# Change COM6 to the port shown in Arduino IDE
PORT = "COM6"
BAUD_RATE = 9600

keyboard = Controller()

key_map = {
    "LEFT": "a",
    "RIGHT": "d",
    "FORWARD": "w",
    "BACKWARD": "s"
}

current_key = None

try:
    with serial.Serial(PORT, BAUD_RATE, timeout=1) as arduino:
        print("Gaming glove connected.")
        print("Press Ctrl+C to stop.")
        arduino.reset_input_buffer()

        while True:
            line = arduino.readline().decode(
                "utf-8", errors="ignore"
            ).strip()

            if line not in ("LEFT", "RIGHT", "FORWARD",
                            "BACKWARD", "CENTER"):
                continue

            new_key = key_map.get(line)

            if new_key != current_key:
                if current_key is not None:
                    keyboard.release(current_key)

                if new_key is not None:
                    keyboard.press(new_key)

                current_key = new_key

except KeyboardInterrupt:
    print("\nController stopped.")

except serial.SerialException as error:
    print("Serial connection error:", error)

finally:
    for key in ("a", "d", "w", "s"):
        try:
            keyboard.release(key)
        except Exception:
            pass

    print("All movement keys released.")
