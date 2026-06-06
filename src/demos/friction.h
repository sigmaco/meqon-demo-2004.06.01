/*************************************************************************
 *
 * This examples demonstrates the complex friction model in the
 * Newtoniq solver. Several objects with high friction (rubber-like
 * material) are dropped onto inclined planes. Note how realistically
 * the objects stick to each other and the planes.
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

class Friction : public Example {
public:
	Friction() : Example() {
		//Load the scene
		try{
			readerModule->loadXMLFromFile("data/friction.xml");
		} catch(XMLParseException e){
			MEQ_CRITICAL(e);
		}

		// Switch to complex friction model
		NewtoniqSolver *solver = (NewtoniqSolver *)rigidBodyModule->getSolver();
		solver->setFrictionModel(NewtoniqSolver::FRICTION_MODEL_COMPLEX);
		solver->setMaximumIterations(5);

		// Adjust camera position
		viewer.setCameraPosition(Point(-3,1,4));
	}
};
