/*************************************************************************
 *
 * Limb controllers can be used as advanced I.K. controllers. In this 
 * example, limb controllers are used so a character will reach his arms
 * in the directino he falls. Exist demo with ESC.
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

class CharacterController : public Example {
	Character *myCharacter;
	CharacterLimbController *leftController;
	CharacterLimbController *rightController;

	public:
	CharacterController() : Example(){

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

		//Setup limb controllers
		leftController = new CharacterLimbController(myCharacter->getBone("leftlowerarm"), myCharacter->getBone("pelvis"), Point(0.5f,0,0), Point(0,0,0), 0, 2);
		rightController = new CharacterLimbController(myCharacter->getBone("rightlowerarm"), myCharacter->getBone("pelvis"), Point(0.5f,0,0), Point(0,0,0), 0, 2);
		engine->insert(leftController);
		engine->insert(rightController);

		viewer.setCameraPosition(Point(0,2,4));
	}

	void simulate(real dt){
		//Adjust limb controller
		Bone *head = myCharacter->getBone("head");
		Vector headSpeed = head->getRigidBody()->getVelocity();
		//Let the speed of the head control the strength of the controllers
		leftController->setStrength(headSpeed.getLength() * 200);
		rightController->setStrength(headSpeed.getLength() * 200);
		if (headSpeed.getLength() > 0){
			//Reach for a point in the direction of the head velocity
			headSpeed = headSpeed.normalize();
			leftController->setTargetPoint(head->getAbsoluteFrame().getOrigin() + headSpeed);
			rightController->setTargetPoint(head->getAbsoluteFrame().getOrigin() + headSpeed);
		}


		Example::simulate(dt);
	}
};
