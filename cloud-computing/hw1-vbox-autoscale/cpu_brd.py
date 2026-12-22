import psutil
import time

LOGFILE = "/media/sf_clc_share/cpu_usage.txt"

while True:
    cpu = psutil.cpu_percent(interval=1)
    with open(LOGFILE, "w") as f:
        f.write(f"{cpu:.2f}")
    print(f"[agent] cpu={cpu:.2f}")
