import matplotlib.pyplot as plt
from collections import deque
import matplotlib.animation as animation
import math
import serial
import threading
import sys
import time


PORT = '/dev/cu.usbmodem3377327732371'
BAUD = 115200
ser = None
try:
    ser = serial.Serial(PORT, BAUD, timeout=0.02)

    write_lock = threading.Lock()

    def send(data):
        with write_lock:                 # one thread writes at a time
            ser.write(data)

    def heartbeat():
        while True:
            send(b"h")                   # "I'm alive"
            time.sleep(0.3)              # 3 beats per 1 s timeout

    threading.Thread(target=heartbeat, daemon=True).start()

    def keyboard():
        while True:
            raw = sys.stdin.readline()
            if not raw:
                break
            cmd = raw.strip()
            if cmd:
                send((cmd + "\n").encode())
                print("sent:", repr(cmd.strip()))

    threading.Thread(target=keyboard, daemon=True).start()

    fig, ax = plt.subplots()

    def on_key(event):
        if event.key == " ":
            send(b"k\n")
            print("KILL sent")

    fig.canvas.mpl_connect("key_press_event", on_key)

    line = ax.plot([], [])[0]
    ax.set_ylim(-180, 180)
    ax.set_xlabel("time (s)")
    ax.set_ylabel("pitch (deg)")
    ax.grid(True)

    x_data = deque(maxlen=500)
    y_data = deque(maxlen=500)

    sp_data = deque(maxlen=500)
    sp_line = ax.plot([], [], "--")[0]

    latest = {"us": 1000, "sp": 0.0, "en": 0}

    def update(frame):
        try:
            while ser.in_waiting > 0:
                raw_text = ser.readline()
                try:
                    string = raw_text.decode('utf-8')
                    clean_string = string.strip()
                    clean_parts = clean_string.split(",")
                    if len(clean_parts) != 5: 
                        continue                      
                    t = int(clean_parts[0])            
                    angle = float(clean_parts[1])     
                    us = int(clean_parts[2])   
                    sp = float(clean_parts[3])
                    en = int(clean_parts[4])
                    latest.update(us=us, sp=sp, en=en)
                    ax.set_title(f"throttle: {latest['us']} us")
                    if angle == -999.0:
                        print("encoder read failed")
                        continue
                    x_data.append(t / 1000)           
                    y_data.append(angle)
                    sp_data.append(sp)
                except (ValueError, IndexError):
                    pass
        except OSError:
            print("the board has been disconnected")
            ani.pause()
            return line, sp_line
        mode = "AUTO" if latest["en"] else "MANUAL"
        ax.set_title(f"{mode}   throttle: {latest['us']} us   setpoint: {latest['sp']:.1f} deg")
        line.set_data(x_data, y_data)
        sp_line.set_data(x_data, sp_data)
        if x_data:
            ax.set_xlim(x_data[0], x_data[-1])
        return line, sp_line

    ani = animation.FuncAnimation(fig, update, interval=50) 

    plt.show()
except serial.SerialException:
    print("board is unplugged, check board")
finally:
    if ser is not None:
        ser.close()
