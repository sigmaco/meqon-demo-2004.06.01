/*************************************************************************
 *
 * The piston demonstrates how different joints can be combined
 * to build complex mechanical constructions. Spheres are dropped
 * onto a paddle wheel, which in turn sets two pistons into motion.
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

class Piston : public Example {
	public:
	RBSphereGeometry *sg;
	RBMaterial *mat;
	real time;
	Piston () : Example() {
		//Load the scene
		try{
			readerModule->loadXMLFromFile("data/piston.xml");
		} catch(XMLParseException e){
			MEQ_CRITICAL(e);
		}

		time=0;

		//Create material and geometry for balls
		mat=new RBMaterial(0.7f, 0.6f, 0.3f);
		engine->insert(mat);
		sg=new RBSphereGeometry(0.05f);
		engine->insert(sg);

		//Adjust camera position and target
		viewer.setCameraTarget(Point(0,1,0));
		viewer.setCameraPosition(Point(2,0.1f,2));
	}

	void simulate(real dt){
		//Drop one ball every 0.1 seconds
		if (getSimulationTime()>time+0.1f){
			//Create a ball and insert it into the engine
			Frame f;
			f.setOrigin(-0.5f,2,0.5f);
      RigidBody *rbo=new RigidBody(f, 0.5f, Matrix::identity());
			rbo->setType(8);
			rbo->insertElement(new RBSphereElement(sg, mat));
			RBUtil::computeInertiaTensor(rbo);
			engine->insert(rbo);
			time=getSimulationTime();

			// Remove balls that are below -10 on the y-axis.
			const Array<Item*> *items=engine->getItems();
			for(unsigned int i=0; i<items->getCardinality(); i++){
				if (items->getElement(i)->hasCapability(RigidBodyCap)){
					rbo=(RigidBody*)items->getElement(i);
					if (rbo->getOrigin().y<-10) engine->destroy(rbo);
				}
			}

		}
		Example::simulate(dt);
	}
};
