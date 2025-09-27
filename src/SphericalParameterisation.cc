#include "SphericalParameterisation.hh"

//SphericalParameterisation::SphericalParameterisation (const G4double startRadius, const G4double incRadius, const G4double stepRad, const G4double thetaSpread):incradius(incRadius), startradius(startRadius), steptheta(stepRad), thetaspread(thetaSpread)

SphericalParameterisation::SphericalParameterisation (const G4double startRadius, const G4double stopRadius, const G4double stepRad):startradius(startRadius), stopradius(stopRadius), steptheta(stepRad)
{

}

void SphericalParameterisation::ComputeDimensions (G4Sphere & sphere,const G4int copyNo, const G4VPhysicalVolume *) const
{
//  G4double radno = (G4int) (copyNo / steptheta);
//  G4double thetano = (G4int) (copyNo - radno * steptheta);

/*  sphere.SetInnerRadius ((radno) * incradius + startradius);
  sphere.SetOuterRadius (((radno + 1) * incradius + startradius - 0.01 * mm));
  sphere.SetStartPhiAngle (0 * deg);
  sphere.SetDeltaPhiAngle (360 * deg);
  sphere.SetStartThetaAngle (thetano * thetaspread);
  sphere.SetDeltaThetaAngle ((thetaspread * 0.90));
*/

 sphere.SetInnerRadius(startradius);
 sphere.SetOuterRadius(stopradius);
 sphere.SetStartPhiAngle (0.*deg);
 sphere.SetDeltaPhiAngle(360.*deg);
 sphere.SetStartThetaAngle(copyNo*steptheta);
 sphere.SetDeltaThetaAngle((copyNo*steptheta)+steptheta);



}
