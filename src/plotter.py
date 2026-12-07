import collections

import matplotlib.animation as animation  # noqa: PLR0402
import matplotlib.pyplot as plt
import serial

ser = serial.Serial("COM5", 115200, timeout=1)
N = 1000
sp = collections.deque([0] * N, maxlen=N)
act = collections.deque([0] * N, maxlen=N)
pwm = collections.deque([0] * N, maxlen=N)

fig, (ax1, ax2) = plt.subplots(2, 1, sharex=True, figsize=(11, 6))

(l1,) = ax1.plot(sp, label="setpoint")
(l2,) = ax1.plot(act, label="actual")
ax1.set_ylim(0, 200)
ax1.legend(loc="upper left")

(l3,) = ax2.plot(pwm, label="PWM output", color="tab:green")
ax2.set_ylim(-10, 270)
ax2.legend(loc="upper left")


def update(_):
    while ser.in_waiting:
        try:
            a, b, c = map(float, ser.readline().decode().strip().split(","))
            sp.append(a)  # type: ignore
            act.append(b)  # type: ignore
            pwm.append(c)  # type: ignore
        except ValueError:
            pass
    l1.set_ydata(sp)
    l2.set_ydata(act)
    l3.set_ydata(pwm)
    return l1, l2, l3


ani = animation.FuncAnimation(fig, update, interval=20, blit=True)
plt.show()
ser.close()
