# 2-DOF Aero Testbed

![Tap test: the arm gets knocked up and the controller pulls it back](docs/demo.gif)

**STM32 feedforward + PID pitch control: 0.25 s rise, 1.1 s settling, +/-0.1 deg hold. I found and fixed a stick-slip friction problem that cut settling time 10x.**

Full video with the live angle plot:

https://github.com/user-attachments/assets/a4d7cdd9-4f6b-40e5-ba1a-e1c17059e70d

## Why I built this

I've always been curious about how a flight controller keeps a drone level, so I decided to build my own controller and a rig to test it on. The idea sounds simple when you write it down: read a sensor, run a PID loop, and adjust the motor. I wanted to find out what that actually looks like on real hardware, where there's noise, lag and friction to deal with.

The rig is a single arm on a pivot with a motor and prop on one end, clamped to my desk. A magnetic encoder on the pivot measures the real angle the whole time, so I can see exactly how well the controller is doing and log every run.

## The rig

| Part | What I used |
|---|---|
| Microcontroller | STM32F411 Black Pill |
| Sensor | AS5600 magnetic encoder on the pivot (I2C) |
| Motor and prop | GEPRC 1404 motor, Gemfan 3018 prop |
| ESC | SoloGood 20 A BLHeli_S (PWM) |
| Power | 12 V supply with an inline fuse |
| Frame | Designed in Fusion 360, printed in PETG, 608 bearings on the pivot |
| Firmware | C, STM32CubeIDE (HAL) |
| PC tools | Python: live plot, CSV logging, live gain tuning over USB |

The firmware is written in C in STM32CubeIDE. I wrote drivers for the ESC (PWM), the encoder (I2C) and USB serial, and the controller sits on top of those. On the laptop side, a Python script plots the angle live, saves every run to a CSV, and lets me type commands to change the throttle, setpoint or gains while the rig is running.

## How it holds an angle

Every 10 ms, the STM32 reads the angle, compares it to the angle I asked for, and sets the throttle:

```
throttle = 1370 us + PID(setpoint - angle)
```

The 1370 us is roughly the throttle where the arm hovers on its own. I found it by slowly stepping the throttle up with the prop on. That number does most of the work of holding the arm up, so the PID only has to make small corrections around it.

Two details ended up mattering a lot. The first is that the D term uses the measured angle instead of the error. If it used the error, every time I changed the setpoint the error would jump, and D would spike the throttle. The second is that the I term is clamped to +/-100 us and resets every time the controller turns on. Without that, I kept building up while the arm was resting on its stop, and then it slammed the arm into the top as soon as it lifted off.

## Tuning it

I tuned one term at a time and logged every test in [docs/tuning_log.md](docs/tuning_log.md).

I started with P. At Kp = 3 the arm was slow and sat about 7 deg below the target. At Kp = 4 it was faster, but after a push it overshot by almost 30 deg and swung back and forth 3 times. That was already close to the top stop, so I didn't push P any higher.

Next was D, and every increase cut the overshoot. Going from Kd = 0 to Kd = 0.5 brought it down from 29.6 deg to 0.8 deg, so now the arm comes back and just stops.

Last was I. There was still a steady offset of a few degrees, because 1370 us wasn't exactly the real hover throttle. Ki = 0.5 got rid of it. I also tried Ki = 1.0, but it doubled the overshoot without improving anything, so I stayed at 0.5.

The final gains are **Kp = 4, Ki = 0.5 and Kd = 0.5.**

## The friction bug

The push tests looked great, but when I ran proper step tests (0 to 10 deg and back), the arm moved like a staircase. It would stick, jump a few degrees, and stick again, and sometimes it sat 3 deg short of the target for 10 seconds.

That's stick-slip friction. The arm stays stuck while the I term slowly winds up, then it breaks free and jumps. It also explained why my hover throttle kept changing from one run to the next. The cause turned out to be the split collars on the pivot rubbing against the yoke. Once I adjusted them so they didn't touch, the exact same gains behaved completely differently:

![Step response before and after the friction fix](docs/step_response.png)

| | Before fix | After fix |
|---|---|---|
| Step up, 10-90% rise | 11.1 s (got stuck) | 0.25 s |
| Step up, settling (within 1 deg) | 11.3 s | 1.1 s |
| Step up, error at the end | 2.3 deg | 0.4 deg |
| Step down, settling | never (2.8 deg off after 8 s) | 0.6 s |
| Step down, overshoot | - | 1.4 deg |
| Holding still | - | +/-0.1 deg |

The big push tests hid the problem because they were strong enough to break straight through the friction. It only showed up during small, slow corrections, which is exactly what a step test is good at catching. The raw data for both runs is in [data/](data/).

## Safety

A spinning prop on a desk can hurt someone, so I added a few layers of protection before the prop ever went on. Pressing `k` in the terminal or space in the plot window kills the motor instantly. If the encoder fails to read 3 times in a row (30 ms), the controller shuts off. If the laptop stops sending data for 1 s, whether from a crash, a closed window or a pulled cable, the controller also shuts off. On top of that, the throttle is capped at 1550 us inside the ESC driver, so nothing can command more than that.

## Running it

1. Flash the code in `firmware/` using STM32CubeIDE.
2. Run `python3 tools/live_plot.py`.
3. Type commands into the terminal:

| Command | What it does |
|---|---|
| `t1370` | Sets a manual throttle in us (turns the PID off) |
| `s10` | Sets the target angle in degrees (limited to +/-20) |
| `a` | Turns the PID on |
| `p4`, `i0.5`, `d0.5` | Changes the gains live |
| `k` or space | Kills the motor |

To fly it, send `k`, plug in the 12 V supply, and wait for the ESC beeps. Then send `t1370`, `s0` and `a`.
