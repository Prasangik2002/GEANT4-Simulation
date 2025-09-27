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
/// \file DetectorConstruction.cc
/// \brief Implementation of the DetectorConstruction class
//
//

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "DetectorConstruction.hh"
#include "DetectorMessenger.hh"
#include "G4Material.hh"
#include "G4NistManager.hh"

#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"

#include "G4GeometryManager.hh"
#include "G4PhysicalVolumeStore.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SolidStore.hh"
#include "G4RunManager.hh"

#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"


#include "G4SDManager.hh"
#include "G4MultiFunctionalDetector.hh"
#include "G4VPrimitiveScorer.hh"
#include "G4PSEnergyDeposit.hh"
#include "G4PSDoseDeposit.hh"

#include <G4PVParameterised.hh> //AYAN
#include <G4SDParticleFilter.hh> //AYAN

#include "G4PSFlatSurfaceCurrent.hh"
#include "G4SDParticleWithEnergyFilter.hh"

#include "SphericalParameterisation.hh"//AYAN
#include "G4VisAttributes.hh"//kaushik
#include "G4PSSphereSurfaceCurrent.hh"
#include "G4NistManager.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

DetectorConstruction::DetectorConstruction()
:G4VUserDetectorConstruction(),
 fAbsorMaterial(0), fLAbsor(0), fContainMaterial(0), fLContain(0),
 fWorldMaterial(0), fPWorld(0), fDetectorMessenger(0), fScorerMaterial(0),
 fWshieldMaterial(0), fLWshield(0),fcollimatorMaterial(0)
{
  fAbsorRadius = 15*mm;
  fAbsorLength = 0.1*mm;
  fContainThickness = 0.4*mm;
  DefineMaterials();
  SetAbsorMaterial  ("Beryllium");//BeO
  SetContainMaterial("Air");//Stainless-Steel
  fDetectorMessenger = new DetectorMessenger(this);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

DetectorConstruction::~DetectorConstruction()
{ delete fDetectorMessenger;}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::Construct()
{
  return ConstructVolumes();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::DefineMaterials()
{
  G4int ncomponents, natoms;
   G4NistManager* nist = G4NistManager::Instance();
  G4Element* H  = new G4Element("Hydrogen" ,"H"  ,  1., 1.01*g/mole);
  G4Element* Be = new G4Element("Beryllium","Be" ,  4.,  9.01*g/mole);
  G4Element* N  = new G4Element("Nitrogen" ,"N"  ,  7., 14.01*g/mole);
  G4Element* O  = new G4Element("Oxygen"   ,"O"  ,  8., 16.00*g/mole);
  G4Element* Cr = new G4Element("Chromium" ,"Cr" , 24., 51.99*g/mole);
  G4Element* Fe = new G4Element("Iron"     ,"Fe" , 26., 55.84*g/mole);
  G4Element* Ni = new G4Element("Nickel"   ,"Ni" , 28., 58.69*g/mole);
  G4Element* Li= new  G4Element("Lithium"   ,"Li" , 3., 7.01*g/mole);
  G4double a;  // atomic mass
  G4double z;  // atomic number
  G4double density, temperature, pressure;
  const G4double universe_mean_density = 1e-25 * g/cm3;
  
  G4Material* Lithium = 
  new G4Material("Lithium", z= 3., a= 7.012*CLHEP::g/CLHEP::mole, density= 0.534*CLHEP::g/CLHEP::cm3); 

  G4Material* Beryllium = 
  new G4Material("Beryllium", z= 4., a= 9.012*CLHEP::g/CLHEP::mole, density= 1.85*CLHEP::g/CLHEP::cm3);

  G4Material* BeO = 
  new G4Material("BeO", 3.05*g/cm3, ncomponents=2);
  BeO->AddElement(Be, natoms=1);
  BeO->AddElement( O, natoms=1);

  G4Material* Water = 
  new G4Material("Water", 1.0*g/cm3, ncomponents=2);
  Water->AddElement(H, natoms=2);
  Water->AddElement( O, natoms=1);
  
  G4Material* inox = 
  new G4Material("Stainless-Steel", 8*g/cm3, ncomponents=3);
  inox->AddElement(Fe, 74*perCent);
  inox->AddElement(Cr, 18*perCent);
  inox->AddElement(Ni,  8*perCent);

  G4Material* Air = 
  new G4Material("Air", 1.290*mg/cm3, ncomponents=2);
  Air->AddElement(N, 70.*perCent);
  Air->AddElement(O, 30.*perCent);
/*	
  G4Material* vacuum=
  new G4Material("Vacuum", universe_mean_density,ncomponents=2);
  vacuum->AddElement(N,70.*perCent);
  vacuum->AddElement(O,30.*perCent);
*/

G4Material* vacuum = nist->FindOrBuildMaterial("G4_Galactic");
G4Material* collimatorMat=nist->FindOrBuildMaterial("G4_Pb");
  fWorldMaterial = vacuum;
  fScorerMaterial = Air;
  fcollimatorMaterial=collimatorMat;
  //fWshieldMaterial = Water;
  ///G4cout << *(G4Material::GetMaterialTable()) << G4endl;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4Material* DetectorConstruction::MaterialWithSingleIsotope( G4String name,
                           G4String symbol, G4double density, G4int Z, G4int A)
{
 // define a material from an isotope
 //
 G4int ncomponents;
 G4double abundance, massfraction;

 G4Isotope* isotope = new G4Isotope(symbol, Z, A);
 
 G4Element* element  = new G4Element(name, symbol, ncomponents=1);
 element->AddIsotope(isotope, abundance= 100.*perCent);
 
 G4Material* material = new G4Material(name, density, ncomponents=1);
 material->AddElement(element, massfraction=100.*perCent);

 return material;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::ConstructVolumes()
{
  // Cleanup old geometry
  G4GeometryManager::GetInstance()->OpenGeometry();
  G4PhysicalVolumeStore::GetInstance()->Clean();
  G4LogicalVolumeStore::GetInstance()->Clean();
  G4SolidStore::GetInstance()->Clean();
  
  // compute dimensions
  G4double ContainRadius = fAbsorRadius + fContainThickness;
  G4double ContainLength = fAbsorLength + 2*fContainThickness;
  
  G4double WorldSizeXY = 320.0*cm;
  G4double WorldSizeZ  = 320.0*cm;
  
  // World
  //
  G4Box*
  sWorld = new G4Box("World",                                    //name
              0.5*WorldSizeXY,0.5*WorldSizeXY,0.5*WorldSizeZ);   //dimensions
                   
  G4LogicalVolume*
  lWorld = new G4LogicalVolume(sWorld,                  //shape
                             fWorldMaterial,            //material
                             "World");                  //name

  fPWorld = new G4PVPlacement(0,                        //no rotation
                            G4ThreeVector(),            //at (0,0,0)
                            lWorld,                     //logical volume
                            "World",                    //name
                            0,                          //mother volume
                            false,                      //no boolean operation
                            0);                         //copy number

  // Container
  //
  G4Tubs* 
  sContain = new G4Tubs("Container",                            //name
             0., ContainRadius, 0.5*ContainLength, 0., twopi);  //dimensions

  fLContain = new G4LogicalVolume(sContain,            //shape
                       fContainMaterial,               //material
                       fContainMaterial->GetName());   //name

           new G4PVPlacement(0,                        //no rotation
                       G4ThreeVector(),                //at (0,0,0)
                       fLContain,                      //logical volume
                       fContainMaterial->GetName(),    //name
                       lWorld,                         //mother  volume
                       false,                          //no boolean operation
                       0);                             //copy number

  // Absorber
  //
  G4Tubs* 
  sAbsor = new G4Tubs("Absorber",                                //name
               0., fAbsorRadius, 0.5*fAbsorLength, 0., twopi);    //dimensions

  fLAbsor = new G4LogicalVolume(sAbsor,                //shape
                       fAbsorMaterial,                 //material
                       fAbsorMaterial->GetName());     //name

           new G4PVPlacement(0,                        //no rotation
                       G4ThreeVector(),                //at (0,0,0)
                       fLAbsor,                        //logical volume
                       fAbsorMaterial->GetName(),      //name
                       lWorld,                      //mother  volume
                       false,                          //no boolean operation
                       0);                             //copy number
/*
  G4Tubs* collimatorTube=new G4Tubs("Collimator",0,15*mm,50*mm,0.*deg,360.*deg);
  
  G4LogicalVolume* collimatorLV=new G4LogicalVolume(collimatorTube, fcollimatorMaterial, "CollimatorLV");
  new G4PVPlacement(0,G4ThreeVector(0,0,20.0*cm),collimatorLV,"Collimator",lWorld,false,0);
  // Water shield
  //
  /*
  G4Tubs* 
  sWshield = new G4Tubs("Water_shield",                                //name
               0., 1.5*cm, 0.5*1.2*cm, 0., twopi);    //dimensions

  fLWshield = new G4LogicalVolume(sWshield,                //shape
                       fWshieldMaterial,                 //material
                       fWshieldMaterial->GetName());     //name

           new G4PVPlacement(0,                        //no rotation
                       G4ThreeVector(0.0,0.0,0.61*cm),                //at (0,0,0)
                       fLWshield,                        //logical volume
                       fWshieldMaterial->GetName(),      //name
                       lWorld,                      //mother  volume
                       false,                          //no boolean operation
                       0);                             //copy number
*/
  PrintParameters();
 
  //always return the root volume
  //
  //scorer

// AYAN : Commented to Change into a Speherical Scorer
/* AYAN: Box Scorer
G4Box*
  scorerG4Box = new G4Box("scorerG4Box",                                    //name
                          6.35*cm,6.35*cm,6.35*cm);

 G4LogicalVolume* lScorer = new G4LogicalVolume(scorerG4Box,         //solid of logical World
				   fScorerMaterial,             //material filling logic volume
				   "lScorer");     //Name, other properties 0.);
                                  
                   G4PVPlacement *plScorer=  new G4PVPlacement(0,
                                             G4ThreeVector(0.0,0.0,25.0*cm),
                                             lScorer,
                                             "scorerPlacement",
                                             lWorld,
                                             false,
                                             0);
*/

// Mother Sphere 
  G4double innerRadius = 150.0*cm;
  G4double outerRadius = 150.1*cm;
 

  G4VSolid* sphereSolid = new G4Sphere("Sphere_Solid",   // Name
                                       innerRadius,    // Inner radius
                                       outerRadius,    // Outer radius
                                       0.*deg,         // Starting phi
                                       360.*deg,       // Delta phi
                                       0.*deg,         // Starting theta
                                       180.*deg);      // Delta theta
 
  G4LogicalVolume* sphereLogical = new G4LogicalVolume(sphereSolid, fScorerMaterial,"Sphere_Logical");
  new G4PVPlacement(0, G4ThreeVector(), sphereLogical, "Sphere_Physical", lWorld, false, 0);

// 10 scoring rings

  G4double deltaTheta = 2.0*deg;
 
  G4VSolid* scoreSolid = new G4Sphere("Score_Solid",   // Name
                                      innerRadius,   // Inner radius
                                      outerRadius,   // Outer radius
                                      0.*deg,        // Starting phi
                                      360.*deg,      // Delta phi    
                                      0.*deg,        // Starting theta
                                      deltaTheta);   // Delta theta
  fScoreLogical = new G4LogicalVolume(scoreSolid, fScorerMaterial, "scoreLog");
//  SphericalParameterisation* param = new SphericalParameterisation(0, innerRadius/10.0, deltaTheta, 180.*deg);

SphericalParameterisation* param = new SphericalParameterisation(innerRadius, outerRadius, deltaTheta);
  
  new G4PVParameterised("scorePhys",   // Name
                        fScoreLogical, // Logical volume
                        sphereLogical, // Mother volume
                        kZAxis,        // Axis
                        90,            // Number of replicas
                        param);        // Parameterisation



// Mother sphere

  G4VisAttributes* sphereAttributes = new G4VisAttributes(G4Colour(1.0,1.0,1.0,0.2));
  sphereAttributes->SetVisibility(false);
  sphereLogical->SetVisAttributes(sphereAttributes);

  // Ring scoring volumes. Green with transparancy.

  G4VisAttributes* scoreAttributes = new G4VisAttributes(G4Colour(0.0,1.0,0.0,0.2));
  scoreAttributes->SetVisibility(true);
  fScoreLogical->SetVisAttributes(scoreAttributes);
  return fPWorld;
}

  //G4MultiFunctionalDetector* Scorer = new G4MultiFunctionalDetector("Scorer");


   // Create a primitive Scorer
/*
  G4VPrimitiveScorer* totalEdep = new G4PSEnergyDeposit("totalEdep");
//  G4PSFlatSurfaceCurrent* fCurrent_In = new G4PSSphereSurfaceCurrent("fCurrent_In",fCurrent_In);
    // Create a filter
  G4SDParticleFilter* protonFilter = new G4SDParticleFilter ("protonFilter");
  protonFilter->add("proton");
  totalEdep->SetFilter(protonFilter);
  Scorer->RegisterPrimitive(totalEdep);
      G4SDManager::GetSDMpointer()->AddNewDetector(Scorer);
    lScorer->SetSensitiveDetector(Scorer);
*/
//  G4cout<<"Created G4MultiFunctionalDetector named "<<detector->GetName()<<", and a G4PSFlatSurfaceCurrent scorer "
// <<"named "<<scorer->GetName()<<G4endl;
void DetectorConstruction::ConstructSDandField(){
  G4SDManager* sdManager=G4SDManager::GetSDMpointer();
  auto* Scorer=new G4MultiFunctionalDetector("Scorer");
  sdManager->AddNewDetector(Scorer);
  G4int nEnergyBins = 25;// AYAN: changed from 15
  G4int i(0);
  for (i=0; i<nEnergyBins; i++) {
    char name[20];
    std::sprintf(name,"Scorer%i", i);
    // Create a primitive Scorer
  // G4VPrimitiveScorer* fCurrent_In = new G4PSFlatSurfaceCurrent(name);
//    G4PSFlatSurfaceCurrent* Scoreri = new G4PSFlatSurfaceCurrent(name,fCurrent_In,1./cm2);
     G4PSSphereSurfaceCurrent* Scoreri = new G4PSSphereSurfaceCurrent(name,fCurrent_In,1./cm2);
    // Create a filter
    G4SDParticleWithEnergyFilter* filter = new G4SDParticleWithEnergyFilter("filter");
    // Filter will pass only gammas
    filter->add("neutron");
    // Set energy range of proton filter will accept
     G4double minEnergy = i*1.0*MeV;
     G4double maxEnergy = (i+1)*1.0*MeV;
    filter->SetKineticEnergy(minEnergy, maxEnergy);
    // Attach filter to scorer. Scorer will only process hits which pass
    // the filter
    Scoreri->SetFilter(filter);
    G4cout<<"Created scorer with name "<<name;
    G4cout<<", covering energy range "<<minEnergy*MeV;
    G4cout<<" : "<<maxEnergy*MeV<<" MeV"<<G4endl;  
    // Register scorer with detector
    Scorer->RegisterPrimitive(Scoreri);
   
    fScoreLogical->SetSensitiveDetector(Scorer);
    G4cout<<"Created G4MultiFunctionalDetector named "<<Scorer->GetName()<<", and a G4PSFlatSurfaceCurrent scorer "<<"named "<<Scoreri->GetName()<<G4endl;
  }

}




//AYAN 
/*void DetectorConstruction::ConstructSDandField()
{
  G4SDManager::GetSDMpointer()->SetVerboseLevel(1);
  G4MultiFunctionalDetector* scor = new G4MultiFunctionalDetector("Scorer");
  G4SDManager::GetSDMpointer()->AddNewDetector(scor);
  G4VPrimitiveScorer* primitiv1 = new G4PSEnergyDeposit("Edep");
  scor->RegisterPrimitive(primitiv1);
  SetSensitiveDetector("lScorer",scor);
}
//END AYAN
*/

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::PrintParameters()
{


 G4cout << "\n The Absorber  is a cylinder of " << fAbsorMaterial->GetName()
        << "  radius = " << G4BestUnit(fAbsorRadius,"Length")
        << "  length = " << G4BestUnit(fAbsorLength,"Length") << G4endl;
 G4cout << " The Container is a cylinder of " << fContainMaterial->GetName()
        << "  thickness = " << G4BestUnit(fContainThickness,"Length") << G4endl;
 
 G4cout << "\n" << fAbsorMaterial << G4endl;
 G4cout << "\n" << fContainMaterial << G4endl;
G4cout<<"\n"<<"The World is"<<fWorldMaterial<<G4endl;
G4cout<<"\n"<<"The Scorer is "<<fScorerMaterial<<G4endl;

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::SetAbsorMaterial(G4String materialChoice)
{
  // search the material by its name
  G4Material* pttoMaterial =
     G4NistManager::Instance()->FindOrBuildMaterial(materialChoice);   
  
  if (pttoMaterial) { 
    fAbsorMaterial = pttoMaterial;
    if(fLAbsor) { fLAbsor->SetMaterial(fAbsorMaterial); }
    G4RunManager::GetRunManager()->PhysicsHasBeenModified();
  } else {
    G4cout << "\n--> warning from DetectorConstruction::SetAbsorMaterial : "
           << materialChoice << " not found" << G4endl;
  }              
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::SetContainMaterial(G4String materialChoice)
{
  // search the material by its name
  G4Material* pttoMaterial =
     G4NistManager::Instance()->FindOrBuildMaterial(materialChoice);   
  
  if (pttoMaterial) { 
    fContainMaterial = pttoMaterial;
    if(fLContain) { fLContain->SetMaterial(fContainMaterial); }
    G4RunManager::GetRunManager()->PhysicsHasBeenModified();
  } else {
    G4cout << "\n--> warning from DetectorConstruction::SetContainMaterial : "
           << materialChoice << " not found" << G4endl;
  }              
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::SetAbsorRadius(G4double value)
{
  fAbsorRadius = value;
  G4RunManager::GetRunManager()->ReinitializeGeometry();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::SetAbsorLength(G4double value)
{
  fAbsorLength = value;
  G4RunManager::GetRunManager()->ReinitializeGeometry();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::SetContainThickness(G4double value)
{
  fContainThickness = value;
  G4RunManager::GetRunManager()->ReinitializeGeometry();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

