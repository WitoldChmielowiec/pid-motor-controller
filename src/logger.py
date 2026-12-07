import time
from pathlib import Path

import serial

PORT = "COM5"
BAUD = 115200
LOOP_PERIOD_S = 0.05

out_path = Path(__file__).parent.parent / "data" / "step.csv"
out_path.parent.mkdir(exist_ok=True)

ser = serial.Serial(PORT, BAUD, timeout=1)
time.sleep(2)
ser.reset_input_buffer()

rows = 0
print(f"Logging to {out_path}, Ctrl+C to stop")
with open(out_path, "w") as f:
    f.write("t_s,setpoint,actual,pwm\n")
    try:
        while True:
            line = ser.readline().decode(errors="replace").strip()
            try:
                sp, act, pwm = map(float, line.split(","))
            except ValueError:
                continue
            f.write(f"{rows * LOOP_PERIOD_S:.2f},{sp},{act},{pwm}\n")
            rows += 1
    except KeyboardInterrupt:
        pass

ser.close()
print(f"Saved {rows} rows ({rows * LOOP_PERIOD_S:.1f} s)")
