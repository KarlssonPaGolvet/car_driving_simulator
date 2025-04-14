# set this variable to the director in which you saved the common files         
commondir = ../common/

all : build run

build : project.cpp $(commondir)GL_utilities.c $(commondir)LoadTGA.c $(commondir)Linux/MicroGlut.c
	gcc -std=c++20 -Wall -o project -I$(commondir) -I../common/Linux -DGL_GLEXT_PROTOTYPES project.cpp $(commondir)GL_utilities.c $(commondir)LoadTGA.c $(commondir)Linux/MicroGlut.c $(commondir)my-stbtt/my-stbtt-lib.c -lXt -lX11 -lGL -lm -lstdc++ 

run : project.cpp $(commondir)GL_utilities.c $(commondir)LoadTGA.c $(commondir)Linux/MicroGlut.c
	gcc -std=c++20 -Wall -o project -I$(commondir) -I../common/Linux -DGL_GLEXT_PROTOTYPES project.cpp $(commondir)GL_utilities.c $(commondir)LoadTGA.c $(commondir)Linux/MicroGlut.c $(commondir)my-stbtt/my-stbtt-lib.c -lXt -lX11 -lGL -lm -lstdc++; ./project

mango : project.cpp $(commondir)GL_utilities.c $(commondir)LoadTGA.c $(commondir)Linux/MicroGlut.c
	gcc -std=c++20 -Wall -o project -I$(commondir) -I../common/Linux -DGL_GLEXT_PROTOTYPES project.cpp $(commondir)GL_utilities.c $(commondir)LoadTGA.c $(commondir)Linux/MicroGlut.c $(commondir)my-stbtt/my-stbtt-lib.c CollisionHandler.cpp -lXt -lX11 -lGL -lm -lstdc++; mangohud ./project