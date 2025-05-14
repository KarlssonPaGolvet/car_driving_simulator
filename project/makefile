# set this variable to the director in which you saved the common files         
commondir = ../common/

all : build run

build :
	gcc -c $(commondir)GL_utilities.c -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	gcc -c $(commondir)LoadTGA.c -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	gcc -c $(commondir)Linux/MicroGlut.c -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	gcc -c $(commondir)my-stbtt/my-stbtt-lib.c -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	g++ -std=c++20 -Wall -c project.cpp -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	g++ -std=c++20 -Wall -c CollisionHandler.cpp -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	g++ -std=c++20 -Wall -c Map.cpp -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	g++ -std=c++20 -Wall -c Car.cpp -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	g++ -std=c++20 -Wall -c AICar.cpp -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	g++ -o project project.o CollisionHandler.o Map.o Car.o AICar.o GL_utilities.o LoadTGA.o MicroGlut.o my-stbtt-lib.o -lXt -lX11 -lGL -lm


run : 
	gcc -c $(commondir)GL_utilities.c -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	gcc -c $(commondir)LoadTGA.c -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	gcc -c $(commondir)Linux/MicroGlut.c -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	gcc -c $(commondir)my-stbtt/my-stbtt-lib.c -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	g++ -std=c++20 -Wall -c project.cpp -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	g++ -std=c++20 -Wall -c CollisionHandler.cpp -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	g++ -std=c++20 -Wall -c Map.cpp -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	g++ -std=c++20 -Wall -c Car.cpp -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	g++ -std=c++20 -Wall -c AICar.cpp -I../common -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES
	g++ -o project project.o CollisionHandler.o Map.o Car.o AICar.o GL_utilities.o LoadTGA.o MicroGlut.o my-stbtt-lib.o -lXt -lX11 -lGL -lm
	./project


mango : project.cpp $(commondir)GL_utilities.c $(commondir)LoadTGA.c $(commondir)Linux/MicroGlut.c
	gcc -g -std=c++20 -Wall -o project -I$(commondir) -I$(commondir)Linux -DGL_GLEXT_PROTOTYPES project.cpp $(commondir)GL_utilities.c $(commondir)LoadTGA.c $(commondir)Linux/MicroGlut.c $(commondir)my-stbtt/my-stbtt-lib.c CollisionHandler.cpp Map.cpp Car.cpp  -lXt -lX11 -lGL -lm -lstdc++; mangohud ./project