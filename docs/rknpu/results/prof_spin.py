import time
t=time.time()
def a():
    s=0
    for i in range(3_000_000): s+=i*i
    return s
while time.time()-t < 3: a()
