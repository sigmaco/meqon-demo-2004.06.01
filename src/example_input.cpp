/*************************************************************************
 *
 * This example demonstrates how one can affect rigid bodies with
 * forces and torque. A small vehicle is placed on a ground plane
 * with low friction. By pressing the arrow key it is possible
 * to control the vehicle.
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

#include "meq_license.h"
#include "example.h"

RigidBody *vehicle;

bool keyLeft = false;
bool keyRight = false;
bool keyUp = false;
bool keyDown = false;

class Input : public Example{
	public:
	Input(){
		try{
			// Read data
			readerModule->loadXMLFromFile("data/input.xml");				
		} catch (XMLParseException e) {
#ifndef PS2
			std::cerr << "Error parsing files" << std::endl;
#endif
		}

		// Retrieve the vehicle object. The object was created
		// and inserted by the reader.
		vehicle = (RigidBody *) engine->find("vehicle");

		// Automatic deactivation is not wanted on the vehicle, since
		// it should be simulated all the time. By setting the deactivation
		// threshold to zero we make sure it is never deactivated.
		vehicle->setDeactivationThreshold(0);

		// Adjust camera position
		viewer.setCameraPosition(Point(0, 2, 4));
	}

	virtual void simulate(real dt){
		// Rotate left or right by applying torque on the vehicle.
		// The rotation axis is determined by transforming the local
		// up axis to global frame (transformToParent). 
		if (keyLeft){
			Vector up=vehicle->getFrame().transformToParent(Vector(0, 1, 0));
			vehicle->applyTorque(up.scale(10));
		}
		if (keyRight){
			Vector up=vehicle->getFrame().transformToParent(Vector(0, 1, 0));
			vehicle->applyTorque(up.scale(-10));
		}

		// Accelerate forwards or backwards.
		// The force direction is determined by transforming the local
		// forward/backward direction to global frame (transformToParent). 
		if (keyUp){
			Vector forward=vehicle->getFrame().transformToParent(Vector(1, 0, 0));
			vehicle->applyForce(forward.scale(100));
		}
		if (keyDown){
			Vector backwards=vehicle->getFrame().transformToParent(Vector(-1, 0, 0));
			vehicle->applyForce(backwards.scale(100));
		}

		Example::simulate(dt);
	}

	// Handle SDL events
	virtual void onKeyDown(SDL_KeyboardEvent key) {
		switch(key.keysym.sym) {
			case SDLK_LEFT:
				keyLeft = true;
				break;
			case SDLK_RIGHT:
				keyRight = true;
				break;
			case SDLK_UP:
				keyUp = true;
				break;
			case SDLK_DOWN:
				keyDown = true;
				break;
			default:
				break;
		}
		Example::onKeyDown(key);
	}

	// Handle SDL events
	virtual void onKeyUp(SDL_KeyboardEvent key) {
		switch(key.keysym.sym) {
			case SDLK_LEFT:
				keyLeft = false;
				break;
			case SDLK_RIGHT:
				keyRight = false;
				break;
			case SDLK_UP:
				keyUp = false;
				break;
			case SDLK_DOWN:
				keyDown = false;
				break;
			default:
				break;
		}
		Example::onKeyUp(key);
	}
};

int main(int argc, char* argv[]){
	meqRegisterLicense();
	Example::initialize(800,600);
	Input input;
	input.run();
	Example::cleanUp();
	return 0;
}
