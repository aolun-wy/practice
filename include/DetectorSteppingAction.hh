#ifndef DetectorSteppingAction_h
#define DetectorSteppingAction_h 1

#include <string.h>
#include "G4UserSteppingAction.hh"
#include "DetectorHistos.hh"

//==============================================================================
//
//==============================================================================
class DetectorSteppingAction : public G4UserSteppingAction
{
  public:
    DetectorHistos* histos ;
    DetectorSteppingAction( DetectorHistos* his );
   ~DetectorSteppingAction();

    void UserSteppingAction(const G4Step*);
};
#endif
