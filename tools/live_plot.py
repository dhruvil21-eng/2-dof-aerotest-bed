import matplotlib.pyplot as plt
from collections import deque
import matplotlib.animation as animation
import math
import serial

PORT = '/dev/cu.usbmodem3377327732371'
BAUD = 115200
ser = None
try:
    ser = serial.Serial(PORT, BAUD, timeout=0.02)

    fig, ax = plt.subplots()
    line = ax.plot([], [])[0]
    ax.set_ylim(-180, 180)
    ax.set_xlabel("time (s)")
    ax.set_ylabel("pitch (deg)")
    ax.grid(True)

    x_data = deque(maxlen=500)
    y_data = deque(maxlen=500)

    def update(frame):
        try:
            while ser.in_waiting > 0:
                raw_text = ser.readline()
                try:
                    string = raw_text.decode('utf-8')
                    clean_string = string.strip()
                    clean_parts = clean_string.split(",")
                    if len(clean_parts) != 3: 
                        continue                      
                    t = int(clean_parts[0])            
                    angle = float(clean_parts[1])  
                    print(f"{angle:.2f}")    
                    us = int(clean_parts[2])          
                    if angle == -999.0:
                        print("encoder read failed")
                        continue
                    x_data.append(t / 1000)           
                    y_data.append(angle)
                except (ValueError, IndexError):
                    pass
        except OSError:
            print("the board has been disconnected")
            ani.pause()
            return line,
        line.set_data(x_data, y_data)
        if x_data:
            ax.set_xlim(x_data[0], x_data[-1])
        return line,

    ani = animation.FuncAnimation(fig, update, interval=50) 

    plt.show()
except serial.SerialException:
    print("board is unplugged, check board")
finally:
    if ser is not None:
        ser.close()
