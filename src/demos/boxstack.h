/*************************************************************************
 *
 * This example demonstrates how objects can be stacked upon each
 * other. Note the realistic friction between the boxes and the 
 * overall stability of the simulation. 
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

class BoxStack : public Example {
public:
	BoxStack() : Example() {
		// Create and insert the ground
		RBMaterial *mat=new RBMaterial(1.1f, 0.9f, 0.1f);
		RigidBody *gnd=new RigidBody(Frame(Point(0,-0.25,0)));
		RBBoxGeometry *gndGeo = new RBBoxGeometry(10,0.5,10);
		gnd->insertElement(new RBBoxElement(gndGeo, mat));
		gnd->setType(2);
		engine->insertNamedItem(gnd, "ground");
		engine->insert(gndGeo);
		engine->insert(mat);


		NewtoniqSolver *solver = (NewtoniqSolver *)rigidBodyModule->getSolver();
#ifdef PS2
		solver->setMaximumIterations(2);
#else
		solver->setMaximumIterations(10);
#endif
		//solver->setFrictionModel(NewtoniqSolver::FRICTION_MODEL_COMPLEX);

		RBBoxGeometry *geo=new RBBoxGeometry(0.2f, 0.2f, 0.2f);

#ifdef PS2
		int nLevels = 10;
#else
		int nLevels = 20;
#endif
		engine->insert(geo);
		
		for (int y=0; y<nLevels; y++){
			for (int x=0; x<nLevels-y; x++){
				Frame f;
				f.setOrigin((x + 0.5 * y) * 0.21 - 1.5, y * 0.21 + 0.1,0);
				RigidBody *rbo=new RigidBody(f, 1);
				rbo->setActive(false);
				rbo->insertElement(new RBBoxElement(geo, mat));
				rbo->setType(x%2);
				RBUtil::computeInertiaTensor(rbo);
				engine->insert(rbo);
			}
		}
		
		// Adjust camera position
		viewer.setCameraPosition(Point(3, 4, 4));
		viewer.setCameraTarget(Point(0,1,0));
	}
};
