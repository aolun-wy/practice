//
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include <string.h>
#include "globals.hh"
#include "DetectorPhysicsList.hh"
#include "G4Region.hh"
#include "G4RegionStore.hh"
#include "G4ProcessManager.hh"
#include "G4ParticleTypes.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

DetectorPhysicsList::DetectorPhysicsList():  G4VUserPhysicsList()
{
  defaultCutValue = 1.0*mm;
   SetVerboseLevel(1);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

DetectorPhysicsList::~DetectorPhysicsList()
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorPhysicsList::ConstructParticle()
{
  // In this method, static member functions should be called
  // for all particles which you want to use.
  // This ensures that objects of these particle types will be
  // created in the program. 

  ConstructBosons();
  ConstructLeptons();
  ConstructMesons();
  ConstructBaryons();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorPhysicsList::ConstructBosons()
{
  // pseudo-particles
  G4Geantino::GeantinoDefinition();
  G4ChargedGeantino::ChargedGeantinoDefinition();

  // gamma
  G4Gamma::GammaDefinition();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorPhysicsList::ConstructLeptons()
{
  // leptons
  //  e+/-
  G4Electron::ElectronDefinition();
  G4Positron::PositronDefinition();
  // mu+/-
  G4MuonPlus::MuonPlusDefinition();
  G4MuonMinus::MuonMinusDefinition();
  // nu_e
  G4NeutrinoE::NeutrinoEDefinition();
  G4AntiNeutrinoE::AntiNeutrinoEDefinition();
  // nu_mu
  G4NeutrinoMu::NeutrinoMuDefinition();
  G4AntiNeutrinoMu::AntiNeutrinoMuDefinition();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorPhysicsList::ConstructMesons()
{
  //  mesons
  //    light mesons
  G4PionPlus::PionPlusDefinition();
  G4PionMinus::PionMinusDefinition();
  G4PionZero::PionZeroDefinition();
  G4Eta::EtaDefinition();
  G4EtaPrime::EtaPrimeDefinition();
  G4KaonPlus::KaonPlusDefinition();
  G4KaonMinus::KaonMinusDefinition();
  G4KaonZero::KaonZeroDefinition();
  G4AntiKaonZero::AntiKaonZeroDefinition();
  G4KaonZeroLong::KaonZeroLongDefinition();
  G4KaonZeroShort::KaonZeroShortDefinition();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorPhysicsList::ConstructBaryons()
{
  //  barions
  G4Proton::ProtonDefinition();
  G4AntiProton::AntiProtonDefinition();

  G4Neutron::NeutronDefinition();
  G4AntiNeutron::AntiNeutronDefinition();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorPhysicsList::ConstructProcess()
{
  AddTransportation();
  ConstructEM();
  ConstructGeneral();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "G4ComptonScattering.hh"
#include "G4LivermoreComptonModel.hh"
#include "G4PenelopeComptonModel.hh"
//#include "G4LowEnergyCompton.hh"
#include "G4GammaConversion.hh"
#include "G4PenelopeGammaConversionModel.hh"
#include "G4LivermoreGammaConversionModel.hh"
//#include "G4LowEnergyGammaConversion.hh"
#include "G4PhotoElectricEffect.hh"
#include "G4PenelopePhotoElectricModel.hh"
#include "G4LivermorePhotoElectricModel.hh"
//#include "G4LowEnergyPhotoElectric.hh"
//#include "G4LowEnergyRayleigh.hh"
#include "G4RayleighScattering.hh"
#include "G4LivermoreRayleighModel.hh"
#include "G4PenelopeRayleighModel.hh"

#include "G4eMultipleScattering.hh"
#include "G4MuMultipleScattering.hh"
#include "G4hMultipleScattering.hh"

#include "G4eIonisation.hh"
#include "G4eBremsstrahlung.hh"
#include "G4eBremsstrahlungModel.hh"
#include "G4eplusAnnihilation.hh"
#include "G4PenelopeIonisationModel.hh"
#include "G4PenelopeBremsstrahlungModel.hh"
#include "G4PenelopeAnnihilationModel.hh"
//#include "G4LowEnergyIonisation.hh"
//#include "G4LowEnergyBremsstrahlung.hh"
#include "G4LivermoreIonisationModel.hh"
#include "G4LivermoreBremsstrahlungModel.hh"

#include "G4MuIonisation.hh"
#include "G4MuBremsstrahlung.hh"
#include "G4MuPairProduction.hh"

#include "G4hIonisation.hh"

#include "G4StepLimiter.hh"
#include "G4UserSpecialCuts.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorPhysicsList::ConstructEM()
{
  theParticleIterator->reset();
  while( (*theParticleIterator)() ){
    G4ParticleDefinition* particle = theParticleIterator->value();
    G4ProcessManager* pmanager = particle->GetProcessManager();
    G4String particleName = particle->GetParticleName();
     
    if (particleName == "gamma") {
      // gamma         
	//G4LowEnergyCompton* comp = new G4LowEnergyCompton();
//#ifndef GAMMAEEDL
	G4ComptonScattering* comp = new G4ComptonScattering();
	G4GammaConversion* con = new G4GammaConversion();
	G4PhotoElectricEffect* photo = new G4PhotoElectricEffect();
#ifdef GAMMAPENELOPE
	comp->SetModel(new G4PenelopeComptonModel());
	con->SetModel(new G4PenelopeGammaConversionModel());
	photo->SetModel(new G4PenelopePhotoElectricModel());
	G4RayleighScattering* ray = new G4RayleighScattering();
	ray->SetModel(new G4PenelopeRayleighModel());
        pmanager->AddDiscreteProcess(ray);
#endif
//#endif
#ifdef GAMMAEEDL
	comp->SetModel(new G4LivermoreComptonModel());
	/*G4LowEnergyCompton* comp = new G4LowEnergyCompton();
	G4LowEnergyGammaConversion* con = new G4LowEnergyGammaConversion();
	G4LowEnergyPhotoElectric* photo = new G4LowEnergyPhotoElectric();*/
	//photo->ActivateAuger(true);
	//G4LowEnergyRayleigh* ray = new G4LowEnergyRayleigh();
	con->SetModel(new G4LivermoreGammaConversionModel());
	photo->SetModel(new G4LivermorePhotoElectricModel());
	//photo->ActivateAuger(true);
        //Livermore is default for Rayleigh scattering.
	G4RayleighScattering* ray = new G4RayleighScattering();
	ray->SetModel(new G4LivermoreRayleighModel);
        pmanager->AddDiscreteProcess(ray);
        
#endif

      pmanager->AddDiscreteProcess(con);
      pmanager->AddDiscreteProcess(photo);
      pmanager->AddDiscreteProcess(comp);
      
    } else if (particleName == "e-") {
      //electron
      pmanager->AddProcess(new G4eMultipleScattering,-1, 1,1);
      G4eIonisation* ione = new G4eIonisation();
      G4eBremsstrahlung* breme = new G4eBremsstrahlung();
      //breme->SetEmModel(new G4eBremsstrahlungModel());
 
#ifdef ELECTRONEEDL
      //G4LowEnergyIonisation* ione = new G4LowEnergyIonisation();
      ione->SetEmModel(new G4LivermoreIonisationModel());
      //ione->ActivateAuger(true);
      //G4LowEnergyBremsstrahlung* breme = new G4LowEnergyBremsstrahlung();
      breme->SetEmModel(new G4LivermoreBremsstrahlungModel());
#endif
    
#ifdef ELECTRONPENELOPE
        //G4eIonisation* ioni = new G4eIonisation();
	ione->SetEmModel(new G4PenelopeIonisationModel());
	//ione->ActivateAuger(true);
	//G4PenelopeBremsstrahlung* brem = new G4PenelopeBremsstrahlung();
	//G4eBremsstrahlung* brem = new G4eBremsstrahlung();
	//G4PenelopeBremsstrahlungModel* bremModel = new G4PenelopeBremsstrahlungModel();
	breme->SetEmModel(new G4PenelopeBremsstrahlungModel());
	//pmanager->AddProcess(new G4StepLimiter,       -1,-1,4);
#endif

      pmanager -> AddProcess(ione, -1, 2,2);
      pmanager -> AddProcess(breme, -1,-1,3); 

    } else if (particleName == "e+") {
      //positron
      pmanager->AddProcess(new G4eMultipleScattering,-1, 1,1);

      G4eIonisation* ionp = new G4eIonisation();
      G4eBremsstrahlung* bremp = new G4eBremsstrahlung();
      G4eplusAnnihilation* anni = new G4eplusAnnihilation();

/*#ifdef POSITRONSTANDARD
      pmanager->AddProcess(new G4eIonisation,       -1, 2,2);
      pmanager->AddProcess(new G4eBremsstrahlung,   -1, 3,3);
      pmanager->AddProcess(new G4eplusAnnihilation,  0,-1,4);
#endif*/
#ifdef POSITRONEEDL
      //The Livermore models don't actually work with positrons now.
      //There is no Livermore Annhiliation Model.
      //Specifically, Livermore models work ONLY with electrons.
      //G4LowEnergyIonisation* ion = new G4LowEnergyIonisation();
      //ionp->SetEmModel(new G4LivermoreIonisationModel());
      //ionp->ActivateAuger(true);
      //bremp->SetEmModel(new G4LivermoreBremsstrahlungModel());
      //anni->SetModel(new G4LivermoreeplusAnnihilationModel());
      //pmanager -> AddProcess(ion,    -1, 2,2);
      //G4LowEnergyBremsstrahlung* brem = new G4LowEnergyBremsstrahlung();
      //pmanager -> AddProcess(brem,-1, -1,3);
      //pmanager->AddProcess(new G4eplusAnnihilation,  0,-1,4);
#endif
#ifdef POSITRONPENELOPE
	  //G4eIonisation* ioni = new G4eIonisation();
	  ionp->SetEmModel(new G4PenelopeIonisationModel());
	  //G4PenelopeBremsstrahlung* brem = new G4PenelopeBremsstrahlung();
	  //G4eBremsstrahlung* brem = new G4eBremsstrahlung();
	  bremp->SetEmModel(new G4PenelopeBremsstrahlungModel());
	  //G4eplusAnnihilation* anni = new G4eplusAnnihilation();
	  anni->SetModel(new G4PenelopeAnnihilationModel());
	  //pmanager->AddProcess(new G4StepLimiter,       -1,-1,5); 
#endif
      pmanager -> AddProcess(ionp,    -1, 2,2);
      pmanager -> AddProcess(bremp,-1,-1,3);  
      pmanager -> AddProcess(anni,   0,-1,4); 


    } else if( particleName == "mu+" || 
               particleName == "mu-"    ) {
      //muon  
      pmanager->AddProcess(new G4MuMultipleScattering,-1, 1,1);
      pmanager->AddProcess(new G4MuIonisation,      -1, 2,2);
      pmanager->AddProcess(new G4MuBremsstrahlung,  -1, 3,3);
      pmanager->AddProcess(new G4MuPairProduction,  -1, 4,4);       
     
    } else if ((!particle->IsShortLived()) &&
	       (particle->GetPDGCharge() != 0.0) && 
	       (particle->GetParticleName() != "chargedgeantino")) {
      //all others charged particles except geantino
      pmanager->AddProcess(new G4hMultipleScattering,-1, 1,1);
      pmanager->AddProcess(new G4hIonisation,       -1, 2,2);
      //step limit
      pmanager->AddProcess(new G4StepLimiter,       -1,-1,3);         
      ///pmanager->AddProcess(new G4UserSpecialCuts,   -1,-1,4);  
    }
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "G4Decay.hh"
void DetectorPhysicsList::ConstructGeneral()
{
  // Add Decay Process
  G4Decay* theDecayProcess = new G4Decay();
  theParticleIterator->reset();
  while( (*theParticleIterator)() ){
    G4ParticleDefinition* particle = theParticleIterator->value();
    G4ProcessManager* pmanager = particle->GetProcessManager();
    if (theDecayProcess->IsApplicable(*particle)) { 
      pmanager ->AddProcess(theDecayProcess);
      // set ordering for PostStepDoIt and AtRestDoIt
      pmanager ->SetProcessOrdering(theDecayProcess, idxPostStep);
      pmanager ->SetProcessOrdering(theDecayProcess, idxAtRest);
    }
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorPhysicsList::SetCuts()
{
  //G4VUserPhysicsList::SetCutsWithDefault method sets 
  //the default cut value for all particle types 
  //
  SetCutsWithDefault();
     
  G4double lowlimit=10*keV;
  G4ProductionCutsTable::GetProductionCutsTable() ->SetEnergyRange(lowlimit, 100.*GeV);

  if (verboseLevel>0) DumpCutValuesTable();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

