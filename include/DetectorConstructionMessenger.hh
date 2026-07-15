#ifndef DetectorConstructionMessenger_h
#define DetectorConstructionMessenger_h 1

#include "G4UImessenger.hh"
#include "globals.hh"

class DetectorDetectorConstruction;
class G4UIdirectory;
class G4UIcmdWithADoubleAndUnit;
class G4UIcmdWithAnInteger;

class DetectorConstructionMessenger: public G4UImessenger
{
  public:
    DetectorConstructionMessenger(DetectorDetectorConstruction*);
   ~DetectorConstructionMessenger();
    
    void SetNewValue(G4UIcommand*, G4String);
    
  private:
    DetectorDetectorConstruction* DetectorConstruct;
    G4UIdirectory*               geomDir; 
    /*G4UIcmdWithADoubleAndUnit*   shieldThickCmd;
    G4UIcmdWithAnInteger*   	 numLayersCmd;*/
};


#endif

