/*************************************************************************
 *
 * This example demonstrates how the scene can be managed and manipulated
 * in run-time. Data is read from several files and one file is read twice,
 * but at different locations in the world. This demo uses the example 
 * framework which initializes the engine and modules needed. It does also
 * setup a graphical environment and allows user interaction.
 *
 * A jack is read into a separate container (named storage). A contact event
 * handler is attached to a switch in the scene, and when you pull the switch
 * the jack is cloned and the clone is inserted into the world.
 *
 * A motion event listener is attached to each jack, and when they fall below 
 * a certain level they are removed from the world.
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

real dropTime=0;
ItemContainer *storage;
				
class Scene : public Example, EventHandler{
	public:
	Scene(){
		try{
			// Read the static environment into the engine
			readerModule->loadXMLFromFile("data/scene/world.xml");
		
			// Read a house from the file house.xml. All contents of the
			// file will be inserted into the world. Before it is loaded
			// the directory is set to "/first". This makes all relative 
			// names in the file prefixed with "/first", so that the
			// house will be named "/first/house" instead of just "house"
			// A reader transform is also used to translate all contents
			// of the file by a certain amount.
			engine->setDirectory("/first");
			readerModule->setOutputFrame(Point(-5,0,0));
			readerModule->loadXMLFromFile("data/scene/house.xml");

			// Read the house again, but at a different location and in
			// another directory (naming prefix).
			engine->setDirectory("/second");
			readerModule->setOutputFrame(Point(5,0,0));
			readerModule->loadXMLFromFile("data/scene/house.xml");

			// Read the switch from another file. 
			// Reset directory and output frame.
			engine->setDirectory("/");
			readerModule->setOutputFrame(Point(0,0,0));
			readerModule->loadXMLFromFile("data/scene/switch.xml");

			// Create the storage container. ItemContainers are used to
			// store items that should not be part of the engine. In this
			// case the container is used to store a jack, which is cloned
			// later on and inserted into the engine. 
			storage = new ItemContainer();

			// Now tell the reader module to work with this container 
			// instead of the engine and load the jack.
			readerModule->setInputItemContainer(storage);
			readerModule->setOutputItemContainer(storage);
			readerModule->loadXMLFromFile("data/scene/jack.xml");
			
		} catch (XMLParseException e) {
#ifndef PS2
			std::cerr << "Error parsing files" << std::endl;
#endif
		}

		// Attach a contact event handler to the body named "switch/plate"
		// This is the bottom plate of the switch. Each time the plate is
		// in contact with another object the event handler will receieve
		// an event. By setting the event handler to "this" the handleEvent
		// method on this object is called.
		RigidBody *plate = (RigidBody*)engine->find("switch/plate");
		plate->setContactEventHandler(this);

		// Adjust camera position
		viewer.setCameraPosition(Point(2,3,8));
	}

	// This method is called by the engine each time the switch plate is
	// in contact with another body or a jack has moved. The same handler
	// is used for both event types since it is possible to retrieve the
	// event type of each event with the hasCapability method.
	void handleEvent(Event *event){
		if (event->hasCapability(RBContactEventCap)){
			// A contact event has occured. Since only one body has a
			// contact event handler, it must be the plate.
			RBContactEvent *ce = (RBContactEvent*)event;
			// Prevent several jacks from being inserted into each other.
			// By comparing the current simulated time with the simulated
			// time at last insertion we make sure that at least 0.5 seconds
			// of simulated time elapse between two insertions.
			if (simulationTime - dropTime > 0.5f){
				// Find the body named "jack" in the storage container and
				// make an identical copy of it.
				RigidBody *jack = (RigidBody*)storage->find("jack")->clone();
				// Set the origin of the copy, register a motion event handler
				// and insert it into the engine. It will now become a part
				// of the simulation.
				jack->setOrigin(2,5,0);
				jack->setMotionEventHandler(this);
				engine->insert(jack);
				// Now remember the current simulation time as new drop time.
				dropTime = simulationTime;
			}
		} else if (event->hasCapability(RBMotionEventCap)){
			// A motion event has occured. Since only jacks has motion event
			// handlers, it must be a jack that has moved.
			RBMotionEvent *me = (RBMotionEvent*)event;
			RigidBody *body = me->getSource();
			// Destroy the jack if it has fallen 5 meters below ground plane
			if (body->getOrigin().y < -5) engine->destroy(body);
		}
	}
};

int main(int argc, char* argv[]){
	meqRegisterLicense();
	Example::initialize(800,600);
	Scene scene;
	scene.run();
	Example::cleanUp();
	return 0;
}
