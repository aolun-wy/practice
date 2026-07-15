# $Id: GNUmakefile,v 1.1 1999/01/07 16:05:42 gunter Exp $
# --------------------------------------------------------------
# GNUmakefile for examples module.  Gabriele Cosmo, 06/04/98.
# --------------------------------------------------------------

name := FSSDetector
G4TARGET := $(name)
G4EXLIB := true

.PHONY: all
all: lib bin

include $(G4INSTALL)/config/binmake.gmk

CXXFLAGS  := -W -Wall -ansi -pedantic -Wno-non-virtual-dtor -Wno-long-long
CXXFLAGS  += -Wwrite-strings -Wpointer-arith -Woverloaded-virtual -pipe
CXXFLAGS  += -DDBMDR
CXXFLAGS  += -DG4FLAG
CXXFLAGS  += -DFDCHISTOSDETAIL
CXXFLAGS  += -DFDCANGLES 
CXXFLAGS  += -DONLYEVENTHISTOS
#CXXFLAGS  += -DVOXELEDEPFINE
#CXXFLAGS  += -DMDRPOINTSOURCE

# Root (exlude libNew and libpthread from library list)
ROOTINC       = -I$(ROOTSYS)/include
#
#ROOTLIBS      = $(shell $(ROOTSYS)/bin/root-config --libs) -lMinuit -lHtml
ROOTLIBS      = $(shell $(ROOTSYS)/bin/root-config --libs) 
ROOTLIBS      := $(filter-out -lNew,$(ROOTLIBS))
ROOTLIBS      := $(filter-out -lpthread,$(ROOTLIBS))
#
# # Extra flags for G4
#
CPPFLAGS += $(ROOTINC)
#
LDLIBS   += $(ROOTLIBS)
CXXFLAGS += -DELECTRONEEDL
CXXFLAGS += -DPOSITRONEEDL
CXXFLAGS += -DGAMMAEEDL
