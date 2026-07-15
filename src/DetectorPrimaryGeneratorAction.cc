//

#include "DetectorPrimaryGeneratorAction.hh"
#include "DetectorPrimaryGeneratorMessenger.hh"

#include "CLHEP/Random/RandExponential.h"
#include "Randomize.hh"
#include "G4Event.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "globals.hh"

DetectorPrimaryGeneratorAction::DetectorPrimaryGeneratorAction()
{
  G4int n_particle = 1;
  particleGun = new G4ParticleGun(n_particle);

  G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
  G4String particleName;;
  //G4ParticleDefinition* particle = particleTable->FindParticle(particleName="e-");
  G4ParticleDefinition* particle = particleTable->FindParticle(particleName="e+");
  //G4ParticleDefinition* particle = particleTable->FindParticle(particleName="gamma");
  particleGun->SetParticleDefinition(particle);
  //RandEngine RandomEngine();
  //RandExponential ExpDistr(&RandomEngine);
  detectorGeneratorMessenger = new DetectorPrimaryGeneratorMessenger(this);
  parameterGenerator = new ParameterGenerator();
  diskradius = 1.*um;
  npCount = 0;
}

DetectorPrimaryGeneratorAction::~DetectorPrimaryGeneratorAction()
{
  delete particleGun;
  delete detectorGeneratorMessenger;
  //delete ExpDistr;
}

void DetectorPrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{


  //Code for using laser simulation-derived data.
  /*G4ThreeVector momentum (0,0,0);
  G4float pTime;
  float kEnergy;
  float orKEnergy = -1;//ensures while loop runs through at least once.
  int pID;
  float* v1;
  float pAngle = 50*degree;
  int isOrint;
  //while(pAngle > 10*FWHM || pID == 0 || pID == -1){//38.5*degree){ //exclude particles that wouldn't hit the detector 
    //while(minEnergy > orKEnergy || maxEnergy < orKEnergy){//Restrict energy range in order to use stepping point.
      v1 = parameterGenerator->fire();
      orKEnergy = *v1;
      v1++;
      kEnergy = *v1;
      v1++;
      pTime = *v1;
      v1++;
      pID = *v1;    
      v1++;
      pAngle = *v1;
      v1++;
      isOrint = *v1;
    //}
  //}

  G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
  G4String particleName;
  G4ParticleDefinition* particle1;
  if(pID == 0){
    particle1 = particleTable->FindParticle(particleName="gamma"); 
  }
  else if(pID ==1){
    particle1 = particleTable->FindParticle(particleName="e+"); 
  }
  else{  //if pID = -1.
    particle1 = particleTable->FindParticle(particleName="e-"); 
  }
  particleGun->SetParticleDefinition(particle1);


  G4double shootradius = CLHEP::RandFlat::shoot(0.0, diskradius);
  G4double shootangleposition = CLHEP::RandFlat::shoot(0.0, twopi);
  G4double xpos = shootradius*cos(shootangleposition);
  G4double yposbase = shootradius*sin(shootangleposition);

  particleGun->SetParticleEnergy(kEnergy);
  particleGun->SetParticleTime(pTime);

  //G4double sigma = FWHM/(2*sqrt(2.*log(2.)));
  //G4double pPolarAngle = CLHEP::RandGauss::shoot(0, sigma);

  //Here we assume radiation off of target is isotropic for simplicity.
  //G4double pPolarAngle = CLHEP::RandFlat::shoot(0.0, FWHM);
  G4double pPolarAngle = pAngle;

  //printf("polar angle:  %f \n", pPolarAngle);

  G4double pAzimuthAngle = CLHEP::RandFlat::shoot(0.0, twopi);  //We only measured the polar angle back in laser.
  G4double xmomentum = cos(pAzimuthAngle)*sin(pPolarAngle);
  G4double ymomentum = sin(pAzimuthAngle)*sin(pPolarAngle);
  G4double zmomentum = cos(pPolarAngle);
  //want an angled solid cone:  the firing position will be shifted down on the
  //y-axis, so the angle is shifted up in this manner.
  //ymomentum = ymomentum + (zmomentum*tan(thetaShift));
  //printf("Polar Angle %f \n", pPolarAngle);
  //thetaShift = 0;
  G4ThreeVector v(xmomentum, ymomentum, zmomentum);
  v.setMag(1.);
  particleGun->SetParticleMomentumDirection(G4ThreeVector (0, 0, 1));
  //particleGun->SetParticleMomentumDirection(v);

  G4double zpos = -2.6*mm;  //field starts at 0, but case opening is before that.
  G4double ypos = yposbase - (zpos*tan(thetaShift));

  //G4ThreeVector pos(xpos, ypos, zpos);
  G4ThreeVector pos(0, 0, zpos);
  particleGun->SetParticlePosition(pos);

  particleGun->GeneratePrimaryVertex(anEvent);*/


  //Code for using InputSpectra
  /*float energy;

  energy = parameterGenerator->fire();

  G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();

  G4String particleName;
  G4ParticleDefinition* particle1;
  particle1 = particleTable->FindParticle(particleName="e-"); 

  particleGun->SetParticleDefinition(particle1);


  G4double shootradius = CLHEP::RandFlat::shoot(0.0, diskradius);
  G4double shootangleposition = CLHEP::RandFlat::shoot(0.0, twopi);

  G4double xpos = shootradius*cos(shootangleposition);
  G4double yposbase = shootradius*sin(shootangleposition);

  particleGun->SetParticleEnergy(energy);


  //G4double sigma = FWHM/(2*sqrt(2.*log(2.)));
  //G4double pPolarAngle = CLHEP::RandGauss::shoot(0, sigma);

  //Here we assume radiation off of target is isotropic for simplicity.
  G4double sigma = FWHM/(2*sqrt(2.*log(2.)));
  G4double pPolarAngle = CLHEP::RandGauss::shoot(0, sigma);

  G4double pAzimuthAngle = CLHEP::RandFlat::shoot(0.0, twopi);

  G4double xmomentum = cos(pAzimuthAngle)*sin(pPolarAngle);
  G4double ymomentum = sin(pAzimuthAngle)*sin(pPolarAngle);
  G4double zmomentum = cos(pPolarAngle);

  //want an angled solid cone:  the firing position will be shifted down on the
  //y-axis, so the angle is shifted up in this manner.
  //ymomentum = ymomentum + (zmomentum*tan(thetaShift));

  G4ThreeVector v(xmomentum, ymomentum, zmomentum);
  v.setMag(1.);

  particleGun->SetParticleMomentumDirection(v);

  G4double zpos = -22*cm; //w/full shields have about 14 cm length to go through, and is placed 8-(20?) cm away.
  G4double ypos = yposbase - (zpos*tan(thetaShift));

  G4ThreeVector pos(xpos, ypos, zpos);

  particleGun->SetParticlePosition(pos);

  particleGun->GeneratePrimaryVertex(anEvent);*/
  

  //Randomize the projection angle.
  //Note phi-symmetry, so once there is an angle in the cross-section
  //it is just a ring.
  //FWHM = 10*degree;
  //printf("Generating Primaries");
  G4double sigma = FWHM/(2*sqrt(2.*log(2.)));
  //G4double sigmarad = pi*sigma/180;
  G4double pPolarAngle = CLHEP::RandGauss::shoot(0, sigma);
  //printf("polar angle:  %f \n", pPolarAngle);

  G4double pAzimuthAngle = CLHEP::RandFlat::shoot(0.0, twopi);
  G4double xmomentum = cos(pAzimuthAngle)*sin(pPolarAngle);
  G4double ymomentum = sin(pAzimuthAngle)*sin(pPolarAngle);
  G4double zmomentum = cos(pPolarAngle);
  //xmomentum = 0.;
  //ymomentum = 0.;
  //zmomentum = 1.;
  //want an angled solid cone:  the firing position will be shifted down on the
  //y-axis, so the angle is shifted up in this manner.
  //ymomentum = ymomentum + (zmomentum*tan(thetaShift));
  //printf("Polar Angle %f \n", pPolarAngle);
  //thetaShift = 0;
  G4ThreeVector v(xmomentum, ymomentum, zmomentum);
  v.setMag(1.);
  //v.setTheta(thetaShift + fabs(pPolarAngle));
  //v.setPhi(pAzimuthAngle);
  //printf("momentum direction: %f %f %f \n", v.getX(), v.getY(), v.getZ());
  //v.setTheta(thetaShift);

  //Randomize the energy.  Maxwell-Boltzmann distribution should be closest simple distribution.

  G4double ParticleEnergy = currentEnergy;
  //printf("Current energy = %f", ParticleEnergy);
  //For testing, make it mono-energetic.

  //particleGun->SetParticleEnergy(ExpDistr.fire(meanParticleEnergy)*MeV);
  //Here we're getting kinetic energy, unlike in laser.  This is due to generation form.
  particleGun->SetParticleEnergy(ParticleEnergy);
  //particleGun->SetParticleEnergy(30.*MeV);

  //Particle position on a finite spot.  Lacking experimental data, it's just a flat distribution.
  //This isn't exact with the above energy/momentum, but it's acceptably close.
  //G4double shootradius = CLHEP::RandFlat::shoot(0.0, diskradius);
  G4double shootradius = CLHEP::RandFlat::shoot(dInnerRadius, diskradius);
  G4double shootangleposition = CLHEP::RandFlat::shoot(0.0, twopi);
  G4double xpos = shootradius*cos(shootangleposition);
  G4double yposbase = shootradius*sin(shootangleposition);
  //Shift the particle gun to shoot at an angle.  This shifts it DOWN with respect to the y-axis in the y-z plane.
  //There is assumed to be an azimuthal symmetry, but this should allow tracking of x-y-z coordinates.
  //Note:  Momentum direction change is handled above.
  G4double zpos = -2.6*mm;  //field starts at 0, but case opening is before that.
  G4double ypos = yposbase - (zpos*tan(thetaShift));
  G4ThreeVector pos(xpos, ypos, zpos);
  //G4ThreeVector pos(0, 0, zpos);
  G4ThreeVector v2(0, 0, 1.);
  particleGun->SetParticlePosition(pos);
  particleGun->SetParticleMomentumDirection(v2);
  //Set particle time:  may do a better implementation of this later.
  FWHMdetector = 0.8*picosecond;
  G4double sigmaL = FWHMdetector/(2*sqrt(2.*log(2.)));
  G4double pTime = CLHEP::RandGauss::shoot(1.*picosecond, sigmaL);
  particleGun->SetParticleTime(pTime);

  
  if(npCount < numPer){
    npCount ++;
  }

  else{
    currentEnergy = currentEnergy + interval;
    //G4cout << "\n ---> " "npcount is " << npCount << " ."; 
    //G4cout << "\n ---> " "CurrentEnergy is " << currentEnergy << " ."; 
    npCount = 0;
  }

  particleGun->GeneratePrimaryVertex(anEvent);
  


  
  //Code for using PIC-derived data.  ThetaShift, profilewidth, spotRadius, and meanEnergy don't do anything here.
  /*G4ThreeVector momentum (0,0,0);
  G4float pTime;
  G4ThreeVector position(0,0,0);
  float* v1 = parameterGenerator->fire();
  float xmom = *v1;
  v1++;
  float ymom = *v1;
  v1++;
  float zmom = *v1;
  momentum.setX(xmom);
  momentum.setY(ymom);
  momentum.setZ(zmom);
  //printf("v1 xmom = %f\n", xmom);
  //printf("v1 zmom = %f\n", zmom);
  v1++;
  pTime = *v1;
  v1++;
  float x = *v1;
  v1++;
  float y = *v1;
  v1++;
  float z = *v1;
  position.setX(x*mm);
  position.setY(y*mm);
  position.setZ(z*mm);
  particleGun->SetParticleMomentum(momentum);
  particleGun->SetParticlePosition(position);
  particleGun->SetParticleTime(pTime);
  //particleGun->GeneratePrimaryVertex(anEvent);
  //printf("vertex generated. \n");*/

}


void DetectorPrimaryGeneratorAction::SetSpotRadius(G4double radius)
{     	       
  diskradius = radius;
  //printf("disk radius is: %f \n", diskradius);
}

void DetectorPrimaryGeneratorAction::SetInnerSpotRadius(G4double radius)
{     	       
  dInnerRadius = radius;
  //printf("disk radius is: %f \n", diskradius);
}

void DetectorPrimaryGeneratorAction::SetProfileWidth(G4double width)
{     	       
  FWHM = width;
}

void DetectorPrimaryGeneratorAction::SetThetaShift(G4double shift)
{
  thetaShift = shift;
}

void DetectorPrimaryGeneratorAction::SetMaxEnergy(G4double max)
{
  maxEnergy = max;
}

void DetectorPrimaryGeneratorAction::SetMinEnergy(G4double min)
{
  minEnergy = min;
  currentEnergy = minEnergy;
  //printf("Current Energy = %f", currentEnergy);
}

void DetectorPrimaryGeneratorAction::SetNumberPerStop(G4double num)
{
  numPer = num;
}

void DetectorPrimaryGeneratorAction::SetInterval(G4double intv)
{
  interval = intv;
}


G4double DetectorPrimaryGeneratorAction::GetSpotRadius()
{     	       
  return diskradius;
}

G4double DetectorPrimaryGeneratorAction::GetProfileWidth()
{     	       
  return FWHM;
}

G4double DetectorPrimaryGeneratorAction::GetThetaShift()
{
  return thetaShift;
}

G4double DetectorPrimaryGeneratorAction::GetMinEnergy()
{
  return minEnergy;
}

G4double DetectorPrimaryGeneratorAction::GetTimeWidth()
{
  return FWHMdetector;
}
