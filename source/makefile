# Project: Evolution von Vertex und Pixelshadern
# Makefile created by Dev-C++ 4.9.8.7

CPP  = g++
CC   = gcc
OBJ  = ../obj/Datatypes.o ../obj/FrameWindow.o ../obj/GlutWrapper.o ../obj/Main.o ../obj/TextureManager.o ../obj/ShaderWindow.o  ../obj/Ltga.o ../obj/Operators.o ../obj/Syntax.o ../obj/Operator.o ../obj/Parameter.o ../obj/Parameters.o ../obj/Evolution.o ../obj/GA1DArrayGenome.o ../obj/GABaseGA.o ../obj/GAGenome.o ../obj/GAParameter.o ../obj/GAPopulation.o ../obj/garandom.o ../obj/GASimpleGA.o ../obj/GAStatistics.o ../obj/gaerror.o ../obj/GASelector.o ../obj/GAAllele.o ../obj/GAScaling.o ../obj/GuiElement.o ../obj/GuiBox.o ../obj/GuiSlider.o ../obj/GuiInput.o ../obj/GuiButton.o ../obj/GuiText.o ../obj/CgShaderWindow.o ../obj/Logger.o
LIBS = /usr/lib/libglut.so -lGL ../lib/linux/libCg.so ../lib/linux/libCgGL.so ../lib/linux/libcslxml.a 
INCS =  -I"../include/CXML"  -I"../include" -I/usr/X11R6/include
LIB_PATH = /HOME/magus/praktikum_evovs/lib/linux/
BIN  = ../bin/evovs
CXXFLAGS = $(INCS) 
CFLAGS = $(INCS) 
OLD_LD_LIBRARY_PATH = $(LD_LIBRARY_PATH)

.PHONY: all all-before all-after clean clean-custom

all: $(BIN)


clean: clean-custom
	rm -f $(OBJ) $(BIN)

$(BIN): $(OBJ)
	$(CPP) $(OBJ) -o "$(BIN)" $(LIBS)

../obj/Datatypes.o: Datatypes.cpp
	$(CPP) -c Datatypes.cpp -o ../obj/Datatypes.o $(CXXFLAGS)

../obj/FrameWindow.o: FrameWindow.cpp
	$(CPP) -c FrameWindow.cpp -o ../obj/FrameWindow.o $(CXXFLAGS)

../obj/GlutWrapper.o: GlutWrapper.cpp
	$(CPP) -c GlutWrapper.cpp -o ../obj/GlutWrapper.o $(CXXFLAGS)

../obj/Main.o: Main.cpp
	$(CPP) -c Main.cpp -o ../obj/Main.o $(CXXFLAGS)

../obj/TextureManager.o: TextureManager.cpp
	$(CPP) -c TextureManager.cpp -o ../obj/TextureManager.o $(CXXFLAGS)

../obj/ShaderWindow.o: ShaderWindow.cpp
	$(CPP) -c ShaderWindow.cpp -o ../obj/ShaderWindow.o $(CXXFLAGS)

../obj/Ltga.o: Ltga.cpp
	$(CPP) -c Ltga.cpp -o ../obj/Ltga.o $(CXXFLAGS)

../obj/Operators.o: Operators.cpp
	$(CPP) -c Operators.cpp -o ../obj/Operators.o $(CXXFLAGS)

../obj/Syntax.o: Syntax.cpp
	$(CPP) -c Syntax.cpp -o ../obj/Syntax.o $(CXXFLAGS)

../obj/Operator.o: Operator.cpp
	$(CPP) -c Operator.cpp -o ../obj/Operator.o $(CXXFLAGS)

../obj/Parameter.o: Parameter.cpp
	$(CPP) -c Parameter.cpp -o ../obj/Parameter.o $(CXXFLAGS)

../obj/Parameters.o: Parameters.cpp
	$(CPP) -c Parameters.cpp -o ../obj/Parameters.o $(CXXFLAGS)

../obj/Evolution.o: Evolution.cpp
	$(CPP) -c Evolution.cpp -o ../obj/Evolution.o $(CXXFLAGS)

../obj/GA1DArrayGenome.o: ./GA/GA1DArrayGenome.C
	$(CPP) -c ./GA/GA1DArrayGenome.C -o ../obj/GA1DArrayGenome.o $(CXXFLAGS)

../obj/GABaseGA.o: ./GA/GABaseGA.C
	$(CPP) -c ./GA/GABaseGA.C -o ../obj/GABaseGA.o $(CXXFLAGS)

../obj/GAGenome.o: ./GA/GAGenome.C
	$(CPP) -c ./GA/GAGenome.C -o ../obj/GAGenome.o $(CXXFLAGS)

../obj/GAParameter.o: ./GA/GAParameter.C
	$(CPP) -c ./GA/GAParameter.C -o ../obj/GAParameter.o $(CXXFLAGS)

../obj/GAPopulation.o: ./GA/GAPopulation.C
	$(CPP) -c ./GA/GAPopulation.C -o ../obj/GAPopulation.o $(CXXFLAGS)

../obj/garandom.o: ./GA/garandom.C
	$(CPP) -c ./GA/garandom.C -o ../obj/garandom.o $(CXXFLAGS)

../obj/GASimpleGA.o: ./GA/GASimpleGA.C
	$(CPP) -c ./GA/GASimpleGA.C -o ../obj/GASimpleGA.o $(CXXFLAGS)

../obj/GAStatistics.o: ./GA/GAStatistics.C
	$(CPP) -c ./GA/GAStatistics.C -o ../obj/GAStatistics.o $(CXXFLAGS)

../obj/gaerror.o: ./GA/gaerror.C
	$(CPP) -c ./GA/gaerror.C -o ../obj/gaerror.o $(CXXFLAGS)

../obj/GASelector.o: ./GA/GASelector.C
	$(CPP) -c ./GA/GASelector.C -o ../obj/GASelector.o $(CXXFLAGS)

../obj/GAAllele.o: ./GA/GAAllele.C
	$(CPP) -c ./GA/GAAllele.C -o ../obj/GAAllele.o $(CXXFLAGS)

../obj/GAScaling.o: ./GA/GAScaling.C
	$(CPP) -c ./GA/GAScaling.C -o ../obj/GAScaling.o $(CXXFLAGS)

../obj/GuiElement.o: GuiElement.cpp
	$(CPP) -c GuiElement.cpp -o ../obj/GuiElement.o $(CXXFLAGS)

../obj/GuiBox.o: GuiBox.cpp
	$(CPP) -c GuiBox.cpp -o ../obj/GuiBox.o $(CXXFLAGS)

../obj/GuiSlider.o: GuiSlider.cpp
	$(CPP) -c GuiSlider.cpp -o ../obj/GuiSlider.o $(CXXFLAGS)

../obj/GuiInput.o:GuiInput.cpp
	$(CPP) -c GuiInput.cpp -o ../obj/GuiInput.o $(CXXFLAGS)

../obj/GuiButton.o: GuiButton.cpp
	$(CPP) -c GuiButton.cpp -o ../obj/GuiButton.o $(CXXFLAGS)

../obj/GuiText.o: GuiText.cpp
	$(CPP) -c GuiText.cpp -o ../obj/GuiText.o $(CXXFLAGS)

../obj/CgShaderWindow.o: CgShaderWindow.cpp
	$(CPP) -c CgShaderWindow.cpp -o ../obj/CgShaderWindow.o $(CXXFLAGS)

../obj/Logger.o: Logger.cpp
	$(CPP) -c Logger.cpp -o ../obj/Logger.o $(CXXFLAGS)
