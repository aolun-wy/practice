
#ifndef DetectorHistos_H
#define DetectorHistos_H 1

#include "TH1F.h"
#include "TFile.h"
#include <string.h>
#include "globals.hh"
#include "TTree.h"
#include "DetectorPrimaryGeneratorAction.hh"
#include "DetectorDetectorConstruction.hh"

class DetectorHistosMessenger;
class DetectorHistos {

public:
   TString outputFileName;
   TFile* outFile;

   TTree* tree;
   float zPos;
   float yPos;
   float xPos;
   bool isOriginal;
   int isOrint;
   float kEnergy;
   int pID;
   int isActiveLayer;

   DetectorHistos ();
   ~DetectorHistos();

   void write();
   void SetFileName(G4String);
   void WriteAndReset();

   void SetGeneratorAction(DetectorPrimaryGeneratorAction*);

   DetectorPrimaryGeneratorAction* detectorAction;

private:
   DetectorHistosMessenger* detectorHistosMessenger;


};
#endif
