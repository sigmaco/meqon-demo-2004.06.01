/*************************************************************************
 *
 * This example demonstrates the Meqon Character Module, which can be
 * used to simulate the human body.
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

#include "example.h"


class RagDoll : public Example {
	Character *followCharacter;
	real dudeTimer;
	int dudeCounter;
public:
	RagDoll() : Example(){
		//Read the world
		try{
#ifdef PS2
			readerModule->loadXMLFromFile("data/snow.xml");
#else
			readerModule->loadXMLFromFile("data/snowscape.xml");
#endif
		} catch(XMLParseException e){
			MEQ_CRITICAL(e);
		}

		//Setup rigid body module
		((NewtoniqSolver*)rigidBodyModule->getSolver())->setMaximumIterations(10);

		spawnDude();
		dudeCounter = 0;

		//Let the camera follow this first dude
		followCharacter = (Character*)engine->find("character");
		viewer.setCameraPosition(Point(5,4,-10));

		dudeTimer = 0;
	}

	void spawnDude(){
		try{
#ifdef PS2
			readerModule->loadXMLFromFile("data/charac.xml");
#else
			readerModule->loadXMLFromFile("data/charactertest.xml");
#endif
		} catch(XMLParseException e){
			MEQ_CRITICAL(e);
		}
		dudeTimer = 0;
		dudeCounter++;
	}

	void onKeyDown(SDL_KeyboardEvent key) {
		switch(key.keysym.sym) {
		case SDLK_SPACE:
#ifndef PS2
			spawnDude();
#endif
			break;

		default: break;
		}

		Example::onKeyDown(key);
	}

	void simulate(real dt){
		Example::simulate(dt);

		//Followcamera
		Bone *bone = followCharacter->getBone("spine");
        Point p = bone->getAbsoluteFrame().getOrigin();
		Point c = viewer.getCameraPosition();
		Point c2 = p+Vector(6,2,-5);
		viewer.setCameraPosition(c + c.getVectorTo(c2).scale(bone->getRigidBody()->getVelocity().getLength()*0.01));
		viewer.setCameraTarget(p);
		
		//Spawn new dude if one second has passed
		dudeTimer += dt;
#ifdef PS2
		if (dudeTimer>0.5f && dudeCounter<4) spawnDude();
#else
		if (dudeTimer>1.0f && dudeCounter<10) spawnDude();
#endif
	}
};
