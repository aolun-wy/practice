// --------------------------------------------------------------

#include <string.h>
#include <time.h>
#include "globals.hh"
#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "DetectorDetectorConstruction.hh"
#include "DetectorPhysicsList.hh"
#include "DetectorSteppingAction.hh"
#include "DetectorPrimaryGeneratorAction.hh"
#include "DetectorHistos.hh"
#include "G4String.hh"
#include "TRandom.h"
//#include "G4VisExecutive.hh"
//#include <windows.h>
//last is windows-only.


int main(int argc,char** argv)
{
  //Manually set random seed.
  //Using the process ID ensures that parallelly-processed ones have a unique seed.
  //Possible problem:  relation between seeds is not consistent.
  //Left commented out until needed.

  //Linux version
  int pid = getpid();
  //windows version
  //int pid = GetCurrentProcessId();
  time_t rawtime;
  time(&rawtime);
  int timeSeed = rawtime;
  CLHEP::HepRandom::setTheSeed(pid + timeSeed);
  gRandom->SetSeed(pid + timeSeed);

  // Construct the default run manager
  //
  G4RunManager* runManager = new G4RunManager;

  DetectorHistos* histos = new DetectorHistos ();
  // set mandatory initialization classes
  //
  G4VUserDetectorConstruction* detector = new DetectorDetectorConstruction();
  runManager->SetUserInitialization(detector);
  //
  G4VUserPhysicsList* physics = new DetectorPhysicsList;
  runManager->SetUserInitialization(physics);

  // set mandatory user action class
  //
  G4VUserPrimaryGeneratorAction* gen_action = new DetectorPrimaryGeneratorAction;
  runManager->SetUserAction(gen_action);

  //Make the file name unique.
  /*std::string fileNameBase = "detector";
  time_t rawtime;
  struct tm * timeConvert;
  time(&rawtime);
  timeConvert = localtime(&rawtime);
  char fileNameTimechar [80];
  std::string fileNameTime;
  strftime(fileNameTimechar, 80, "%m.%d.%y:%X",timeConvert);
  fileNameTime = fileNameTime + fileNameTimechar;
  std::string fileName;
  fileName = fileNameBase + fileNameTime + ".root";*/
  std::string fileNameBase = "detector";
  char fileNamePartchar [50];
  sprintf(fileNamePartchar, "%i", pid);
  G4String fileName = fileNameBase + fileNamePartchar + ".root";
  
  G4UserSteppingAction* stepping_action = new DetectorSteppingAction(histos);
  histos->SetGeneratorAction((DetectorPrimaryGeneratorAction*)gen_action);
  runManager->SetUserAction(stepping_action);

  // Initialize G4 kernel
  //
  runManager->Initialize();

  // Get the pointer to the UI manager and set verbosities
  //
  G4UImanager* UI = G4UImanager::GetUIpointer();
//  UI->ApplyCommand("/run/beamOn 1");
//  UI->ApplyCommand("/run/verbose 2");
//  UI->ApplyCommand("/verbose 2");
  //UI->ApplyCommand("/event/verbose 1");
  //UI->ApplyCommand("/tracking/verbose 1");
  if (argc==1) { 
    UI->ApplyCommand("/detector/gun/spotRadius 4. um");
    UI->ApplyCommand("/detector/gun/profile 10. degree");
    UI->ApplyCommand("/detector/setThickness 1. mm");
    G4String commandString = "/detector/histos/name " + fileName;
    UI->ApplyCommand(commandString);
    // Start a run
    //
    G4int numberOfEvent = 3000;
    UI->ApplyCommand("/detector/gun/profile 3000");
    runManager->BeamOn(numberOfEvent);
    histos->write();
  }

  else {
     G4String command = "/control/execute ";
     G4String fileName1 = argv[1];
     UI->ApplyCommand(command+fileName1);
     histos->write();
  }

  // Job termination
  //
  // Free the store: user actions, physics_list and detector_description are
  //                 owned and deleted by the run manager, so they should not
  //                 be deleted in the main() program !
  //

  //printf("Ending Test");

  delete runManager;

  return 0;
}


