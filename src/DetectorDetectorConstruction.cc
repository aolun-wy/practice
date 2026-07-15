//

#include "DetectorDetectorConstruction.hh"
#include "DetectorConstructionMessenger.hh"

#include "G4RunManager.hh"
#include "G4RegionStore.hh"
#include "G4Material.hh"
#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4Sphere.hh"
#include "G4LogicalVolume.hh"
#include "G4ThreeVector.hh"
#include "G4PVPlacement.hh"
#include "G4SimpleRunge.hh"
#include "G4SubtractionSolid.hh"
#include "G4RotationMatrix.hh"
#include "G4NistManager.hh"
#include "G4Trap.hh"
#include "globals.hh"
#include <stdio.h>

DetectorDetectorConstruction::DetectorDetectorConstruction()
 :  world_log(0),
    world_phys(0)
{
  shieldThick = 1*cm;  //dummy value.
  detectorMessenger = new DetectorConstructionMessenger(this);
}

DetectorDetectorConstruction::~DetectorDetectorConstruction()
{
  delete detectorMessenger;
}

G4VPhysicalVolume* DetectorDetectorConstruction::Construct()
{

  //------------------------------------------------------ materials

  int nel ;
  G4double a;  // atomic mass
  G4double z;  // atomic number
  G4double density;
   
  G4Element* elN  = new G4Element("Nitrogen", "N", z=7., a=14.01*g/mole);
  G4Element* elO  = new G4Element("Oxygen"  , "O", z=8., a=16.00*g/mole);

  /*Au = 
  new G4Material("Gold", z= 79., a= 196.97*g/mole, density= 19.3*g/cm3);*/

  G4Material* Al = 
  new G4Material("Aluminum", z= 13., a= 26.98*g/mole, density= 2.375*g/cm3);

  G4Material* Pb = 
  new G4Material("Lead", z= 82., a= 207.2*g/mole, density= 11.34*g/cm3);

  /*G4Material* Fe = 
  new G4Material("Iron", z= 26., a= 55.845*g/mole, density= 7.874*g/cm3);*/

  G4Material* Cu = 
  new G4Material("Copper", z= 29., a= 63.546*g/mole, density= 8.94*g/cm3);

  G4Material* Ti = 
  new G4Material("Titanium", z= 22., a= 47.867*g/mole, density= 4.506*g/cm3);

  G4Material* Sn = 
  new G4Material("Tin", z= 50., a= 118.710*g/mole, density= 7.365*g/cm3);


//"Dummy" materials to test whether materials are source of glitch.
  /*G4Material* Pb = new G4Material("Lead", density= pow(10., -20.)*mg/cm3, nel=2);
  Pb->AddElement(elN, 70*perCent);
  Pb->AddElement(elO, 30*perCent);

  G4Material* Fe = new G4Material("Iron", density= pow(10., -20.)*mg/cm3, nel=2);
  Fe->AddElement(elN, 70*perCent);
  Fe->AddElement(elO, 30*perCent);*/

  //Vacuum:  set as low-density air.
  G4Material* Vacuum = new G4Material("Vacuum", density= pow(10., -20.)*mg/cm3, nel=2);
  Vacuum->AddElement(elN, 70*perCent);
  Vacuum->AddElement(elO, 30*perCent);

  G4NistManager* man = G4NistManager::Instance();
  G4Material* PolyEth = man->FindOrBuildMaterial("G4_POLYETHYLENE");
  G4Material* Mylar  = man->FindOrBuildMaterial("G4_Mylar");  //Placeholder.  Will get better estimate of
  //image plate composition later



  //------------------------------------------------------ volumes

  //------------------------------ experimental hall (world volume)
  //------------------------------ beam line along z axis

  G4double world_x = 3.0*m;
  G4double world_y = 3.0*m;
  G4double world_z = 3.0*m;
  G4Box* world_box = new G4Box("world",world_x,world_y,world_z);
  world_log = new G4LogicalVolume(world_box, Vacuum,"world_log",0,0,0);
  world_phys = new G4PVPlacement(0,G4ThreeVector(),
                                      world_log,"world",0,false,0);

  //Geant4 does provided value in BOTH directions for box, not half on each side.
  //Group similar plates together.
  G4double crossx = 2.5*cm;
  G4double crossy = 2.5*cm;//half-lengths
  G4double HDPEThick = 0.0762*cm;
  G4Box* HDPE = new G4Box("HDPE",crossx, crossy, HDPEThick/2);
  HDPE_log  = new G4LogicalVolume(HDPE, PolyEth,"HDPE_log",0,0,0);
  HDPE_phys [0] = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.1016*cm + HDPEThick/2), HDPE_log,"HDPE plate",world_log,false,0);
  HDPE_phys [1] = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.2243*cm + HDPEThick/2), HDPE_log,"HDPE plate",world_log,false,0);
  HDPE_phys [2] = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.3894*cm + HDPEThick/2), HDPE_log,"HDPE plate",world_log,false,0);
  HDPE_phys [3] = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.5121*cm + HDPEThick/2), HDPE_log,"HDPE plate",world_log,false,0);
  HDPE_phys [4] = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.6695*cm + HDPEThick/2), HDPE_log,"HDPE plate",world_log,false,0);
  HDPE_phys [5] = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.7922*cm + HDPEThick/2), HDPE_log,"HDPE plate",world_log,false,0);
  HDPE_phys [6] = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.9776*cm + HDPEThick/2), HDPE_log,"HDPE plate",world_log,false,0);
  HDPE_phys [7] = new G4PVPlacement(0, G4ThreeVector(0., 0., 1.1003*cm + HDPEThick/2), HDPE_log,"HDPE plate",world_log,false,0);
  HDPE_phys [8] = new G4PVPlacement(0, G4ThreeVector(0., 0., 1.2832*cm + HDPEThick/2), HDPE_log,"HDPE plate",world_log,false,0);
  HDPE_phys [9] = new G4PVPlacement(0, G4ThreeVector(0., 0., 1.4059*cm + HDPEThick/2), HDPE_log,"HDPE plate",world_log,false,0);
  HDPE_phys [10] = new G4PVPlacement(0, G4ThreeVector(0., 0., 1.8021*cm + HDPEThick/2), HDPE_log,"HDPE plate",world_log,false,0);
  HDPE_phys [11] = new G4PVPlacement(0, G4ThreeVector(0., 0., 1.9248*cm + HDPEThick/2), HDPE_log,"HDPE plate",world_log,false,0);
  HDPE_phys [12] = new G4PVPlacement(0, G4ThreeVector(0., 0., 2.5344*cm + HDPEThick/2), HDPE_log,"HDPE plate",world_log,false,0);
  HDPE_phys [13] = new G4PVPlacement(0, G4ThreeVector(0., 0., 2.6571*cm + HDPEThick/2), HDPE_log,"HDPE plate",world_log,false,0);


  G4double IPActiveThick = 0.028702*cm;
  G4Box* IPActive = new G4Box("IPActive",crossx, crossy, IPActiveThick/2);
  IPActive_log  = new G4LogicalVolume(IPActive, Mylar,"IPActive_log",0,0,0);
  IPActive_phys [0] = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.1778*cm + IPActiveThick/2), IPActive_log,"IPActive plate",world_log,false,0);
  IPActive_phys [1] = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.4656*cm + IPActiveThick/2), IPActive_log,"IPActive plate",world_log,false,0);
  IPActive_phys [2] = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.7454*cm + IPActiveThick/2), IPActive_log,"IPActive plate",world_log,false,0);
  IPActive_phys [3] = new G4PVPlacement(0, G4ThreeVector(0., 0., 1.0538*cm + IPActiveThick/2), IPActive_log,"IPActive plate",world_log,false,0);
  IPActive_phys [4] = new G4PVPlacement(0, G4ThreeVector(0., 0., 1.3594*cm + IPActiveThick/2), IPActive_log,"IPActive plate",world_log,false,0);
  IPActive_phys [5] = new G4PVPlacement(0, G4ThreeVector(0., 0., 1.8783*cm + IPActiveThick/2), IPActive_log,"IPActive plate",world_log,false,0);
  IPActive_phys [6] = new G4PVPlacement(0, G4ThreeVector(0., 0., 2.6106*cm + IPActiveThick/2), IPActive_log,"IPActive plate",world_log,false,0);


  G4double IPSubstrateThick = 0.01778*cm;
  G4Box* IPSubstrate = new G4Box("IPSubstrate",crossx, crossy, IPSubstrateThick/2);
  IPSubstrate_log  = new G4LogicalVolume(IPSubstrate, Mylar,"IPSubstrate_log",0,0,0);
  IPSubstrate_phys [0] = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.2065*cm + IPSubstrateThick/2), IPSubstrate_log,"IPSubstrate plate",world_log,false,0);
  IPSubstrate_phys [1] = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.4943*cm + IPSubstrateThick/2), IPSubstrate_log,"IPSubstrate plate",world_log,false,0);
  IPSubstrate_phys [2] = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.7744*cm + IPSubstrateThick/2), IPSubstrate_log,"IPSubstrate plate",world_log,false,0);
  IPSubstrate_phys [3] = new G4PVPlacement(0, G4ThreeVector(0., 0., 1.0825*cm + IPSubstrateThick/2), IPSubstrate_log,"IPSubstrate plate",world_log,false,0);
  IPSubstrate_phys [4] = new G4PVPlacement(0, G4ThreeVector(0., 0., 1.3881*cm + IPSubstrateThick/2), IPSubstrate_log,"IPSubstrate plate",world_log,false,0);
  IPSubstrate_phys [5] = new G4PVPlacement(0, G4ThreeVector(0., 0., 1.9070*cm + IPSubstrateThick/2), IPSubstrate_log,"IPSubstrate plate",world_log,false,0);
  IPSubstrate_phys [6] = new G4PVPlacement(0, G4ThreeVector(0., 0., 2.6393*cm + IPSubstrateThick/2), IPSubstrate_log,"IPSubstrate plate",world_log,false,0);

  G4double AlThick = 0.1016*cm;
  G4Box* AlBox = new G4Box("AlBox",crossx, crossy, AlThick/2);
  AlBox_log  = new G4LogicalVolume(AlBox, Al,"AlBox_log",0,0,0);
  AlBox_phys = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.*cm + AlThick/2), AlBox_log,"Al plate",world_log,false,0);

  G4double TiThick = 0.0889*cm;
  G4Box* TiBox = new G4Box("TiBox",crossx, crossy, TiThick/2);
  TiBox_log  = new G4LogicalVolume(TiBox, Ti,"TiBox_log",0,0,0);
  TiBox_phys = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.3005*cm + TiThick/2), TiBox_log,"Ti plate",world_log,false,0);

  G4double SnThick = 0.08128*cm;
  G4Box* SnBox = new G4Box("SnBox",crossx, crossy, SnThick/2);
  SnBox_log  = new G4LogicalVolume(SnBox, Sn,"SnBox_log",0,0,0);
  SnBox_phys = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.5883*cm + SnThick/2), SnBox_log,"Sn plate",world_log,false,0);

  G4double CuThick = 0.10922*cm;
  G4Box* CuBox = new G4Box("CuBox",crossx, crossy, CuThick/2);
  CuBox_log  = new G4LogicalVolume(CuBox, Cu,"CuBox_log",0,0,0);
  CuBox_phys = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.8684*cm + CuThick/2), CuBox_log,"Cu plate",world_log,false,0);

  G4double PbThick1 = 0.10668*cm;
  G4Box* PbBox1 = new G4Box("PbBox1",crossx, crossy, PbThick1/2);
  PbBox1_log  = new G4LogicalVolume(PbBox1, Pb,"PbBox1_log",0,0,0);
  AlBox_phys = new G4PVPlacement(0, G4ThreeVector(0., 0., 1.1765*cm + PbThick1/2), PbBox1_log,"Pb plate 1",world_log,false,0);

  G4double PbThick2 = 0.32004*cm;
  G4Box* PbBox2 = new G4Box("PbBox2",crossx, crossy, PbThick2/2);
  PbBox2_log  = new G4LogicalVolume(PbBox2, Pb,"PbBox2_log",0,0,0);
  PbBox2_phys = new G4PVPlacement(0, G4ThreeVector(0., 0., 1.4821*cm + PbThick2/2), PbBox2_log,"Pb plate 2",world_log,false,0);

  G4double PbThick3 = 0.5334*cm;
  G4Box* PbBox3 = new G4Box("PbBox3",crossx, crossy, PbThick3/2);
  PbBox3_log  = new G4LogicalVolume(PbBox3, Pb,"PbBox3_log",0,0,0);
  PbBox3_phys = new G4PVPlacement(0, G4ThreeVector(0., 0., 2.0010*cm + PbThick3/2), PbBox3_log,"Pb plate 3",world_log,false,0);

  return world_phys;
}
