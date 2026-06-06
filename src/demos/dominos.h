/*************************************************************************
 *
 * Domino is perhaps the most classic rigid body application there
 * is. In this example 300 bricks are placed on a plane. Pull the
 * dominos over with the mouse and watch them fall.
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

class Dominos : public Example {
public:

	Dominos() : Example() {
		// Create and insert ground
		RBMaterial *mat=new RBMaterial(0.9f,0.8f,0.1f);
		engine->insert(mat);
		RigidBody *gnd=new RigidBody(Frame(Point(0,-0.05f,0)));
		RBBoxGeometry *gndGeo = new RBBoxGeometry(10,0.1f,10);
		gnd->insertElement(new RBConvexPolyhedronElement(gndGeo, mat));
		gnd->setType(2);
		engine->insertNamedItem(gnd, "ground");
		engine->insert(gndGeo);

		//Place dominos on the ground
		RBBoxGeometry *geo=new RBBoxGeometry(0.2f,0.4f,0.02f);
		engine->insert(geo);
		real mass=1;
#ifdef PS2
		int nBricks = 100;
#else
		int nBricks = 300;
#endif
		for (int i=0; i<nBricks; i++){
			Frame f;
			f.setOrigin((i%10)*0.3f-1,0.2f,(i*0.15f)/10-2);
			RigidBody *rbo=new RigidBody(f, mass);
			rbo->setActive(false);
			// The type is only used to get different colors
			rbo->setType(i%2);
			rbo->insertElement(new RBBoxElement(geo, mat));
			RBUtil::computeInertiaTensor(rbo);
			engine->insert(rbo);
		}

		//Adjust camera position
		viewer.setCameraPosition(Point(2, 1, 3));
	}
};
