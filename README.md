# GEANT4-Simulation
GEANT4-based simulation of 9Be(p,n)9B Charge Exchange Reaction with data analysis in python.
# Overview
This repository documents my research internship project at VECC Kolkata, where I simulated the **9Be(p,n)9B charge-exchange reaction** using GEANT4.11.3. The project involved benchmarking physics models, optimization of simulation using multithreading and analyzing post processed results using Python.

# Methods & Tools
**GEANT4.11.3 (C++ framework)** for reaction simulation.
Implemented Physics Lists: 'QGSP_BIC_ALLHP' , 'QGSP_BERT_HP', 'QGSP_BIC_HP', 'FTFP_BERT_HP' with G4ChargeExchange(cross-sections taken from ENDFB/VII library).
Custom classes: 'PrimaryActionGenerator', 'ConstructSDAndField', 'PhysicsList'.
**Multithreading** for improved compuattional efficiency.
Data analysis with **Python (Numpy, Matplotlib)**.

# Current Status
The core simulation framework is completed. Analysis and visualization modules are under development and will be updated here.
