# Pitch PID tuning log

Rig: 1-DOF pitch, GEPRC 1404 + Gemfan 3018 (CW), 12 V brick
Hover feedforward: 1370 us, throttle cap: 1550 us, loop: 100 Hz (dt = 0.01 s)
Controller: throttle = 1370 us + PID(setpoint - angle), D on measurement, I clamped to +/-100 us
Date: 2026-11-29

Units: Kp in us/deg, Ki in us/(deg*s), Kd in us/(deg/s). Angles in deg, up = positive.

Tests:
- hold: hands off at setpoint 0 deg
- nudge: push the arm with a pen, let go, watch it come back
- step: change the setpoint (s10, s0)

Oscillates: no / decays (a few swings then stops) / yes (keeps swinging)

| # | Kp | Ki | Kd | Test | Offset (deg) | Overshoot (deg) | Settles in (s) | Oscillates | Throttle (us) | Notes |
|---|----|----|----|------|--------------|-----------------|----------------|------------|---------------|-------|
| 1 | 2 | 0 | 0 | hold + nudge | -8.5 | small | ~2 | no | 1387 | P only. Offset = 17 us / 2 us/deg |
| 2 | 3 | 0 | 0 | hold + nudge | -6.7 (hold), ~-4 after nudges | 0 | ~0.5-1 | no | 1390 | Pushed to ~-20, came back up but stopped short of the line every time |
| 3 | 3 | 0 | 0 | big nudge (to -32) | -7.4 | +11.7 | ~1.5 | decays (1 swing up, 1 down) | 1392 | Bigger push = overshoot. Needs D |
| 4 | 4 | 0 | 0 | big nudge (to -34) | -5.3 | +21.5 | ~2.3 | decays (2 swings each way) | - | Swings about once a second (period ~0.93 s) |
| 5 | 4 | 0 | 0 | big nudge (to -39) | -7.7 | +29.6 | ~2.8 | decays (3 swings each way) | - | Peaks 29.6 -> 17.2 -> 3.4. Got close to the top stop (~+32) so stopped raising P here |
| 6 | 4 | 0 | 0.1 | big nudge (to -36) | -3.1 | +17.0 | ~1.3 | decays (1 swing each way) | 1381 | D cut overshoot from 29.6 to 17 and settling from 2.8 s to 1.3 s |
| 7 | 4 | 0 | 0.2 | big nudge (to -34) | -8.5 | +8.8 | ~1.1 | barely (1 swing up, small dip) | 1404 | Overshoot halved again |
| 8 | 4 | 0 | 0.3 | big nudge (to -37) | -6.9 | +8.0 | ~0.9 | no | 1398 | No second swing |
| 9 | 4 | 0 | 0.3 | big nudge (to -42) | -9.0 | +11.3 | ~0.9 | no | 1404 | Harder push, same shape |
| 10 | 4 | 0 | 0.4 | big nudge (to -35) | -3.7 | +2.1 | ~0.8 | no | 1385 | Barely crosses the line |
| 11 | 4 | 0 | 0.4 | lifted up (to +27) | -8.4 | 3.3 below | ~0.8 | no | 1403 | Push from above, small dip, stops |
| 12 | 4 | 0 | 0.5 | big nudge (to -39) | -2.5 | +0.8 | ~0.8 | no | 1381 | Just touches the line and stops. Picked Kd = 0.5 |
| 13 | 4 | 0.5 | 0.5 | big nudge (to -40) | +0.3 before, +0.9 after | +6.0 | ~0.8 | no | 1379 | Offset gone. Overshoot back up a bit since I builds up during the push |
| 14 | 4 | 0.5 | 0.5 | big nudge (to -41) | +0.9 before, +1.7 after | +7.2 | ~0.85 | no | 1379 | Real hover at level is ~1379 us, so the 1370 feedforward was 9 us low |
| 15 | 4 | 1.0 | 0.5 | big nudge (to -43) | -2.3 before, +5.9 after | +14.4 | ~0.9 | no | 1367 | Overshoot doubled. Sat ~6 deg high for 2+ s while I unwound |
| 16 | 4 | 1.0 | 0.5 | big nudge (to -38) | 0 before, +2.8 after | +6.7 | ~0.8 | no | 1372 | Not better than Ki 0.5, went back to 0.5 |
| 17 | 4 | 0.5 | 0.5 | hold at s10 | +8.1 | - | - | no | 1419 | Sits ~2 deg short of 10 |
| 18 | 4 | 0.5 | 0.5 | at s0, lifted to +17 | -0.6 | none | ~0.5 | no | 1393 | Drops straight back, no dip |
| 19 | 4 | 0.5 | 0.5 | step 0 -> 10 | +6.7 for 10 s | - | 11.3 | no | ~1420 | Fast rise to 6.7, then stuck for 10 s before jumping to 9.5 (run_20261129_163618.csv) |
| 20 | 4 | 0.5 | 0.5 | step 10 -> 0 | still +2.8 after 8 s | - | never | no | ~1377 | Came down in jumps 9.0 -> 7.6 -> 5.4 -> 2.8 with flat parts in between = stick-slip |
| 21 | 4 | 0.5 | 0.5 | step 2 -> 10 (after fix) | +9.6 | +0.3 | 1.1 | no | 1397 | Rise 0.25 s, then sits on the target (run_20261129_164654.csv) |
| 22 | 4 | 0.5 | 0.5 | step 10 -> 0 (after fix) | +0.1 | 1.4 | 0.6 | no | 1393 | Rise 0.22 s, small dip, settles in 0.6 s |
| 23 | 4 | 0.5 | 0.5 | clean step 0 -> 10 | ~+9 (about 1 below) | ~0.2 | ~0.5 | no | 1397 | Rise ~0.25 s, tiny peak at 10.2, dips to ~8.2, then creeps back up to ~9 |
| 24 | 4 | 0.5 | 0.5 | clean step 10 -> 0 | ~0 | ~1.8 | ~0.6 | no | 1393 | Rise ~0.2 s, dips to -1.8, back on the line in ~0.6 s |

## Friction problem

Rows 19-20: the step response showed stick-slip. The arm would sit still while I slowly built up, then jump a few degrees, then stick again. Hover throttle at 0 deg also changed between runs (1379 to 1398 us), which made sense once I knew it was friction.

Cause: the split collars were rubbing on the yoke. Adjusted them so they don't touch it anymore.

Before vs after (same gains, numbers from the CSVs, settling = within 1 deg):

| | Before fix | After fix |
|---|---|---|
| Step up, 10-90% rise | 11.1 s (got stuck) | 0.25 s |
| Step up, settling | 11.3 s | 1.1 s |
| Step up, error at the end | 2.3 deg | 0.4 deg |
| Step down, settling | never (still 2.8 deg off after 8 s) | 0.6 s |
| Step down, overshoot | - | 1.4 deg |
| Holding still, noise | - | +/-0.1 deg (std 0.07 deg) |

## Final gains

| Kp | Ki | Kd |
|----|----|----|
| 4 | 0.5 | 0.5 |

- Kp = 4: Kp 3 was too slow, Kp 4 swung 3 times with no D. Stopped there because the overshoot got near the top stop.
- Kd = 0.5: overshoot went 29.6 -> 17.0 -> 8.8 -> 8 -> 2.1 -> 0.8 deg as Kd went 0 -> 0.5.
- Ki = 0.5: got rid of the -2.5 to -9 deg offset. Ki 1.0 doubled the overshoot and didn't fix the offset any better.
