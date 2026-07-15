#ifndef DetectorPrimaryGeneratorMessenger_h
#define DetectorPrimaryGeneratorMessenger_h 1

#include "G4UImessenger.hh"
#include "globals.hh"

class DetectorPrimaryGeneratorAction;
class G4UIdirectory;
class G4UIcmdWithADoubleAndUnit;
class G4UIcmdWithAnInteger;

class DetectorPrimaryGeneratorMessenger: public G4UImessenger
{
  public:
    DetectorPrimaryGeneratorMessenger(DetectorPrimaryGeneratorAction*);
   ~DetectorPrimaryGeneratorMessenger();
    
    void SetNewValue(G4UIcommand*, G4String);
    
  private:
    DetectorPrimaryGeneratorAction* DetectorAction;
    G4UIdirectory*               gunDir; 
    G4UIcmdWithADoubleAndUnit*   spotradCmd;
    G4UIcmdWithADoubleAndUnit*   innerSradCmd;
    G4UIcmdWithADoubleAndUnit*   profileCmd;
    G4UIcmdWithADoubleAndUnit*   angleShiftCmd;
    G4UIcmdWithADoubleAndUnit*   energyMinCmd;
    G4UIcmdWithADoubleAndUnit*   energyMaxCmd;
    G4UIcmdWithADoubleAndUnit*   intervalCmd;
    G4UIcmdWithAnInteger*   numPerStopCmd;
};


#endif

