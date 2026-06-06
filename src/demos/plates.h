/*************************************************************************
 *
 * Very thin objects is a challenge for collision detection.
 * This example demostrates how the Meqon Simulation SDK
 * handles thin objects in a domino situation.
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

class Plates : public Example {
	public:
	Plates() : Example() {
		//Load ground
		try{
			readerModule->loadXMLFromFile("data/ground.xml");
		} catch(XMLParseException e){
			MEQ_CRITICAL(e);
		}

		//Create a box
		RBBoxGeometry *geo=new RBBoxGeometry(0.5f,0.01f,0.5f);
		//Create material
		RBMaterial *mat=new RBMaterial(0.9f,0.8f,0.1f);
		engine->insert(mat);
		real mass=1;
		//Create and insert 25 plates	
		for (int i=0; i<25; i++){
			Frame f;
			f.rotate(0,0,1.57f);
			f.rotate(0,0.4f*sinr((real)i),0);
			f.setOrigin(-1+0.1f*i,0.25f,0);
			RigidBody *rbo=new RigidBody(f, mass, Matrix::identity());
			//Each plate should start deactivated (not being simulated)
			rbo->setActive(false);
			rbo->setType(i%2);
			rbo->insertElement(new RBBoxElement(geo, mat));
			RBUtil::computeInertiaTensor(rbo);
			engine->insert(rbo);
		}
		((NewtoniqSolver*)rigidBodyModule->getSolver())->setMaximumIterations(100);
		rigidBodyModule->setActivationThreshold(0.002f);
		// Adjust camera position
		viewer.setCameraPosition(Point(2.0f, 1.0f, 1.0f));
		viewer.setCameraTarget(Point(0, 0.3f, 0));
	}
};
