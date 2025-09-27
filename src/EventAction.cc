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
/// \file EventAction.cc
/// \brief Implementation of the EventAction class
//
//

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "EventAction.hh"

#include "Run.hh"
#include "HistoManager.hh"

#include "G4Event.hh"
#include "G4RunManager.hh"
#include "G4UnitsTable.hh"
#include "G4AnalysisManager.hh"
#include "G4THitsMap.hh" // AYAN
#include "G4SDManager.hh" // AYAN
#include "G4SystemOfUnits.hh"


//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

EventAction::EventAction()
:G4UserEventAction(),
 fTotalEnergyDeposit(0.), fTotalEnergyFlow(0.)
{ }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

EventAction::~EventAction()
{ }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void EventAction::BeginOfEventAction(const G4Event*)
{
  fTotalEnergyDeposit = 0.;
  fTotalEnergyFlow = 0.; 
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void EventAction::AddEdep(G4double Edep)
{
  fTotalEnergyDeposit += Edep;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void EventAction::AddEflow(G4double Eflow)
{
  fTotalEnergyFlow += Eflow;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

/*
G4THitsMap<G4double>* GetHitsCollection ( const G4String & hcName , const G4Event *event )
{
	G4int hcID = G4SDManager::GetSDMpointer()->GetCollectionID(hcName);
	G4THitsMap<G4double>* hitsCollection = static_cast<G4THitsMap<G4double>*>( event->GetHCofThisEvent()->GetHC(hcID) );
	if (!hitsCollection ) {
		G4cerr << " Cannot access hitsCollection " << hcName << G4endl ;
		exit(1) ;
	}
	return hitsCollection ;
}



G4double GetSum ( G4THitsMap<G4double>* hitsMap )
{
  G4double sumValue = 0;
  std :: map <G4int , G4double *>:: iterator it ;
  for ( it = hitsMap->GetMap ()->begin() ; it != hitsMap->GetMap()->end () ; it ++) {
    sumValue += *( it -> second ) ;
  }
  return sumValue ;
}
*/

void EventAction::EndOfEventAction(const G4Event* event)
{
  Run* run = static_cast<Run*>(
             G4RunManager::GetRunManager()->GetNonConstCurrentRun());
             
  run->AddEdep (fTotalEnergyDeposit);             
  run->AddEflow(fTotalEnergyFlow);
               
  G4AnalysisManager::Instance()->FillH1(1,fTotalEnergyDeposit);
  G4AnalysisManager::Instance()->FillH1(3,fTotalEnergyFlow); 

 
/*
    // G4cout <<  "minEnergy" << "\t" << "maxEnergy" << "\t" << "fCurrent" << G4endl;
    G4int nEnergyBins = 20;
    G4int i(0);
    for (i=0; i<nEnergyBins; i++) {
    	char name[20];
    	std::sprintf(name,"Scorer/Scorer%i", i);
	G4double fCurrent = GetSum(GetHitsCollection(name, event)) ;
        G4double minEnergy = i*1.0*MeV;
    	G4double maxEnergy = (i+1)*1.0*MeV;
        // G4cout <<  minEnergy << "\t" << maxEnergy << "\t" << fCurrent << G4endl;
    }
*/
  // G4double Edep = GetSum(GetHitsCollection("Scorer/EdepScorer", event)) ; // Edep of Scorer
  // G4AnalysisManager::Instance()->FillH1(14, Edep);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

