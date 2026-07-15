#include <string.h>
//

#ifndef DetectorPrimaryGeneratorAction_h
#define DetectorPrimaryGeneratorAction_h 1

#include "G4VUserPrimaryGeneratorAction.hh"
#include "globals.hh"
#include "ParameterGenerator.hh"

class G4ParticleGun;
class G4Event;
class DetectorPrimaryGeneratorMessenger;

class DetectorPrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction
{
  public:
    DetectorPrimaryGeneratorAction();
    ~DetectorPrimaryGeneratorAction();

  public:
    void GeneratePrimaries(G4Event* anEvent);

    void SetSpotRadius(G4double);
    void SetInnerSpotRadius(G4double);
    void SetProfileWidth(G4double);
    void SetThetaShift(G4double);
    void SetMinEnergy(G4double);
    void SetMaxEnergy(G4double);
    void SetNumberPerStop(G4double);
    void SetInterval(G4double);
    G4double GetMinEnergy();
    G4double GetThetaShift();
    G4double GetProfileWidth();
    G4double GetSpotRadius();
    G4double GetTimeWidth();

  private:
    G4ParticleGun* particleGun;
    DetectorPrimaryGeneratorMessenger* detectorGeneratorMessenger;
    ParameterGenerator* parameterGenerator;

  private:
    G4double		FWHM;
    G4double		diskradius;
    G4double		dInnerRadius;
    G4double		thetaShift;
    G4double		maxEnergy;
    G4double		minEnergy;
    G4double		FWHMdetector;
    G4double		currentEnergy;
    G4double		numPer;
    G4double		interval;
    int npCount;
};

#endif


