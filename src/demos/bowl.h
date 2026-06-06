/*************************************************************************
 *
 * In this example 100 balls fall into a bowl. Note how they stack 
 * upon each other and quickly becomes deactivated. Lift the bowl
 * or pull it over with the mouse to see how stable to interaction
 * is between the bowl and the balls.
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

class Bowl : public Example {
public:
	Bowl() : Example() {
		// Create and insert the ground
		RBMaterial *mat = new RBMaterial(0.9f,0.8f,0.05f);
		RigidBody *gnd=new RigidBody(Frame(Point(0,-0.25,0)));
		gnd->insertElement(new RBBoxElement(new RBBoxGeometry(5, 0.5f, 5), mat));
		engine->insertNamedItem(gnd, "ground");

		// Create a bowl from five boxes		
		Frame f(Point(0,0.6f,0));
		RigidBody *cup=new RigidBody(f, 100);
		cup->insertElement(new RBBoxElement(new RBBoxGeometry(0.5f,0.05f,0.5f), mat, Frame(Point(0,-0.5f,0))));
		RBBoxGeometry *box = new RBBoxGeometry(0.05f,1,1.2f);

		float r = 0.4f;
		f.rotate(0,0,0.4f);
		f.setOrigin(-r,0,0);
		cup->insertElement(new RBBoxElement(box, mat, f));
		f.rotate(0,M_PI/2,0);
		f.setOrigin(0,0,r);
		cup->insertElement(new RBBoxElement(box, mat, f));
		f.rotate(0,M_PI/2,0);
		f.setOrigin(r,0,0);
		cup->insertElement(new RBBoxElement(box, mat, f));
		f.rotate(0,M_PI/2,0);
		f.setOrigin(0,0,-r);
		cup->insertElement(new RBBoxElement(box, mat, f));
		RBUtil::computeInertiaTensor(cup);
		cup->setType(3);
		engine->insert(cup);

		// Adjust parameters on the solver. 
		NewtoniqSolver *solver = (NewtoniqSolver *)rigidBodyModule->getSolver();
		solver->setMaximumIterations(10);

#ifdef PS2
		const int nBalls = 45;
		float fRadius = 0.12f;
#else
		const int nBalls = 100;
		float fRadius = 0.08f;
#endif
		// Create and insert balls
		RBSphereGeometry *sph = new RBSphereGeometry(fRadius);

		RigidBody *rbo[nBalls];
		for (int i=0; i<nBalls; i++){
			f.setOrigin(((i%3)-2)*0.2f, 2+(i/9)*0.2f, (((i/4)%3)-2)*0.2f);
			rbo[i]=new RigidBody(f, 1);
			rbo[i]->insertElement(new RBSphereElement(sph, mat));
			RBUtil::computeInertiaTensor(rbo[i]);
			engine->insert(rbo[i]);
		}

		// Adjust camera position
		viewer.setCameraPosition(Point(0,2,2));
	}
};
