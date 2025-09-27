import numpy as np
import matplotlib.pyplot as plt
from collections import defaultdict
delta_theta_deg = 2
delta_theta_rad = np.deg2rad(delta_theta_deg)
N_events = 1e9
energies = [25, 35]
models = ['QGSP_BIC_AllHP', 'QGSP_BERT', 'FTFP_BERT', 'QGSP_BIC']
colors = ['blue', 'red', 'green', 'purple']
linestyles = ['-', '--', '-.', ':']
#Labels############
model_labels = {
    'QGSP_BIC_AllHP': 'G4AllHP+G4CE',
    'QGSP_BERT': 'G4QGSP_BERT+G4CE',
    'FTFP_BERT': 'G4FTFP_BERT+G4CE',
    'QGSP_BIC': 'G4QGSP_BIC+G4CE'
}
######################
# Data files for each energy and model########
data_files = {
    35: {
        'QGSP_BIC_AllHP': 'Surface_current_35_180_most_AllHP_Be.txt',
        'QGSP_BERT': 'Surface_current_35_180_most_QGSP_BERT_Be_Air.txt',
        'FTFP_BERT': 'Surface_current_35_180_most_FTFP_BERT_Be.txt',
        'QGSP_BIC': 'Surface_current_35_180_most_QGSP_BIC_Be_Air.txt',
    },
    25: {
        'QGSP_BIC_AllHP': 'Surface_current_25_180_most_AllHP_Be.txt',
        'QGSP_BERT': 'Surface_current_25_180_most_QGSP_BERT_Be_Air.txt',
        'FTFP_BERT': 'Surface_current_25_180_most_FTFP_BERT_Be.txt',
        'QGSP_BIC': 'Surface_current_25_180_most_QGSP_BIC_Be_Air.txt',
    }
}
#######################################################
# Function to process simulation data
def process_all_sim_data(data):
    from collections import defaultdict
    angle = data[:, 1].astype(int)
    sc = data[:, 2]
    angle_sc_sum = defaultdict(float)
    for a, s in zip(angle, sc):
        angle_sc_sum[a] += s
    theta_deg = np.array([2 * a + 1 for a in angle_sc_sum])
    theta_rad = np.deg2rad(theta_deg)
    sc_normalized = []
    for a, t_rad in zip(angle_sc_sum, theta_rad):
        sc_bin = angle_sc_sum[a]
        theta1 = t_rad - delta_theta_rad / 2
        theta2 = t_rad + delta_theta_rad / 2
        delta_omega = 2 * np.pi * (np.cos(theta1) - np.cos(theta2))
        sc_norm = sc_bin / delta_omega
        sc_normalized.append(sc_norm)
    return theta_deg, np.array(sc_normalized)
# Plotting
fig, axs = plt.subplots(2, 1, figsize=(12, 14), sharex=True, sharey=True)
scaling_factor = 1.3  # scale down FTFP_BERT
for i, energy in enumerate(energies):
    ax = axs[i]
    for idx_model, model in enumerate(models):
        filename = data_files[energy][model]
        data = np.loadtxt(filename)
        theta_deg, sc_norm = process_all_sim_data(data)
        if model == 'FTFP_BERT':
            sc_norm = sc_norm * scaling_factor
            label = f'{model_labels[model]} (×{scaling_factor})'
        else:
            label = model_labels[model]

        ax.plot(theta_deg, sc_norm,
                color=colors[idx_model], linestyle=linestyles[idx_model],
                linewidth=3.5, label=label)
    ax.set_yscale('log')
    ax.set_xlim(0, 180)
    ax.set_xlabel(r'$\theta$ (degrees)', fontsize=18)
    ax.set_ylabel('Yield (normalized)', fontsize=18)
    ax.grid(True)
    ax.legend(fontsize=12, loc="upper right")
    #ax.set_title(rf'$E_p = {energy}\ \mathrm{{MeV}}$', fontsize=20, weight='bold', pad=15)
    ax.tick_params(axis='both', which='major', labelsize=14, pad=6)
    label = "(a)" if energy == 25 else "(b)"
    ax.text(0.05, 0.93, rf'{label} $E_p = {energy}$ MeV',transform=ax.transAxes,fontsize=22,va='top', ha='left')
# Adjust spacing between subplots and top margin
plt.subplots_adjust(hspace=0.0, top=0.92, bottom=0.08)
plt.show()
