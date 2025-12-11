import serial
import csv
import time

port = "COM8" 
baud = 115200

ser = serial.Serial(port, baud)
time.sleep(2)  

filename = "gesture_train_data.csv"

with open(filename, "a", newline="") as f:
    writer = csv.writer(f)
    print("Recording")
    while True:
        try:
            line = ser.readline().decode('utf-8').strip()
            if line and not line.startswith("timestamp"):
                writer.writerow(line.split(","))
                print(line)
        except KeyboardInterrupt:
            print("\nStopped recording.")
            break
