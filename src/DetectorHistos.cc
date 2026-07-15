#include "TH1F.h"
#include "TFile.h"
#include "TTree.h"
#include "DetectorHistos.hh"
#include "DetectorHistosMessenger.hh"
#include <stdio.h>
#include <string.h>
#include <iostream>
#include <fstream>

  DetectorHistos::DetectorHistos () {
      //outputFileName = fname; 
      //outFile = new TFile ( outputFileName, "RECREATE" ) ;
	//printf("HHHHEEEEELLLLOOOOO");

      //Initialize everything.  Gamma functionality is a (near) copy of positron.  Electron lacks some functions.
      //see DetectorSteppingAction, where they are filled, for explanations of some of the histograms.
      detectorHistosMessenger = new DetectorHistosMessenger(this);


   }
   DetectorHistos::~DetectorHistos() {
     delete detectorHistosMessenger;
   }

   void DetectorHistos::write(){

     tree->Write();


      ofstream datafile (outputFileName + ".txt");
      if(datafile.is_open()){

	datafile << "Filler Text\n";
	datafile.close();
      }

      outFile->Close();
   }

   void DetectorHistos::SetFileName(G4String name){
      outputFileName = name;
      //delete outFile;
      //outFile->Close();
      //TFile* outFile;
      outFile = new TFile( outputFileName, "RECREATE");

      zPos = 0;
      yPos = 0;
      xPos = 0;
      isOriginal = TRUE;
      isOrint = 1;
      kEnergy = 0;
      pID = 0;
      isActiveLayer = 0;

      //Note this must be called.  Should constructor call some "default" for this rather than detector?

      tree = new TTree("Tree", "Master Data Set");
      tree->Branch("zPos", &zPos, "zPos/F");
      tree->Branch("yPos", &yPos, "yPos/F");
      tree->Branch("xPos", &xPos, "xPos/F");
      tree->Branch("isOrint", &isOrint, "isOriginal/I");
      tree->Branch("kEnergy", &kEnergy, "kEnergy/F");
      tree->Branch("pID", &pID, "pID/I");
   }

   void DetectorHistos::WriteAndReset(){
      write();

   }

   void DetectorHistos::SetGeneratorAction(DetectorPrimaryGeneratorAction* action){
      detectorAction = action;
   }
