/*Random generator using a ROOT histogram and ROOT's GetRandom method
  to generate an angular distribution.
*/

#include "ParameterGenerator.hh"
#include <string.h>
#include <stdio.h>

  //Energy:  particle (total) energy
  //
  ParameterGenerator::ParameterGenerator () {

   //Alternate method:  Assume we have a tree containing the electron data.
   
   //f1 = new TFile("Sr90.root");
   f1 = new TFile("1mm16MeVMono.root");
   //define tree & branch vars in .hh file.  Also tracker & numEntries.  They'll be needed in fire().
   tree1 = (TTree*)f1->Get("Tree");


   tree1->SetBranchAddress("orKEnergy", &orKEnergy);  
   tree1->SetBranchAddress("kEnergy", &kEnergy);
   //tree1->SetBranchAddress("count", &count);
   //tree1->SetBranchAddress("energy", &energy);
   tree1->SetBranchAddress("pTime", &pTime);
   tree1->SetBranchAddress("pAngle", &pAngle);
   tree1->SetBranchAddress("pID", &pID);
   tree1->SetBranchAddress("isOrint", &isOrint);

   //h1 = new TH1F("RandHist", "Rand", 1000, 0, 3);

   numEntries = (Int_t)tree1->GetEntries();
   tracker = 0;

   //Create the histogram in a readable format.
   /*for(int i = 0; i < numEntries; i++){
     tree1->GetEntry(i);
     h1->Fill(energy/1000, count);//Need in MeV.
   }*/

   }

   ParameterGenerator::~ParameterGenerator() {
     delete tree1;
     f1->Close();
   }

   float* ParameterGenerator::fire(){
   //float ParameterGenerator::fire(){
   static float* fireval = new float[6];
   //float fireval;

  //New method.  Shoot each particle multiple times:  cycle through tree.
  //Try to incorporate angle information:  test processing time.
  if(tracker < numEntries){
    tree1->GetEntry(tracker);
    //printf("momentum = %f", xmom());
    float fire[6] = {orKEnergy, kEnergy, pTime, pID, pAngle, isOrint};
    for(int i = 0; i < 5; i++){
	fireval[i] = fire[i];
    }
    tracker++;
  }
  else{
    tracker = 0;
    tree1->GetEntry(tracker);
    float fire[6] = {orKEnergy, kEnergy, pTime, pID, pAngle, isOrint};
    for(int i = 0; i < 5; i++){
	fireval[i] = fire[i];
    }
    tracker++;
  }

    //Now we can just pull a random value according to the histogram.
    //fireval = h1->GetRandom();
    return fireval;
   }
