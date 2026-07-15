#include "DetectorSteppingAction.hh"
#include "G4SteppingManager.hh"
#include "G4Event.hh"
#include "G4RunManager.hh"
//#include "G4ThreeVector.hh"
#include <string.h>
#include <stdio.h>
#include <iostream>
#include <fstream>

//==============================================================================
//
//==============================================================================
DetectorSteppingAction::DetectorSteppingAction( DetectorHistos* his ) { 
   histos = his ;
}

DetectorSteppingAction::~DetectorSteppingAction(){
   //delete histos;
}
//==============================================================================
//
//==============================================================================
void DetectorSteppingAction::UserSteppingAction(const G4Step* fStep)
{ 

 G4String volumeName    = " " ;
 if ( fStep->GetTrack()->GetNextVolume() != 0 ) {
    volumeName  = fStep->GetTrack()->GetNextVolume()->GetName() ;
 }

 G4String preVolumeName = " " ;
 if ( fStep->GetPreStepPoint() != 0 ) {
    preVolumeName = fStep->GetPreStepPoint()->GetPhysicalVolume()->GetName() ;
 }

 if (volumeName == "IPActive plate" && preVolumeName == "HDPE plate"){

  const G4ParticleDefinition* pd1 = fStep->GetTrack()->GetDefinition();
  G4String particleName = pd1->GetParticleName();

  G4Track* fTrack = fStep->GetTrack();
  if( particleName == "e+" || particleName == "e-" || particleName == "gamma"){
      G4ThreeVector pposition = fTrack->GetPosition();
      G4double Zpos = pposition.getZ();
      G4double Ypos = pposition.getY();
      G4double Xpos = pposition.getX();
      G4int parent = fTrack->GetParentID();
      //printf("Parent ID = %i \n", parent);
      bool isOriginal = (parent == 0);
      int isOrint = 0;
      if(isOriginal) isOrint = 1;

      G4float kEnergy = (fTrack->GetKineticEnergy())/MeV;

      histos->zPos = Zpos;
      histos->yPos = Ypos;
      histos->xPos = Xpos;
      histos->isOrint = isOrint;
      histos->kEnergy = kEnergy;
      histos->isActiveLayer = 1;

      if( particleName == "e+")
	{
	 histos->pID = 1;
	}
      else if( particleName == "e-")
	{
	 histos->pID = -1;
	}
      else //is then a gamma (almost certainly anyway)
	{
	 histos->pID = 0;
	}
      histos->tree->Fill();


  }

 }

 else if (volumeName == "IPSubstrate plate" && preVolumeName == "IPActive plate"){

  const G4ParticleDefinition* pd1 = fStep->GetTrack()->GetDefinition();
  G4String particleName = pd1->GetParticleName();

  G4Track* fTrack = fStep->GetTrack();
  if( particleName == "e+" || particleName == "e-" || particleName == "gamma"){
      G4ThreeVector pposition = fTrack->GetPosition();
      G4double Zpos = pposition.getZ();
      G4double Ypos = pposition.getY();
      G4double Xpos = pposition.getX();
      G4int parent = fTrack->GetParentID();
      //printf("Parent ID = %i \n", parent);
      bool isOriginal = (parent == 0);
      int isOrint = 0;
      if(isOriginal) isOrint = 1;

      G4float kEnergy = (fTrack->GetKineticEnergy())/MeV;

      histos->zPos = Zpos;
      histos->yPos = Ypos;
      histos->xPos = Xpos;
      histos->isOrint = isOrint;
      histos->kEnergy = kEnergy;
      histos->isActiveLayer = 0;

      if( particleName == "e+")
	{
	 histos->pID = 1;
	}
      else if( particleName == "e-")
	{
	 histos->pID = -1;
	}
      else //is then a gamma (almost certainly anyway)
	{
	 histos->pID = 0;
	}
      histos->tree->Fill();


  }

 }

}

