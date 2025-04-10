# set this variable to the director in which you saved the common files
commondir = ../common/

all : LoadTextureDemo LoadTextureDemoCPP

LoadTextureDemo : LoadTextureDemo.c LoadTexture.c $(commondir)Linux/MicroGlut.c $(commondir)GL_utilities.c
	gcc -Wall -o LoadTextureDemo -I$(commondir) -I../common/Linux -DGL_GLEXT_PROTOTYPES LoadTextureDemo.c LoadTexture.c $(commondir)Linux/MicroGlut.c $(commondir)GL_utilities.c -lXt -lX11 -lGL -lm -lz

LoadTextureDemoCPP : LoadTextureDemo.cpp LoadTexture.c $(commondir)Linux/MicroGlut.c  $(commondir)GL_utilities.c
	g++ -Wall -o LoadTextureDemoCPP -I$(commondir) -I../common/Linux -DGL_GLEXT_PROTOTYPES LoadTextureDemo.cpp LoadTexture.c $(commondir)Linux/MicroGlut.c  $(commondir)GL_utilities.c -lXt -lX11 -lGL -lm -lz

clean :
	rm LoadTextureDemo
	rm LoadTextureDemoCPP
