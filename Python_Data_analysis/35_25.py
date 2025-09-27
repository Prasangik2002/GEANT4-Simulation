import matplotlib.pyplot as plt
import numpy as np

##Constants#######
delta_theta_deg = 2
delta_theta_rad = np.deg2rad(delta_theta_deg)
angle_bin = 0
N_events = 1e9
#################
energies = [25, 35] 
models = ['G4AllHP+G4CE', 'G4QGSP_BERT+G4CE', 'G4FTFP_BERT+G4CE', 'G4QGSP_BIC+G4CE']
colors = ['blue', 'red', 'green', 'purple']
linestyles = ['-', '--', '-.', ':']  # Different linestyles for models
##################
##Scaling factors####
scaling_factors = {
    35: {
        'G4AllHP+G4CE': 3.4e-2,
        'G4QGSP_BERT+G4CE': 1e-1,
        'G4FTFP_BERT+G4CE': 0.8e-1,
        'G4QGSP_BIC+G4CE': 1.3e-1,
    },
    25: {
        'G4AllHP+G4CE': 2.2e-2,
        'G4QGSP_BERT+G4CE': 0.5e-1,
        'G4FTFP_BERT+G4CE': 0.4e-1,
        'G4QGSP_BIC+G4CE': 0.85e-1,
    }
}
#########################
# Data files for each energy and model########
data_dict = {
    'G4AllHP+G4CE': {
        35: np.loadtxt('Surface_current_35_180_most_AllHP_Be.txt'),
        25: np.loadtxt('Surface_current_25_180_most_AllHP_Be.txt'),
    },
    'G4QGSP_BERT+G4CE': {
        35: np.loadtxt('Surface_current_35_180_most_QGSP_BERT_Be_Air.txt'),
        25: np.loadtxt('Surface_current_25_180_most_QGSP_BERT_Be_Air.txt'),
    },
    'G4FTFP_BERT+G4CE': {
        35: np.loadtxt('Surface_current_35_180_most_FTFP_BERT_Be.txt'),
        25: np.loadtxt('Surface_current_25_180_most_FTFP_BERT_Be.txt'),
    },
    'G4QGSP_BIC+G4CE': {
        35: np.loadtxt('Surface_current_35_180_most_QGSP_BIC_Be_Air.txt'),
        25: np.loadtxt('Surface_current_25_180_most_QGSP_BIC_Be_Air.txt'),
    },
}
#############################
fig, axs = plt.subplots(1, 2, figsize=(20, 8), sharey=True)
for i, energy in enumerate(energies):
    ax = axs[i]
    # Plot all models
    for j, model in enumerate(models):
        data = data_dict[model][energy]
        energy_col = data[:, 0]
        angle_col = data[:, 1].astype(int)
        sc_col = data[:, 2]
        mask = angle_col == angle_bin
        theta_low = angle_bin * delta_theta_rad
        theta_high = theta_low + delta_theta_rad
        delta_omega = 2 * np.pi * (np.cos(theta_low) - np.cos(theta_high))
        sc_bin = sc_col[mask]
        energy_bin = energy_col[mask]

        scale = scaling_factors[energy][model]
        sc_normalized = sc_bin / delta_omega * scale
        ax.plot(energy_bin, sc_normalized,
                color=colors[j], linestyle=linestyles[j], linewidth=3.5,
                label=f'{model} × {scale:g}')
    # Experimental data
    exp_file = f'experimental_data_{energy}.csv'
    exp_data = np.loadtxt(exp_file, delimiter=',')
    ax.errorbar(exp_data[:, 0], exp_data[:, 1], fmt='o',
                markersize=8, markerfacecolor='none', markeredgecolor='black',
                linestyle='none', linewidth=2, label='Experiment')
    ax.set_yscale('log')
    if energy == 25:
        ax.set_xlim(0, 40)
    else:
        ax.set_xlim(0, 55) 
    ax.grid(True, which='both', linestyle='--', linewidth=1.0)
    ax.grid(True, which='both', linestyle='--', linewidth=1.0)
    ax.set_xlabel(r'$E_n$ (MeV)', fontsize=22)
    if i == 0:
        ax.set_ylabel(r'Neutron flux (n MeV$^{-1}$ sr$^{-1}$)', fontsize=20)
    ax.tick_params(axis='both', which='major', labelsize=18, pad=8)
    #ax.set_title(rf'$E_p = {energy}$ MeV', fontsize=24)
    ax.legend(fontsize=12, loc='upper right', frameon=False)
    # Add subfigure labels (a), (b)
    label = "(a)" if energy == 25 else "(b)"
    ax.text(0.05, 0.93, rf'{label} $E_p = {energy}$ MeV',transform=ax.transAxes,fontsize=22,va='top', ha='left')
plt.tight_layout()
plt.show()



