import serial
import time
import matplotlib.pyplot as plt

# ====== CẤU HÌNH SERIAL ======
arduino_port = "COM4"   # Thay COM3 bằng cổng Arduino của bạn (Linux: "/dev/ttyUSB0")
baud_rate = 9600

ser = serial.Serial(arduino_port,baud_rate,timeout=1)
time.sleep(2)  # chờ Arduino reset

# ====== BIẾN LƯU DỮ LIỆU ======
temps = []
setpoints = []
times = []
start_time = time.time()

setpoint = 60.0  # từ Arduino code

plt.ion()
fig, ax = plt.subplots()
line1, = ax.plot([], [], label="Nhiệt độ đo")
line2, = ax.plot([], [], label="Setpoint", linestyle="--")

ax.set_xlabel("Thời gian (s)")
ax.set_ylabel("Nhiệt độ (°C)")
ax.legend()
ax.grid(True)

try:
    while True:
        if ser.in_waiting > 0:
            line = ser.readline().decode("utf-8").strip()
            parts = line.split("\t")
            if len(parts) == 3:
                try:
                    output = float(parts[0])
                    thoigian = float(parts[1])
                    temp = float(parts[2])

                    t = time.time() - start_time
                    temps.append(temp)
                    setpoints.append(setpoint)
                    times.append(t)

                    # update plot
                    line1.set_xdata(times)
                    line1.set_ydata(temps)
                    line2.set_xdata(times)
                    line2.set_ydata(setpoints)

                    ax.relim()
                    ax.autoscale_view()
                    plt.draw()
                    plt.pause(0.01)

                    print(f"T={t:.1f}s, Nhiet do={temp:.2f}°C, Setpoint={setpoint}°C, Output={output}")

                except ValueError:
                    pass

except KeyboardInterrupt:
    print("Dừng chương trình.")
    ser.close()
