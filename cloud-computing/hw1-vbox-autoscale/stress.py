import psutil
import time
import os
import matplotlib.pyplot as plt
from multiprocessing import Process

WARM_UP_TIME = 2
TIME_LIMIT = 20
WAITING_TIME = 5
STRESS_PERIOD = 10
N_CPU = 2 # replace this with your CPU count

def f_stress():
    print("f_stress started")
    os.system("stress -c {} -t {}".format(N_CPU, STRESS_PERIOD))
    print("f_stress finished")

cpus=[]
for t in range(WARM_UP_TIME):
    print("[warm-up] current time: ", t)
    time.sleep(1)

p=None
for t in range(TIME_LIMIT):
    print("current time: ", t)
    if t == WAITING_TIME:
        p = Process(target=f_stress)
        p.start()
    curr_cpu = psutil.cpu_percent()
    cpus.append(curr_cpu)
    time.sleep(1)

if p is not None:
    p.join()
    
#print(cpus)
plt.plot(cpus)
plt.xlabel("time (second)")
plt.ylabel("CPU usage (percent)")
plt.title("CPU usage history")
plt.savefig("cpu_usage_history.png")
