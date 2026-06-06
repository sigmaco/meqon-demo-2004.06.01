/*************************************************************************
 *
 * This example demonstrates how easy it is to setup and use the
 * phsyics engine manually, without the example framework. It will
 * setup a very simple scene consisting of a height field and 100 sphere
 * which are dropped onto the height field. The most interesting function
 * is initPhysics() which goes through the steps of setting up the
 * physical environment.
 *
 * Copyright 2004 Meqon Research AB
 *
 * Meqon Research AB
 * SE-601 86 Norrkoping
 *
 * http://www.meqon.com
 * info@meqon.com
 *
 ************************************************************************/

//Include license header
#include "meq_license.h"

// This header file includes all other headers. It is also possible
// to include files on a module basis, or individual class basis.
// Read more in the developers guide for details.
#include "meq_sdk.h"
#include "meq_viewer.h"

#include <SDL.h>
#include <GL/gl.h>
#include <iostream>

// Use the meq namespace. This makes it possible to use Meqon classes 
// directly, without the meq:: prefix. In real application it may not
// be possible to use this since it may result in naming conflicts.
using namespace meq;

Viewer *viewer;
Engine *engine;
RigidBody *ball[100];
SDL_Surface *screen;

//////////////////////////////////////////////////////////////////////
// This function will setup the graphical environment. SDL is used 
// to setup the window and OpenGL context. Please consult the SDL 
// manual for details. SDL can be found at http://www.libsdl.org
//
// This function will also setup the viewer, which is a utility
// class to the Meqon SDK. It is used to render physical object 
// using OpenGL. It is ideal to visualize physics content and to play
// around with the physics engine. Please note that in a real application
// the viewer class should should be replaced with a real graphics engine.
//////////////////////////////////////////////////////////////////////
void initGraphics(){
	// Open a window with an OpenGL context. Please check SDL manual for details.
	SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
	atexit(SDL_Quit);
	SDL_GL_SetAttribute( SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute( SDL_GL_DEPTH_SIZE, 16);
	screen = SDL_SetVideoMode( 800, 600, 32, SDL_OPENGL);
	if(screen == NULL ) {
#ifndef PS2
		std::cerr << "Couldn't set GL mode: " << SDL_GetError() << std::endl;
#endif
		exit(1);
	}

	// Initialize viewer
	Viewer::init(800,600);
	viewer = new Viewer();
	// Iinitalize an appropriate camera position and target
	viewer->setCameraPosition(Point(7,3,6));
	viewer->setCameraTarget(Point(0,0,0));
}

//////////////////////////////////////////////////////////////////////
// This function will setup the physics engine and create a few objects.
// It creates an engine, inserts a rigid body module and adds a
// gravity force field. Normally you would also use the reader module
// to be able to load data from files. However, in this simple example
// it is not needed.
//
// A height field is created and 100 spheres are dropped onto it.
//////////////////////////////////////////////////////////////////////
void initPhysics(){
	//Register license. 
	meqRegisterLicense();

	// Create a new engine
	// The engine also requires a proximity detector
	engine = new Engine(new SphereProximityDetector());

	// Insert a force field module. This makes it possible
	// to simulate gravity, for instance.
	engine->insert(new ForceFieldModule());

	// Create a rigid body module and insert it. The
	// rigid body module handles collision detection and
	// rigid body dynamics.
	engine->insert(new RigidBodyModule(new NewtoniqSolver()));

	// Insert a gravity force field
 	engine->insertNamedItem(new Gravity(), "gravity");

	// Create a material
	RBMaterial *mat = new RBMaterial(0.9f, 0.8f, 0.2f);
	engine->insertNamedItem(mat, "rockMaterial");
	
	// Create a height map. The height map is aligned with world
	// X-axis and Z-axis. Each value in the map corresponds to a
	// height (in meters) on the height map.
	float heightMap[40*40];
	for (int z = 0; z < 40; z++){
		for (int x = 0; x < 40; x++){
			heightMap[z*40+x] = 0.5f*(sinr(0.5f*x) + sinr(0.5f*z));
		}
	}

	// Create a height field geometry from the height map
	RBHeightFieldGeometry *hfGeo = new RBHeightFieldGeometry(heightMap, 40, 40, 10, 10);
	engine->insertNamedItem(hfGeo, "hf");

	// Create a static rigid body as ground object
	RigidBody *ground = new RigidBody();
	ground->insertElement(new RBHeightFieldElement(hfGeo, mat));
	engine->insertNamedItem(ground, "ground");

	// Create spherical geometry
	RBSphereGeometry *sphereGeo = new RBSphereGeometry(0.2f);
	engine->insertNamedItem(sphereGeo, "sphere");

	// Declare coordinate frame. This is used to place the bodies
	// in the world.
	Frame frame;

	// Create 100 dynamic rigid bodies and insert them into the engine
	// at different locations.
	for (int i = 0; i < 100; i++){
		frame.setOrigin(sinf((float)i)*3, i*0.1f+5, cosf((float)i)*3);
		ball[i] = new RigidBody(frame, 2);
		ball[i]->insertElement(new RBSphereElement(sphereGeo, mat));
		RBUtil::computeInertiaTensor(ball[i]);
		engine->insert(ball[i]);
	}
	
}

void cleanupGraphics(){
	delete viewer;
}

//////////////////////////////////////////////////////////////////////
// This will clean up the engine and deallocate all objects. There
// are several ways of cleaning up objects in the engine. The destroy
// method is very convenient since it both removes an item and 
// deletes it.
//////////////////////////////////////////////////////////////////////
void cleanupPhysics(){
	//Destroy all objects in the engine. This will remove and delete (deallocate)
	//all entities, interactions, matierals, geometries, modules etc. inserted
	//into the engine. It is a convenient way of cleaning up an engine. 
	engine->destroyAll();

	//Delete engine
	delete engine;
}

//////////////////////////////////////////////////////////////////////
// The main loop here demonstrates how to use the phsyics engine
// in a real application. Note how the timer is used to get real-
// time simulation.
//////////////////////////////////////////////////////////////////////
int main(int argc, char* argv[]) {	
	initPhysics();
	initGraphics();

	Timer timer;
	bool exitFlag = false;

	while(!exitFlag) {
		// Poll SDL events and exit at quit signal or key down.
		SDL_Event event;	
		while(SDL_PollEvent(&event)) {
			switch(event.type) {
			case SDL_QUIT :
				exitFlag = true;
				break;
			case SDL_KEYDOWN :
				exitFlag = true;
				break;
			default :
				break;
			}
		}

		// Read how much time elapsed since last call and reset the
		// timer. Make sure that the time step does not exceed 0.02 seconds.
		// This is important, since a very large time step reduces simulation 
		// quality. This makes the simulation run in "slow-motion" with frame
		// rates below 50 fps instead of resulting in a non-realistic simulation.
		real dt = timer.getTime();
		timer.reset();
		if (dt > 0.02f) dt = 0.02f;

		// Advance the simulation 
		engine->simulate(0.01);

		// Draw all contents of the engine using the Viewer utility class.
		// Normally you want to render the scene with a real graphics engine
		// here instead. 
		viewer->drawScene(engine);
		SDL_GL_SwapBuffers();
	}

	cleanupGraphics();
	cleanupPhysics();
	return 0;
}
