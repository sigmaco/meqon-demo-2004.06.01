/*************************************************************************
 *
 * Long, thin objects are usually hard to simulate. In this example,
 * 49 sticks are placed on a table. Pull sticks over with the mouse
 * to see how stable long objects are simulated in the Meqon Game 
 * Dynamics SDK.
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

class Sticks : public Example {
public:
	Sticks() : Example() {
		// Create and insert ground
		RBMaterial *mat=new RBMaterial(0.95f,0.9f,0.15f);
		engine->insert(mat);
		RigidBody *gnd=new RigidBody(Point(0,-0.25,0));
		RBBoxGeometry *gndGeo = new RBBoxGeometry(5,0.5,5);
		engine->insert(gndGeo);
		gnd->insertElement(new RBBoxElement(gndGeo, mat));
		gnd->setType(2);
		engine->insertNamedItem(gnd, "ground");


		// Switch to complex friction model
		NewtoniqSolver *solver = (NewtoniqSolver *)rigidBodyModule->getSolver();
		solver->setFrictionModel(NewtoniqSolver::FRICTION_MODEL_COMPLEX);
		solver->setMaximumIterations(10);

		//Place 100 sticks on the ground
		RBBoxGeometry *geo=new RBBoxGeometry(1,0.03f,0.03f);
		engine->insert(geo);
#ifdef PS2
		int nSticks = 40;
#else
		int nSticks = 100;
#endif
		for (int i=0; i<nSticks; i++){
			Frame f;
			f.rotate(0,0,1.57f);
			f.setOrigin(i/10.0f*0.20f-1.0f, 0.51f, (i%10)*0.20f-1.0f);
			RigidBody *rbo=new RigidBody(f, 1);
			rbo->setActive(false);
			rbo->setType(i%2);
			rbo->insertElement(new RBBoxElement(geo, mat));
			RBUtil::computeInertiaTensor(rbo);
			engine->insert(rbo);
		}

		// Adjust camera position
		viewer.setCameraPosition(Point(1.2f, 1.2f, 0.7f));
		viewer.setCameraTarget(Point(0, 0.3f, 0));
	}
};
