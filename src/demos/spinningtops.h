/*************************************************************************
 *
 * 80 spinning tops are dropped onto a plane. Note the realistic motion
 * from inertial effects and collisions between tops. When a top falls
 * off the plane, a new one is dropped.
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

class SpinningTops : public Example, EventHandler {
public:
	SpinningTops() : Example() {
		//Load the scene
		try{
			readerModule->loadXMLFromFile("data/spintops.xml");
		} catch(XMLParseException e){
			MEQ_CRITICAL(e)
		}

		// Adjust angular damping, since the tops should spin
		// very easily. 
		rigidBodyModule->setAngularDamping(0.03f);

		// Find the body names "top" and clone it to several 
		// instances. Translate them slighty to avoid having
		// them inserted inside each other.
		RigidBody *top = (RigidBody*)engine->find("top");
#ifdef PS2
		int nTops = 20;
#else
		int nTops = 80;
#endif
		for (int i=0; i<nTops; i++){
			RigidBody *copy = (RigidBody*)top->clone();
			copy->setOrigin(0.3f*((i%5)-2.5f), 2+i*0.1f, 0.3f*(i/10-2));
			copy->setMotionEventHandler(this);
			engine->insert(copy);
		}

		// Adjust camera position
		viewer.setCameraPosition(Point(1.5f,0.4f,0));

	}

	void handleEvent(Event *event){
		// Reset the position of a top that has fallen five 
		// meters below the ground.
		RBMotionEvent *me = (RBMotionEvent*)event;
		RigidBody *rb = me->getSource();
		if (rb->getOrigin().y < -5){
			rb->setOrigin(rnd(4)-2, 2, rnd(4)-2);
			rb->setVelocity(0,0,0);
			rb->setAngularVelocity(0,30+rnd(30),0);
      rb->setBase(Matrix::identity());
		}
	}
};
