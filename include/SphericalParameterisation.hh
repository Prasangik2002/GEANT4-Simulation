#ifndef SphericalParameterisation_h
#define SphericalParameterisation_h 1
#include "G4Sphere.hh"
#include "G4VPhysicalVolume.hh"
#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"
#include "G4VPVParameterisation.hh"

class SphericalParameterisation:public G4VPVParameterisation
{
public:
// Constructor
//  SphericalParameterisation (const G4double startRadius, const G4double incRadius, const G4double stepRad, const G4double thetaSpread);
  SphericalParameterisation (const G4double startRadius, const G4double stopRadius, const G4double stepRad);
// Destructor
  ~ SphericalParameterisation () {};
// Methods
  virtual void ComputeDimensions (G4Sphere & sphere, const G4int copyNo, const G4VPhysicalVolume *) const;
private:
  void ComputeTransformation (const G4int, G4VPhysicalVolume *) const
  {
  };
//Private variables of your choice below
 // G4double incradius, startradius, steptheta, thetaspread;
  G4double startradius, stopradius, steptheta;
};


#endif
