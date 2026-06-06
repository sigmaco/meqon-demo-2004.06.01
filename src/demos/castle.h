/*************************************************************************
*
* This example shows how the engine copes with a typical game-like scenario.
* See how the engine handles collision detection with a fairly complex static
* environment with lots of dynamic objects interaction. Throw balls with ENTER.
* Also note that collisions are never missed even though the balls have a very 
* high velocity and the overall stability of the simulation.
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

#undef AMMO_COUNT

#ifdef PS2
#define AMMO_COUNT 10
#define WALL_LEVELS 5
#define WALL_SEGS 6
#else
#define AMMO_COUNT 25
#define WALL_LEVELS 8
#define WALL_SEGS 20
#endif


class Castle : public Example {
public:
	real time;
	int objCount;
	RigidBody *player;
	real angle;
	bool kUp, kDown, kLeft, kRight;
	RigidBody *anchor;
	RigidBody *amo[AMMO_COUNT];
	RBSphereGeometry *amoSphereGeo;
	int amoCount;

	Castle() : Example() {
		viewer.setCameraPosition (Point(6,6,6));

		time=0;
		objCount = 0;

		readerModule->loadXMLFromFile("data/castle.xml");

		Frame frame (Point(0,1,0));
		player = new RigidBody(frame, (real)80.0);
		RBCapsuleGeometry *capGeo = new RBCapsuleGeometry(Vector(0,0.1,0), 0.5f);
		engine->insert(capGeo);
		RBMaterial *mat = new RBMaterial(0.2,0.2,0.2);
		engine->insertNamedItem(mat, "mat");
		player->insertElement (new RBCapsuleElement(capGeo, mat));
		player->setType (-1);
		engine->insert (player);
		angle = 0;

		amoSphereGeo = new RBSphereGeometry(0.1);
		engine->insert(amoSphereGeo);

		engine->insert(new InteractionBlock(-1, 5));

		amoCount = 0;
		for (unsigned int i=0; i<AMMO_COUNT; i++) amo[i] = NULL;

		kUp = false;
		kDown = false;
		kLeft = false;
		kRight = false;

		createWall();
#ifndef PS2
		createWell();
#endif

		NewtoniqSolver *solver = (NewtoniqSolver *)rigidBodyModule->getSolver();
		solver->setMaximumIterations(5);
	}

	void createWall(){
		RBBoxGeometry *boxGeo = new RBBoxGeometry(0.5, 0.3, 0.4);
		engine->insert(boxGeo);
		RBMaterial *mat = new RBMaterial(1.1, 1.0, 0.1);
		engine->insert(mat);

		Point center(0,0.2,5);
		int levels = WALL_LEVELS;
		int segs = WALL_SEGS;
		real radius = 0.7;
		RigidBody *box[WALL_LEVELS * WALL_SEGS];
		int a=0;
		for(int i=0; i<levels; i++){
			for(int j=0; j<segs; j++){
				Point p = center + Vector((j + ((i%2)*0.5))*0.51, i * 0.305, 0);
				Frame frame(p);
				frame.rotate(0,rnd(0.3)-0.15,0);
				box[a] = new RigidBody(frame, (real)20.0);
				box[a]->insertElement (new RBBoxElement(boxGeo, mat));
				RBUtil::computeInertiaTensor (box[a]);
				box[a]->setType (0);
				box[a]->setActive(false);
				box[a]->setActivationThreshold(0.05);
				engine->insert (box[a]);
				a++;
			}
		}
	}


	void createWell(){
		RBBoxGeometry *boxGeo = new RBBoxGeometry(0.4, 0.1, 0.2);
		engine->insert(boxGeo);
		RBMaterial *mat = new RBMaterial(0.9, 0.9, 0.1);
		engine->insert(mat);

		Point center(5,0.1,-5);
		int levels = 8;
		int segs = 10;
		real radius = 0.7;
		RigidBody *box[150];
		int a=0;
		int i=0;
		for(i=0; i<levels; i++){
			for(int j=0; j<segs; j++){
				real ang = 2 * M_PI * (j + (i%2)*0.5) / (real)segs;
				Point p = center + Vector(radius*cos(ang), i * 0.11, radius*sin(ang));
				Frame frame(p);
				frame.rotate(Vector(0, -ang + M_PI/2, 0));
				box[a] = new RigidBody(frame, (real)5.0);
				box[a]->insertElement (new RBBoxElement(boxGeo, mat));
				RBUtil::computeInertiaTensor (box[a]);
				box[a]->setType (0);
				box[a]->setActive(false);
				engine->insert (box[a]);
				a++;
			}
		}
	}

	void throwSphere(){
		Vector ahead = Vector(cosr(angle), 0, sinr(angle));
		Frame frame (player->getOrigin()+ahead);
		amoCount++;
		amoCount = amoCount % AMMO_COUNT;
		if(amo[amoCount] == NULL){
			amo[amoCount] = new RigidBody(frame, (real)10.0);
			amo[amoCount]->insertElement (new RBSphereElement(amoSphereGeo, (RBMaterial*)engine->find("mat")));
			RBUtil::computeInertiaTensor (amo[amoCount]);
			amo[amoCount]->setType (5);
			engine->insert(amo[amoCount]);
		}
		amo[amoCount]->setFrame(frame);
		amo[amoCount]->setVelocity(player->getVelocity()+ahead.scale(50));
	}

	void simulate(real dt){
		time-=dt;
		Vector ahead = Vector(cosr(angle), 0, sinr(angle));
		Vector v = player->getVelocity();
		if (kUp && v.dot(ahead) < 5) player->applyForce(player->getOrigin(), ahead.scale(3000));
		if (kDown && v.dot(ahead) > -5) player->applyForce(player->getOrigin(), ahead.scale(-3000));
		if (kLeft) angle-=3*dt;
		if (kRight) angle+=3*dt;
		player->setActive(true);
	
		viewer.setCameraPosition(player->getOrigin()+ Vector(0,0.5f,0));
		viewer.setCameraTarget(player->getOrigin() + ahead+ Vector(0,0.5f,0));

		real linearFactor = powr((0.5), dt);
		Vector targetVel=player->getVelocity().scale(linearFactor);
		player->setVelocity(targetVel);

		Example::simulate(dt);
	}
	void onKeyDown (SDL_KeyboardEvent key)
	{
		switch (key.keysym.sym)
		{
		case SDLK_UP: { kUp = true; break; }
		case SDLK_DOWN: { kDown = true; break; }
		case SDLK_LEFT: { kLeft = true; break; }
		case SDLK_RIGHT: { kRight = true; break; }
		case SDLK_SPACE: { 
			Array<int> excludeTypes;
			excludeTypes.insert(-1);
			Point p;
			rigidBodyModule->raycast(player->getOrigin(), Vector(0,-1,0), NULL, &p, NULL, NULL, &excludeTypes);
			if (player->getOrigin().getDistanceTo(p) < 2){
				player->applyImpulse(player->getOrigin(), Vector(0,300,0)); 
			}
			break;
		}
		case SDLK_RETURN: { 
			throwSphere();
			break;
		}
		default:
			break;
		}
		Example::onKeyDown (key);
	}
	void onKeyUp (SDL_KeyboardEvent key)
	{
		switch (key.keysym.sym)
		{
		case SDLK_UP: { kUp = false; break; }
		case SDLK_DOWN: { kDown = false; break; }
		case SDLK_LEFT: { kLeft = false; break; }
		case SDLK_RIGHT: { kRight = false; break; }
		default:
			break;
		}
		Example::onKeyUp (key);
	}
};

