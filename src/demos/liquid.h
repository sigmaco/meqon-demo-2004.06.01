/*************************************************************************
 *
 * This examples demonstrates the liquid surface module, which can 
 * be used to simulate water, interacting with rigid bodies.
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

#define NUM_RAGDOLLS 8

class Liquid : public Example {
public:
	Liquid() : Example() {
		
		//Load the scene
		try{
			readerModule->loadXMLFromFile("data/liquid.xml");
		} catch(XMLParseException e){
			MEQ_CRITICAL(e);
		}

		// Switch to complex friction model
		NewtoniqSolver *solver = (NewtoniqSolver *)rigidBodyModule->getSolver();
		solver->setFrictionModel(NewtoniqSolver::FRICTION_MODEL_COMPLEX);

		// Adjust camera position
		viewer.setCameraPosition(Point(-3,1,4));
	}
};
