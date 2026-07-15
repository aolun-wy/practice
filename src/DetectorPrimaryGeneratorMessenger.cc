#include "DetectorPrimaryGeneratorMessenger.hh"

#include "DetectorPrimaryGeneratorAction.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAnInteger.hh"


DetectorPrimaryGeneratorMessenger::DetectorPrimaryGeneratorMessenger(
                                          DetectorPrimaryGeneratorAction* DetectorGun)
:DetectorAction(DetectorGun)
{
  gunDir = new G4UIdirectory("/detector/gun/");
  gunDir->SetGuidance("PrimaryGenerator control");
   

  //printf ( "HHHHHHHHHHHHHHEEEEEEEEEEEEEEEEELLLLLLLLLLLLLLLLOOOOOOOOOOOOO\n");
  spotradCmd = new G4UIcmdWithADoubleAndUnit("/detector/gun/spotRadius",this);
  spotradCmd->SetGuidance("Set radius of detector spot");
  spotradCmd->SetParameterName("diskradius",false); 
  spotradCmd->SetDefaultValue(4.);
  spotradCmd->SetDefaultUnit("um");
  spotradCmd->AvailableForStates(G4State_Idle);

  innerSradCmd = new G4UIcmdWithADoubleAndUnit("/detector/gun/innerSpotRadius",this);
  innerSradCmd->SetGuidance("Set inner radius of detector spot");
  innerSradCmd->SetParameterName("innerdiskradius",false); 
  innerSradCmd->SetDefaultValue(0.);
  innerSradCmd->SetDefaultUnit("um");
  innerSradCmd->AvailableForStates(G4State_Idle);

  profileCmd = new G4UIcmdWithADoubleAndUnit("/detector/gun/profile",this);
  profileCmd->SetGuidance("Set FWHM of energy profile");
  profileCmd->SetParameterName("FWHM",false); 
  profileCmd->SetDefaultValue(10.);
  profileCmd->SetDefaultUnit("degree");
  profileCmd->AvailableForStates(G4State_Idle);

  angleShiftCmd = new G4UIcmdWithADoubleAndUnit("/detector/gun/angleShift", this);
  angleShiftCmd->SetGuidance("Set angle of particle gun");
  angleShiftCmd->SetParameterName("angleShift",false); 
  angleShiftCmd->SetDefaultValue(0.);
  angleShiftCmd->SetDefaultUnit("degree");
  angleShiftCmd->AvailableForStates(G4State_Idle);

  energyMinCmd = new G4UIcmdWithADoubleAndUnit("/detector/gun/energyMin", this);
  energyMinCmd->SetGuidance("Set the minimum particle energy");
  energyMinCmd->SetParameterName("energyMin",false); 
  energyMinCmd->SetDefaultValue(10.);
  energyMinCmd->SetDefaultUnit("MeV");
  energyMinCmd->AvailableForStates(G4State_Idle);

  energyMaxCmd = new G4UIcmdWithADoubleAndUnit("/detector/gun/energyMax", this);
  energyMaxCmd->SetGuidance("Set the maximum particle energy");
  energyMaxCmd->SetParameterName("energyMax",false); 
  energyMaxCmd->SetDefaultValue(10.);
  energyMaxCmd->SetDefaultUnit("MeV");
  energyMaxCmd->AvailableForStates(G4State_Idle);

  intervalCmd = new G4UIcmdWithADoubleAndUnit("/detector/gun/setInterval", this);
  intervalCmd->SetGuidance("Set the interval");
  intervalCmd->SetParameterName("interval",false); 
  intervalCmd->SetDefaultValue(1.);
  intervalCmd->SetDefaultUnit("MeV");
  intervalCmd->AvailableForStates(G4State_Idle);

  numPerStopCmd = new G4UIcmdWithAnInteger("/detector/gun/numPerStop", this);
  numPerStopCmd->SetGuidance("Set the number of events per stop");
  numPerStopCmd->SetParameterName("numPerStop",false); 
  numPerStopCmd->SetDefaultValue(1);
  numPerStopCmd->AvailableForStates(G4State_Idle);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

DetectorPrimaryGeneratorMessenger::~DetectorPrimaryGeneratorMessenger()
{
  delete spotradCmd;
  delete profileCmd;
  delete angleShiftCmd;
  delete energyMinCmd;
  delete energyMaxCmd;
  delete intervalCmd;
  delete numPerStopCmd;
  delete gunDir;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorPrimaryGeneratorMessenger::SetNewValue(
                                        G4UIcommand* command, G4String newValue)
{ 
  if( command == spotradCmd ) {
      G4double diskradius = spotradCmd->GetNewDoubleValue(newValue);
         DetectorAction->SetSpotRadius(diskradius);
  }
  else if( command == innerSradCmd ) {
      G4double innerdiskradius = innerSradCmd->GetNewDoubleValue(newValue);
         DetectorAction->SetInnerSpotRadius(innerdiskradius);
  }
  else if( command == profileCmd ) {
      G4double FWHM = profileCmd->GetNewDoubleValue(newValue);
         DetectorAction->SetProfileWidth(FWHM);
  }
  else if( command == angleShiftCmd ) {
      G4double shift = angleShiftCmd->GetNewDoubleValue(newValue);
         DetectorAction->SetThetaShift(shift);
  }
  else if( command == energyMinCmd ) {
      G4double min = energyMinCmd->GetNewDoubleValue(newValue);
	 DetectorAction->SetMinEnergy(min);
  }
  else if( command == energyMaxCmd ) {
      G4double max = energyMaxCmd->GetNewDoubleValue(newValue);
	 DetectorAction->SetMaxEnergy(max);
  }
  else if( command == intervalCmd ) {
      G4double intv = intervalCmd->GetNewDoubleValue(newValue);
	 DetectorAction->SetInterval(intv);
  }
  else if( command == numPerStopCmd ) {
      G4double numPer = numPerStopCmd->GetNewIntValue(newValue);
	 DetectorAction->SetNumberPerStop(numPer);
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

