/*************************************************************************
*
* A demonstration of the triangle mesh geometry in a very detialed
* scene. Note the performance with many interacting object.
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

class TriangleMesh : public Example {
public:
	real time;
	int objCount;
	RigidBody *player;
	real angle;
	bool kUp, kDown, kLeft, kRight;
	RigidBody *anchor;
	RigidBody *amo[25];
	RBSphereGeometry *amoSphereGeo;
	int amoCount;

	TriangleMesh() : Example() {
		viewer.setCameraPosition (Point(6,6,6));

		time=0;
		objCount = 0;

		/*
		//This code writes down a serialized version for faster loading
		readerModule->loadXMLFromFile("data/inkacity.xml");
		engine->remove(engine->find("gravity"));
		FileOutputStream fout("data/inkacity.meq");
		BinarySerializeOutputAdapter *serOut = new BinarySerializeOutputAdapter(&fout, serializeModule);
		serOut->writeAllItems(engine);
		serOut->close();
		*/

		FileInputStream fin("data/inkacity.meq");
		BinarySerializeInputAdapter *serIn = new BinarySerializeInputAdapter(&fin, serializeModule);
		serIn->readAllItems(engine);
		serIn->close();
		RBMaterial *rbMat = new RBMaterial(0.95, 0.5, 0.1);
		engine->insertNamedItem(rbMat, "mat");

		Frame frame (Point(0,2,0));
		player = new RigidBody(frame, (real)1.0);
		RBCapsuleGeometry *capGeo = new RBCapsuleGeometry(Vector(0,1.2,0), 0.4);
		engine->insert(capGeo);
		player->insertElement (new RBCapsuleElement(capGeo, new RBMaterial(0.2,0.2,0.2)));
		player->setType (-1);
		engine->insert (player);

		angle = 0;

		amoSphereGeo = new RBSphereGeometry(0.1);
		engine->insert(amoSphereGeo);

		engine->insert(new InteractionBlock(-1, 5));

		amoCount = 0;
		for (unsigned int i=0; i<25; i++) amo[i] = NULL;

		kUp = false;
		kDown = false;
		kLeft = false;
		kRight = false;

		NewtoniqSolver *solver = (NewtoniqSolver *)rigidBodyModule->getSolver();
		solver->setMaximumIterations(5);
	}

	void dropCapsule(){
		Point p(rnd(20.0)-10.0, 6, rnd(20.0)-10.0);
		Frame frame (p);
		frame.rotate(rnd(3), rnd(3), rnd(6));
		RigidBody *cap = new RigidBody(frame, (real)1.0);
		RBCapsuleGeometry *capGeo = new RBCapsuleGeometry(Vector(0.5+rnd(1),0,0), 0.1+rnd(0.3));
		engine->insert(capGeo);
		cap->insertElement (new RBCapsuleElement(capGeo, (RBMaterial*)engine->find("mat")));
		RBUtil::computeInertiaTensor (cap);
		cap->setType (2);
		engine->insert (cap);
	}

	void dropSphere(){
		Point p(rnd(20.0)-10.0, 6, rnd(20.0)-10.0);
		Frame frame (p);
		RigidBody *ball = new RigidBody(frame, (real)1.0);
		RBSphereGeometry *sphereGeo = new RBSphereGeometry(rnd(0.3)+0.08);
		engine->insert(sphereGeo);
		ball->insertElement (new RBSphereElement(sphereGeo, (RBMaterial*)engine->find("mat")));
		RBUtil::computeInertiaTensor (ball);
		ball->setType (2);
		engine->insert (ball);
	}

	void dropBox(){
		Point p(rnd(20.0)-10.0, 6, rnd(20.0)-10.0);
		Frame frame (p);
		RBBoxGeometry *boxGeo = new RBBoxGeometry(rnd(1)+0.2,rnd(1)+0.2,rnd(1)+0.2);
		engine->insertNamedItem(boxGeo, "box");
		RigidBody *box = new RigidBody(frame, (real)1.0);
		box->insertElement (new RBBoxElement(boxGeo, (RBMaterial*)engine->find("mat")));
		RBUtil::computeInertiaTensor (box);
		box->setType (2);
		box->rotate(rnd(5), rnd(5), rnd(5));
		engine->insert (box);
	}

	void throwSphere(){
		Vector ahead = Vector(cosr(angle), 0, sinr(angle));
		Frame frame (player->getOrigin()+ahead);
		amoCount++;
		amoCount = amoCount % 25;
		if(amo[amoCount] == NULL){
			amo[amoCount] = new RigidBody(frame, (real)1.0);
			amo[amoCount]->insertElement (new RBSphereElement(amoSphereGeo, (RBMaterial*)engine->find("mat")));
			RBUtil::computeInertiaTensor (amo[amoCount]);
			amo[amoCount]->setType (5);
			engine->insert(amo[amoCount]);
		}
		amo[amoCount]->setFrame(frame);
		amo[amoCount]->setVelocity(ahead.scale(20));
	}

	void simulate(real dt){
		time-=dt;
#ifdef PS2
		int nObj = 20;
#else
		int nObj = 50;
#endif
		if (time<0 && objCount<nObj){
			
			dropBox();
			dropSphere();
			dropCapsule();
			
			time = 0.5;
			objCount++;
		}

		Vector ahead = Vector(cosr(angle), 0, sinr(angle));
		Vector v = player->getVelocity();
		if (kUp && v.dot(ahead) < 5) player->applyForce(player->getOrigin(), ahead.scale(50));
		if (kDown && v.dot(ahead) > -5) player->applyForce(player->getOrigin(), ahead.scale(-50));
		if (kLeft) angle-=4*dt;
		if (kRight) angle+=4*dt;
		player->setActive(true);
		
		viewer.setCameraPosition(player->getOrigin());
		viewer.setCameraTarget(player->getOrigin() + ahead);

		real linearFactor = powr((0.5), dt);
		Vector targetVel=player->getVelocity().scale(linearFactor);
		player->setVelocity(targetVel);
		//player->addAcceleration((targetVel-getVelocity()).scale(1/dt));

		Example::simulate(dt);
	}
	void onKeyDown (SDL_KeyboardEvent key)
	{
		switch (key.keysym.sym)
		{
		case 's':
			{
				dropSphere();
				break;
			}
		case 'b':
			{
				dropBox();
				break;
			}
		case 'c':
			{
				dropCapsule();
				break;
			}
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
				player->applyImpulse(player->getOrigin(), Vector(0,5,0)); 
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

