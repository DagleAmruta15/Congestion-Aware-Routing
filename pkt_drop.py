import matplotlib.pyplot as plt
filename = "data2.txt"
with open(filename, "r") as file:
    lines = file.readlines()
data1 = list(map(float, lines[0].split()))
data2 = list(map(float, lines[1].split()))
data3 = list(map(float, lines[2].split()))
n = len(data1)
x = list(range(1, n + 1))
plt.plot(
    x,
    data1,
    color='red',
    marker='o',
    linestyle='-',
    linewidth=2,
    label='Static'
)
plt.plot(
    x,
    data2,
    color='blue',
    marker='o',
    linestyle='-',
    linewidth=2,
    label='Dynamic'
)
plt.plot(
    x,
    data3,
    color='green',
    marker='o',
    linestyle='-',
    linewidth=2,
    label='Spike'
)
plt.xlabel("Flow Number")
plt.ylabel("packets dropped")
plt.title("Flow vs packets dropped")
plt.legend()
plt.grid(True)
plt.show()