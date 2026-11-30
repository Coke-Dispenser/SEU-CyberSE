import matplotlib.pyplot as plt
import numpy as np


frame_sizes = [4, 6, 8, 10, 12, 14, 16, 32, 64, 128, 256]

x_indices = np.arange(len(frame_sizes))

algorithms = ['LRU-Counter', 'LRU-Stack', 'LRU-ARB', 'LRU-SecondChance']


all_data = {
    'emacs.gz': {
        'LRU-Counter': [1.14970034, 0.51202015, 0.33020010, 0.25732008, 0.20281006, 0.14741004, 0.12612004, 0.02783001, 0.01011000, 0.00474000, 0.00315000],
        'LRU-Stack':   [1.14970034, 0.51202015, 0.33020010, 0.25732008, 0.20281006, 0.14741004, 0.12612004, 0.02783001, 0.01011000, 0.00474000, 0.00315000],
        'LRU-ARB':     [1.15047035, 0.95781029, 0.92560028, 0.92121028, 0.91993028, 0.91924028, 0.91655027, 0.90277027, 0.90277027, 0.49853015, 0.01210000],
        'LRU-SecondChance': [1.73721052, 0.58621018, 0.39464012, 0.29641009, 0.23374007, 0.15785005, 0.13839004, 0.03236001, 0.01083000, 0.00496000, 0.00321000]
    },
    'emacs.sm.gz': {
        'LRU-Counter': [0.83035000, 0.58415000, 0.37690000, 0.32495000, 0.28545000, 0.26070000, 0.23225000, 0.05440000, 0.01965000, 0.01150000, 0.00920000],
        'LRU-Stack':   [0.83035000, 0.58415000, 0.37690000, 0.32495000, 0.28545000, 0.26070000, 0.23225000, 0.05440000, 0.01965000, 0.01150000, 0.00920000],
        'LRU-ARB':     [0.85520000, 0.75130000, 0.72410000, 0.71385000, 0.66885000, 0.65605000, 0.61845000, 0.41360000, 0.11410000, 0.05045000, 0.00920000],
        'LRU-SecondChance': [0.88550000, 0.68100000, 0.41320000, 0.35130000, 0.30510000, 0.27150000, 0.24950000, 0.06570000, 0.02110000, 0.01220000, 0.00920000]
    },
    'gpp.gz': {
        'LRU-Counter': [1.72144458, 1.00119167, 0.68166242, 0.43622690, 0.19326117, 0.11484530, 0.08489908, 0.02161067, 0.01944961, 0.01944961, 0.01944961],
        'LRU-Stack':   [1.72144458, 1.00119167, 0.68166242, 0.43622690, 0.19326117, 0.11484530, 0.08489908, 0.02161067, 0.01944961, 0.01944961, 0.01944961],
        'LRU-ARB':     [1.74922973, 1.28247967, 0.74278975, 0.58441438, 0.57885735, 0.70574288, 0.70481671, 0.34885803, 0.01944961, 0.01944961, 0.01944961],
        'LRU-SecondChance': [1.84061201, 1.17839920, 0.83756800, 0.54613262, 0.23493890, 0.13429890, 0.09199973, 0.02500664, 0.01944961, 0.01944961, 0.01944961]
    },
    'latex.gz': {
        'LRU-Counter': [2.16673956, 1.55887466, 0.92058806, 0.32045976, 0.06652264, 0.03424707, 0.02203642, 0.00320530, 0.00047698, 0.00038476, 0.00038476],
        'LRU-Stack':   [2.16673956, 1.55887466, 0.92058806, 0.32045976, 0.06652264, 0.03424707, 0.02203642, 0.00320530, 0.00047698, 0.00038476, 0.00038476],
        'LRU-ARB':     [2.12841909, 1.55015867, 1.02469026, 1.00702933, 1.00694983, 1.00675586, 1.00673360, 0.56753793, 0.18654321, 0.00038476, 0.00038476],
        'LRU-SecondChance': [2.25956916, 1.61117379, 1.03528555, 0.54075081, 0.09560562, 0.04726541, 0.03214519, 0.00363140, 0.00052786, 0.00038476, 0.00038476]
    },
    'stars.gz': {
        'LRU-Counter': [6.20988771, 4.76014468, 3.39381956, 2.95728865, 2.33815758, 1.96099334, 1.43149537, 0.19781571, 0.00155037, 0.00139945, 0.00139945],
        'LRU-Stack':   [6.20988771, 4.76014468, 3.39381956, 2.95728865, 2.33815758, 1.96099334, 1.43149537, 0.19781571, 0.00155037, 0.00139945, 0.00139945],
        'LRU-ARB':     [6.16481734, 4.53984180, 3.79557012, 3.79290843, 3.79271233, 3.79056231, 3.79032906, 2.77113499, 0.83266997, 0.00139945, 0.00139945],
        'LRU-SecondChance': [6.02347336, 4.67470991, 3.77596417, 3.42062854, 2.83638755, 2.75266780, 1.80723272, 0.20964240, 0.00153665, 0.00139945, 0.00139945]
    },
    'top.gz': {
        'LRU-Counter': [2.77285707, 2.20873123, 1.64013844, 0.87189710, 0.63458783, 0.50801790, 0.41187559, 0.06814441, 0.00603693, 0.00263532, 0.00263532],
        'LRU-Stack':   [2.77285707, 2.20873123, 1.64013844, 0.87189710, 0.63458783, 0.50801790, 0.41187559, 0.06814441, 0.00603693, 0.00263532, 0.00263532],
        'LRU-ARB':     [2.82477840, 2.19407813, 1.93800391, 1.93331267, 1.93250900, 1.93011665, 1.92798597, 1.19374208, 0.40393227, 0.05883670, 0.00263532],
        'LRU-SecondChance': [2.76003560, 2.28265091, 1.84597344, 1.00383111, 0.77158688, 0.61752369, 0.51768073, 0.10974876, 0.00676585, 0.00267270, 0.00263532]
    }
}

fig1, axes = plt.subplots(nrows=2, ncols=3, figsize=(18, 10))
fig1.suptitle('Page Fault Rate vs Frame Size (Hybrid Spacing Scale)', fontsize=18, fontweight='bold')
axes = axes.flatten()

styles = {
    'LRU-Counter': {'color': '#1f77b4', 'marker': 'o', 'linestyle': '-', 'linewidth': 2.5, 'alpha': 0.8},
    'LRU-Stack':   {'color': '#ff7f0e', 'marker': 'x', 'linestyle': ':', 'linewidth': 2.5, 'alpha': 0.9},
    'LRU-ARB':     {'color': '#2ca02c', 'marker': 's', 'linestyle': '--', 'linewidth': 2.0},
    'LRU-SecondChance': {'color': '#d62728', 'marker': '^', 'linestyle': '-', 'linewidth': 2.0}
}

for idx, (filename, file_data) in enumerate(all_data.items()):
    ax = axes[idx]
    
    for algo in algorithms:
        st = styles[algo]
        ax.plot(x_indices, file_data[algo], label=algo, 
                color=st['color'], marker=st['marker'], 
                linestyle=st['linestyle'], linewidth=st['linewidth'], alpha=st.get('alpha', 1.0))
        
    ax.set_title(f'Trace File: {filename}', fontsize=13, fontweight='bold')
    ax.set_xlabel('Frame Size', fontsize=10)
    ax.set_ylabel('Page Fault Rate (%)', fontsize=10)
    

    ax.set_xticks(x_indices)
    ax.set_xticklabels([str(x) for x in frame_sizes])
    
    ax.grid(True, which="both", ls="--", alpha=0.5)
    ax.legend(fontsize=9, loc='upper right')

plt.tight_layout(rect=[0, 0.03, 1, 0.95])

fig2, table_axes = plt.subplots(nrows=3, ncols=2, figsize=(16, 12))
fig2.suptitle('Formatted Data Tables for Experimental Report', fontsize=16, fontweight='bold')
table_axes = table_axes.flatten()

for idx, (filename, file_data) in enumerate(all_data.items()):
    ax_table = table_axes[idx]
    ax_table.axis('off') 
    ax_table.set_title(f'Table: {filename} Summary', fontsize=12, fontweight='bold', pad=10)
    
    cell_text = []
    for f_size_idx in range(len(frame_sizes)):
        row = [str(frame_sizes[f_size_idx])]
        for algo in algorithms:
            val = file_data[algo][f_size_idx]
            row.append(f"{val:.5f}")
        cell_text.append(row)
        
    col_labels = ['Frame'] + algorithms
    
    tab = ax_table.table(cellText=cell_text, colLabels=col_labels, loc='center', cellLoc='center')
    tab.auto_set_font_size(False)
    tab.set_fontsize(9)       
    tab.scale(1.0, 1.3) 
    
    for k, cell in tab.get_celld().items():
        if k[0] == 0:
            cell.set_text_props(weight='bold', color='white')
            cell.set_facecolor('#404040')

plt.tight_layout(rect=[0, 0.03, 1, 0.94])

plt.show()