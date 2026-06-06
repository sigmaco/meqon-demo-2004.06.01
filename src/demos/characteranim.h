/*************************************************************************
 *
 * This example demonstrates animation blending. The arms of a character are
 * animated with a limited strength and the rest of the body is rag doll.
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

class AnimationSystem{

};

class CharacterAnimation : public Example {
	Character *myCharacter;
	CharacterAnimator *myAnimator;
	real v;

	public:
	CharacterAnimation() : Example(){

		// Create and insert the ground
		RBMaterial *mat=new RBMaterial(1.1f, 0.9f, 0.1f);
		RigidBody *gnd=new RigidBody(Frame(Point(0,-0.25,0)));
		RBBoxGeometry *gndGeo = new RBBoxGeometry(10,0.5,10);
		gnd->insertElement(new RBBoxElement(gndGeo, mat));
		engine->insert(gnd);
		engine->insert(gndGeo);
		engine->insert(mat);

		try{
			readerModule->loadXMLFromFile("data/charactertest.xml");
		} catch(XMLParseException e){
			MEQ_CRITICAL(e);
		}

		//Find the character
		myCharacter = (Character*)engine->find("character");

		//Create a character animator
		myAnimator = new CharacterAnimator(myCharacter);
		engine->insert(myAnimator);
		
		//Now setup the muscle strength
		//This is zero by default for all bones. Here we only set
		//a strength to the upper arms, which we will later animate.
		//The rest of the body is rag doll. A higher value here will
		//make the arms follow the animation more accurately.
		myAnimator->setStrength(myCharacter->getBoneIndex("rightupperarm"), 0.5f);
		myAnimator->setStrength(myCharacter->getBoneIndex("leftupperarm"), 0.5f);

		//The master strength is multipled with each individual bone strength
		myAnimator->setMasterStrength(1);

		viewer.setCameraPosition(Point(0,2,4));

		v=0;
	}

	void simulate(real dt){
		//Make a procedural animation. This is replaced with the output 
		//from an animation system. You can set targets for any number 
		//of bones.
		Frame f;
		f.rotate(0,0,M_PI/2 + sin(v));
		myAnimator->setTarget(myCharacter->getBoneIndex("rightupperarm"), f);

		Frame f2;
		f2.rotate(M_PI,0,0);
		f2.rotate(0,0,-M_PI/2 + sin(M_PI + v));
		myAnimator->setTarget(myCharacter->getBoneIndex("leftupperarm"), f2);

		v+=5*dt;

		Example::simulate(dt);
	}
};
