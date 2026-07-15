#include <string.h>
//
//

#ifndef DetectorDetectorConstruction_H
#define DetectorDetectorConstruction_H 1

class G4LogicalVolume;
class G4VPhysicalVolume;
class G4Material;
//class DetectorHistos

#include "G4VUserDetectorConstruction.hh"
#include "G4RegionStore.hh"
#include "G4EqMagElectricField.hh"
//#include "G4UniformElectricField.hh"
//#include "G4UniformMagField.hh"
#include "DetectorField.hh"
#include "G4FieldManager.hh"
#include "G4MagIntegratorStepper.hh"
#include "G4MagIntegratorDriver.hh"
#include "G4ChordFinder.hh"
#include "G4HelixExplicitEuler.hh"
//#include "G4SimpleRunge.hh"
#include "G4Mag_UsualEqRhs.hh"

class DetectorConstructionMessenger;
class DetectorDetectorConstruction : public G4VUserDetectorConstruction
{
  public:

    DetectorDetectorConstruction();
    ~DetectorDetectorConstruction();

    //void SetShieldThickness(G4double);
    //void SetNumberLayers(int);


    G4VPhysicalVolume* Construct();

  private:
    
    // Logical volumes
    //
    G4LogicalVolume* world_log;
    G4LogicalVolume* HDPE_log;
    G4LogicalVolume* IPActive_log;
    G4LogicalVolume* IPSubstrate_log;
    G4LogicalVolume* AlBox_log;
    G4LogicalVolume* TiBox_log;
    G4LogicalVolume* SnBox_log;
    G4LogicalVolume* CuBox_log;
    G4LogicalVolume* PbBox1_log;
    G4LogicalVolume* PbBox2_log;
    G4LogicalVolume* PbBox3_log;


    // Physical volumes
    //
    G4VPhysicalVolume* world_phys;
    G4VPhysicalVolume* HDPE_phys [14];
    G4VPhysicalVolume* IPActive_phys [7];
    G4VPhysicalVolume* IPSubstrate_phys [7];
    G4VPhysicalVolume* AlBox_phys;
    G4VPhysicalVolume* TiBox_phys;
    G4VPhysicalVolume* SnBox_phys;
    G4VPhysicalVolume* CuBox_phys;
    G4VPhysicalVolume* PbBox1_phys;
    G4VPhysicalVolume* PbBox2_phys;
    G4VPhysicalVolume* PbBox3_phys;


    //materials and such.
    G4Material* Au;

    //Electric field variables.
    DetectorField*        fEMfield;
    //G4MagneticField*        fEMfield2;
    //G4EqMagElectricField*   fEquation;
    G4Mag_UsualEqRhs*		fEquation;
    //G4Mag_UsualEqRhs*		fEquation2;
    //G4EqMagElectricField*   fEquation2;
    G4MagIntegratorStepper* fStepper;
    //G4MagIntegratorStepper* fStepper2;
    G4MagInt_Driver*  	    fIntgrDriver;
    //G4MagInt_Driver*  	    fIntgrDriver2;
    G4FieldManager*         localFieldMgr;
    //G4FieldManager*         localFieldMgr2;
    G4double                fMinStep;
    G4ChordFinder*          fChordFinder;
    //G4ChordFinder*          fChordFinder2;


    G4double shieldThick;
    G4double infrontl1;
    G4double infrontl2;
    G4double infrontThick;
    G4double intopl2;

    int nLayers;

    DetectorConstructionMessenger* detectorMessenger;

};

#endif

