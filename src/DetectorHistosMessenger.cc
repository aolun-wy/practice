#include "DetectorHistosMessenger.hh"

#include "DetectorHistos.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"


DetectorHistosMessenger::DetectorHistosMessenger(
                                          DetectorHistos* DetectorH)
:DetectorHis(DetectorH)
{
  histosDir = new G4UIdirectory("/detector/histos/");
  histosDir->SetGuidance("Histos control");
   

  //printf ( "HHHHHHHHHHHHHHEEEEEEEEEEEEEEEEELLLLLLLLLLLLLLLLOOOOOOOOOOOOO\n");
  fileNameCmd = new G4UIcmdWithAString("/detector/histos/name",this);
  fileNameCmd->SetGuidance("Set output file name");
  fileNameCmd->SetParameterName("name",false); 
  fileNameCmd->SetDefaultValue("defaultFile.root");
  fileNameCmd->AvailableForStates(G4State_Idle);

  writeResetCmd = new G4UIcmdWithoutParameter("/detector/histos/writeReset", this);
  writeResetCmd->SetGuidance("Write and reset graph");
  writeResetCmd->AvailableForStates(G4State_Idle);

  /*detectAngleCmd = new G4UIcmdWithADoubleAndUnit("/detector/histos/setDetectAngle",this);
  detectAngleCmd->SetGuidance("Set the position of the detector");
  detectAngleCmd->SetParameterName("detectAngle",false); 
  detectAngleCmd->SetDefaultValue(0.);
  detectAngleCmd->SetDefaultUnit("degree");
  detectAngleCmd->AvailableForStates(G4State_Idle);

  angleSpreadCmd = new G4UIcmdWithADoubleAndUnit("/detector/histos/setAngleSpread",this);
  angleSpreadCmd->SetGuidance("Set the angle spread of the detector");
  angleSpreadCmd->SetParameterName("angleSpread",false); 
  angleSpreadCmd->SetDefaultValue(0.);
  angleSpreadCmd->SetDefaultUnit("degree");
  angleSpreadCmd->AvailableForStates(G4State_Idle);*/
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

DetectorHistosMessenger::~DetectorHistosMessenger()
{
  delete fileNameCmd;
  delete writeResetCmd;
  //delete detectAngleCmd;
  //delete angleSpreadCmd;
  delete histosDir;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorHistosMessenger::SetNewValue(
                                        G4UIcommand* command, G4String newValue)
{ 
  if( command == fileNameCmd ) {
      G4String name = newValue;
         DetectorHis->SetFileName(name);
  }

  else if( command == writeResetCmd ) {
         DetectorHis->WriteAndReset();
  }

  /*else if( command == detectAngleCmd ) {
	G4double angle = detectAngleCmd->GetNewDoubleValue(newValue);
	DetectorHis->SetDetectAngle(angle);
  }

  else if( command == angleSpreadCmd ) {
	G4double angleSpread = angleSpreadCmd->GetNewDoubleValue(newValue);
	DetectorHis->SetAngleSpread(angleSpread);
  }*/
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

