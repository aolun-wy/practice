#ifndef DetectorHistosMessenger_h
#define DetectorHistosMessenger_h 1

#include "G4UImessenger.hh"
#include "globals.hh"

class DetectorHistos;
class G4UIdirectory;
//class G4UIcmdWithADoubleAndUnit;
class G4UIcmdWithAString;
class G4UIcmdWithoutParameter;

class DetectorHistosMessenger: public G4UImessenger
{
  public:
    DetectorHistosMessenger(DetectorHistos*);
   ~DetectorHistosMessenger();
    
    void SetNewValue(G4UIcommand*, G4String);
    
  private:
    DetectorHistos* 		 DetectorHis;
    G4UIdirectory*               histosDir; 
    G4UIcmdWithAString*		 fileNameCmd;
    G4UIcmdWithoutParameter*	 writeResetCmd;
    /*G4UIcmdWithADoubleAndUnit*   detectAngleCmd;
    G4UIcmdWithADoubleAndUnit*   angleSpreadCmd;*/
};


#endif

