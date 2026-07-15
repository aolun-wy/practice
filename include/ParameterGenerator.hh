
#ifndef ParameterGenerator_H
#define ParameterGenerator_H 1

#include "TH1F.h"
#include "TFile.h"
#include <string.h>
#include "globals.hh"
#include "TTree.h"
#include "TVector3.h"
#include "TString.h"
#include "TRandom3.h"

class ParameterGenerator {

public:
   ParameterGenerator ();
   ~ParameterGenerator();

   float* fire();
   //float fire();

private:
   TFile* f1;
   TTree* tree1;
   float orKEnergy;
   float kEnergy;
   float pTime;
   float pAngle;
   int pID;
   int isOrint;
   //float energy;
   //float count;
   int tracker;
   int numEntries;
   TRandom3 generator;

   //TH1F* h1;

};
#endif
