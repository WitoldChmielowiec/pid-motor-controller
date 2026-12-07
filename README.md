# pid-motor-controller

PID speed controller for a 12 V DC  motor with a Hall encoder on an Arduino Uno, with live plotting in Python.

> **Status:** first working and documented version.

## Parts and wiring

- Arduino Uno R3
- L298N 
- Waveshare 22346 motor
- 12 V adapter

Common GND between the adapter, the L298N and the Uno.

## Build and run

```
1. Open the project in PlatformIO
2. python -m venv .venv && .venv\Scripts\activate
3. pip install pyserial matplotlib
4. Set the COM port in plotter.py
5. python plotter.py
```

## Result

### Step response
![Step response](docs/step_response.png)

**Test conditions:** step from 0 to 150 RPM, control loop at 20 Hz

**Results:** rise time = 360 ms, steady-state error = 3 RPM

### Random setpoint
![Random setpoint](docs/random_setpoint.png)


## Known limits

- Gains were tuned by hand
- There is a lot of noise in the PWM output, since the encoder resolution is low and a slower control loop would increase the response time. 
- Code is structured poorly

## Future improvements

- Rewrite the a class-based structure
- Implement a better anti-windup scheme
- Log the tick count and the first/last tick times per loop iteration, so the speed is computed from the real time between ticks and a late first or early last tick no longer causes a low RPM reading and PWM jitter.

