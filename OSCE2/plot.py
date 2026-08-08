import matplotlib.pyplot as plt
import pandas as pd
cols = ['Algorithm', 'Throughput', 'Utilization', 'AvgTurnaround', 'AvgResponse', 'AvgWaiting']
df = pd.read_csv('result.txt', sep=' ', names=cols)
plt.style.use('ggplot')
fig, axes = plt.subplots(2, 2, figsize=(12, 10))
df.plot(kind='bar', x='Algorithm', y='AvgTurnaround', ax=axes[0,0], color='skyblue')
axes[0,0].set_title('Average Turnaround Time')
df.plot(kind='bar', x='Algorithm', y='AvgWaiting', ax=axes[0,1], color='salmon')
axes[0,1].set_title('Average Waiting Time')
df.plot(kind='bar', x='Algorithm', y='Throughput', ax=axes[1,0], color='lightgreen')
axes[1,0].set_title('Job Throughput')
df.plot(kind='bar', x='Algorithm', y='AvgResponse', ax=axes[1,1], color='orchid')
axes[1,1].set_title('Average Response Time')
plt.tight_layout()
plt.savefig('comparison.png')
plt.show()