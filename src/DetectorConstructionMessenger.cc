#include "DetectorConstructionMessenger.hh"

#include "DetectorDetectorConstruction.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAnInteger.hh"


DetectorConstructionMessenger::DetectorConstructionMessenger(DetectorDetectorConstruction* DetectorCon)
:DetectorConstruct(DetectorCon)
{
  geomDir = new G4UIdirectory("/detector/geom/");
  geomDir->SetGuidance("Detector Geometry control");
   

  //printf ( "HHHHHHHHHHHHHHEEEEEEEEEEEEEEEEELLLLLLLLLLLLLLLLOOOOOOOOOOOOO\n");
  /*shieldThickCmd = new G4UIcmdWithADoubleAndUnit("/detector/geom/shieldThick",this);
  shieldThickCmd->SetGuidance("Set thickness of shielding slice");
  shieldThickCmd->SetParameterName("shieldThick",false); 
  shieldThickCmd->SetDefaultValue(1.);
  shieldThickCmd->SetDefaultUnit("cm");
  shieldThickCmd->AvailableForStates(G4State_Idle);

  numLayersCmd = new G4UIcmdWithAnInteger("/detector/geom/numLayers",this);
  numLayersCmd->SetGuidance("Set number of shielding slices");
  numLayersCmd->SetParameterName("numLayers",false); 
  numLayersCmd->SetDefaultValue(1);
  numLayersCmd->AvailableForStates(G4State_Idle);*/
}

DetectorConstructionMessenger::~DetectorConstructionMessenger()
{
  //delete shieldThickCmd;
  //delete numLayersCmd;
  delete geomDir;
}

void DetectorConstructionMessenger::SetNewValue(
                                        G4UIcommand* command, G4String newValue)
{ 
  /*if( command == shieldThickCmd ) {
      G4double shieldThick = shieldThickCmd->GetNewDoubleValue(newValue);
         DetectorConstruct->SetShieldThickness(shieldThick);
  }

  else if( command == numLayersCmd ) {
      G4double numLayers = numLayersCmd->GetNewIntValue(newValue);
         DetectorConstruct->SetNumberLayers(numLayers);
  }*/
}
