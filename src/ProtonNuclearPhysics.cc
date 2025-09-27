//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
/// \file ProtonNuclearPhysics.cc
/// \brief Implementation of the ProtonNuclearPhysics class
//
//

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "ProtonNuclearPhysics.hh"

#include "G4ParticleDefinition.hh"
#include "G4ProcessManager.hh"

// Processes

//#include "G4PhotoNuclearProcess.hh"
#include "G4CascadeInterface.hh"
#include "G4ChipsProtonInelasticXS.hh"
#include "G4BGGNucleonElasticXS_MOD.hh"
#include "G4SystemOfUnits.hh"

/*AYAN*/
#include "G4ChargeExchange.hh"
#include "G4ChargeExchangeProcess.hh" 
//
#include "G4HadronElasticProcess.hh"
#include "G4HadronInelasticProcess.hh"
#include "G4HadronElastic.hh"
#include "G4BinaryCascade.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

ProtonNuclearPhysics::ProtonNuclearPhysics(const G4String& name)
:  G4VPhysicsConstructor(name)
{ }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

ProtonNuclearPhysics::~ProtonNuclearPhysics()
{ }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void ProtonNuclearPhysics::ConstructProcess()
{
std::cout << "Inside ConstructProcess" << std::endl;
G4ProcessManager *pManager = 0;
  
  pManager = G4Proton::Proton()->GetProcessManager();
  /*
      G4ProcessVector* processList = pManager->GetProcessList();
    for (G4int i = 0; i < processList->size(); ++i) {
        if ((*processList)[i]->GetProcessName() == "protonInelastic") {
            pManager->RemoveProcess((*processList)[i]);
            G4cout << "Removed default protonInelastic process" << G4endl;
            break;
        }
    }
  */
	G4HadronInelasticProcess* Inelastic_process=new G4HadronInelasticProcess("protonInelastic",G4Proton::Proton());
	auto* inelasticXS = new G4ChipsProtonInelasticXS();
   /*
   Inelastic_process->AddDataSet(inelasticXS);
	G4BinaryCascade* model_bic=new G4BinaryCascade();
	model_bic->SetMinEnergy(0.0*CLHEP::MeV);
	model_bic->SetMaxEnergy(10.0*CLHEP::TeV);
	Inelastic_process->RegisterMe(model_bic);
	pManager->AddDiscreteProcess(Inelastic_process);
*/
	G4ChargeExchange* model_CE = new G4ChargeExchange();
           G4ChargeExchangeProcess* theChargeExchangeProcess = new G4ChargeExchangeProcess();

           model_CE->SetMinEnergy(0.0*CLHEP::MeV);
	   model_CE->SetMaxEnergy(100.0*CLHEP::TeV);
           //model_CE->SetRecoilKinEnergyLimit(0.0*CLHEP::keV);  
            model_CE->SetLowestEnergyLimit(1.881*CLHEP::MeV);

	   //theChargeExchangeProcess->AddDataSet(theNuclNuclData);//25/08/2020 SaG4n SSE
	   theChargeExchangeProcess->RegisterMe(model_CE);
           pManager->AddDiscreteProcess(theChargeExchangeProcess);
/*
 auto elasticProcess = new G4HadronElasticProcess();
    auto elasticModel = new G4HadronElastic();
    auto model_xs = new G4BGGNucleonElasticXS_MOD(G4Proton::Proton());
    model_xs->SetMinKinEnergy(0.0*CLHEP::MeV);
    model_xs->SetMaxKinEnergy(100.0*CLHEP::TeV);
    elasticProcess->RegisterMe(elasticModel);
    elasticProcess->AddDataSet(model_xs);
    pManager->AddDiscreteProcess(elasticProcess);
/*
auto model_charge_exchange= new G4ChargeExchange(G4Proton::Proton());
model_charge_exchange->SetMinEnergy(0.0*CLHEP::MeV);
model_charge_exchange->SetMaxEnergy(100.0*CLHEP::TeV);
model_charge_exchange->SetRecoilKinEnergyLimit(0.0*CLHEP::keV);  
model_charge_exchange->SetLowestEnergyLimit(1.881*CLHEP::MeV);
Inelastic_process->RegisterMe(model_charge_exchange);
pManager->AddDiscreteProcess(Inelastic_process);
*/
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
