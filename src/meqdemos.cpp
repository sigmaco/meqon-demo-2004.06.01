/*************************************************************************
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

#include "demos/boxstack.h"
#include "demos/bowl.h"
#include "demos/sticks.h"
#include "demos/spinningtops.h"
#include "demos/dominos.h"
#include "demos/vehicle.h"
#include "demos/scaffold.h"
#include "demos/friction.h"
#include "demos/particles.h"
#include "demos/plates.h"
#include "demos/piston.h"
#include "demos/staticmesh.h"
#include "demos/liquid.h"
#include "demos/character.h"
#include "demos/character2.h"
#include "demos/characteranim.h"
#include "demos/charactercontroller.h"
#include "demos/cloth.h"
#include "demos/castle.h"

#include <stdlib.h>

bool exitFlag=false;
Example *app;

int selectedProgram = 0;
#ifdef PS2
const int numPrograms = 13;
#else
const int numPrograms = 19;
#endif

bool g_bTesselate = true;

void onKeyDown(SDL_KeyboardEvent key) {
	switch(key.keysym.sym) {
		case SDLK_RETURN: {
			g_bTesselate = true;
			switch(selectedProgram) {
				case 0:	app = new BoxStack(); break;
				case 1: app = new Scaffold(); break;
				case 2: app = new Bowl(); break;
				case 3: app = new Sticks(); break;
				case 4: app = new Plates(); break;
				case 5: app = new Friction(); break;
				case 6: app = new Piston(); break;
				case 7: app = new SpinningTops(); break;
				case 8: app = new Dominos(); break;
				case 9: g_bTesselate = false;  app = new Vehicle(); break;
				case 10: g_bTesselate = false; app = new TriangleMesh(); break;
				case 11: g_bTesselate = false; app = new RagDoll(); break;
#ifndef PS2
				case 12: g_bTesselate = false; app = new ProceduralWalk(); break;
				case 13: g_bTesselate = false; app = new CharacterAnimation(); break;
				case 14: g_bTesselate = false; app = new CharacterController(); break;
				case 15: app = new Particles(); break;
				case 16: g_bTesselate = false;app = new Liquid(); break;
				case 17: app = new ClothDemo(); break;
				case 18: app = new Castle(); break;
#endif
				default: return; break;
			}
			app->run();
			delete app;
			break;
		}
#ifndef PS2
		case SDLK_ESCAPE: {
			exitFlag=true;
			break;
		}
#endif
		case SDLK_UP: {
			selectedProgram--;
			break;
		}
		case SDLK_DOWN: {
			selectedProgram++; 
			break;
										}
		default: break;
	}
	if (selectedProgram < 0) selectedProgram = numPrograms-1;
	if (selectedProgram >= numPrograms) selectedProgram = 0;
}

void drawMenuItem(int nr, const char *text, const char *description){
	glColor3f(0.5f, 0.5f, 0.5f);
	if (selectedProgram == nr){
		char *desc = new char[500];
		int l = strlen(description);
		int c = 0;
		int row = 0;
		int rowLength = 55;
		do{
			int rl = l-c;
			if (rl > rowLength){
				rl = rowLength;
				while(description[c+rl]!=' '){
					if (--rl == 0){
						rl = rowLength;
						break;
					}
				}
				rl++;

			}
			strncpy(desc, description+c, rl);
			desc[rl]='\0';
			c+=rl;
			Viewer::drawText(-0.9, -0.5f - row*0.05f, desc);
			row++;
		} while(c<l);
		delete[] desc;
		glColor3f(1, 0.5f, 0.5f);
	}
	Viewer::drawText(-0.9, 0.5f-0.05f*nr, text);
}

#ifdef PS2
void drawMenu(){
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	Viewer::drawLogo();
	glColor3f(0.5f, 0.5f, 0.5f);
	Viewer::drawText(-0.5f, 0.9f, "Meqon Game Dynamics SDK 1.3.1");
	Viewer::drawText(-0.5f, 0.8f, "Use up/down to select demo");
	Viewer::drawText(-0.5f, 0.75f, "Press X to start");
	Viewer::drawText(-0.5f, 0.7f, "Press select in any demo to see physics profiler.");

	drawMenuItem(0, "Box stack", "This example demonstrates how objects can be stacked upon each other. Note the realistic friction between the boxes and the overall stability of the simulation. Exit the demo with Triangle.");
	drawMenuItem(1, "Scaffold", "The scaffold is built from bodies and breakable joints. Throw rocks at the scaffold with ths shoulder buttons. Note how realistic the scaffold breaks. Exit the demo with Triangle.");
	drawMenuItem(2, "Bowl", "A bunch of balls fall into a bowl. Note how they stack upon each other and quickly becomes deactivated. Lift the bowl or pull it over with the mouse to see how stable the interaction is between the bowl and the balls. Exit the demo with Triangle.");
	drawMenuItem(3, "Sticks", "Long, thin objects are usually hard to simulate. In this example, 28 sticks are placed on a table. Pull sticks over with the mouse to see how stable long objects are simulated with Meqon technology. Exit the demo with Triangle.");
	drawMenuItem(4, "Plates", "Very thin objects is a challenge for collision detection. This example demostrates how the Meqon SDK handles thin objects in a domino situation. Exit the demo with Triangle.");
	drawMenuItem(5, "Friction", "This examples demonstrates the complex friction model in the Newtoniq solver. Several objects with high friction (rubber-like material) are dropped onto inclined planes. Note how realistically the objects stick to each other and the planes. Exit the demo with Triangle.");
	drawMenuItem(6, "Piston", "The piston demonstrates how different joints can be combined to build complex mechanical constructions. Spheres are dropped onto a paddle wheel, which in turn sets two pistons into motion. Exit the demo with Triangle.");
	drawMenuItem(7, "Spinning tops", "25 spinning tops are dropped onto a plane. Note the realistic motion from inertial effects and collisions between tops. When a top falls off the plane, a new one is dropped. Exit the demo with Triangle.");
	drawMenuItem(8, "Dominos", "Domino is perhaps the most classic rigid body application there is. In this example 100 bricks are placed on a plane. Pull the dominos over with the mouse and watch them fall. Exit the demo with Triangle.");
	drawMenuItem(9, "Vehicle", "This is a demonstration of the Meqon Vehicle Module. The vehicle module includes type dynamics, realistic suspension, simulation of engine, gearbox and clutch. Control the vehicle with arrow keys. Exit demo with Triangle.");
	drawMenuItem(10, "Castle", "This example shows how the engine copes with a typical game-like scenario. See how the engine handles collision detection with a fairly complex static environment with lots of dynamic objects interaction. Throw balls with Circle. Also note that collisions are never missed even though the balls have a very high velocity and the overall stability of the simulation. Exit demo with Triangle.");
	drawMenuItem(11, "Rag doll", "This example demonstrates the Meqon Character Module, which can be used to simulate the human body. Exit demo with Triangle.");
	drawMenuItem(12, "Capsules", "This example demonstrates 20 capsules running around on a static mesh. Exit demo with Triangle.");

	glColor3f(0.5f, 0.5f, 0.5f);
	Viewer::drawText(-0.9, -0.85f, "Copyright 2004 Meqon Research AB");
	Viewer::drawText(-0.9, -0.90f, "http://www.meqon.com");
}

#else

void drawMenu(){
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	Viewer::drawLogo();
	glColor3f(0.5f, 0.5f, 0.5f);
	Viewer::drawText(-0.5f, 0.9f, "Meqon Game Dynamics SDK 1.3.1");
	Viewer::drawText(-0.5f, 0.8f, "Use up/down to select demo");
	Viewer::drawText(-0.5f, 0.75f, "Press ENTER to start");
	Viewer::drawText(-0.5f, 0.7f, "Press F10 in any demo to see physics profiler.");

	drawMenuItem(0, "Box stack", "This example demonstrates how objects can be stacked upon each other. Note the realistic friction between the boxes and the overall stability of the simulation. Exit the demo with ESC.");
	drawMenuItem(1, "Scaffold", "The scaffold is built from over 200 rigid bodies and 500 breakable joints! The simulation results in over 1600 constraints which are solved in real-time. Throw rocks at the scaffold with keys 1-5. Note how realistic the scaffold breaks. Exit the demo with ESC.");
	drawMenuItem(2, "Bowl", "100 balls fall into a bowl. Note how they stack upon each other and quickly becomes deactivated. Lift the bowl or pull it over with the mouse to see how stable the interaction is between the bowl and the balls. Exit the demo with ESC.");
	drawMenuItem(3, "Sticks", "Long, thin objects are usually hard to simulate. In this example, 100 sticks are placed on a table. Pull sticks over with the mouse to see how stable long objects are simulated with Meqon technology. Exit the demo with ESC.");
	drawMenuItem(4, "Plates", "Very thin objects is a challenge for collision detection. This example demostrates how the Meqon SDK handles thin objects in a domino situation. Exit the demo with ESC.");
	drawMenuItem(5, "Friction", "This examples demonstrates the complex friction model in the Newtoniq solver. Several objects with high friction (rubber-like material) are dropped onto inclined planes. Note how realistically the objects stick to each other and the planes. Exit the demo with ESC.");
	drawMenuItem(6, "Piston", "The piston demonstrates how different joints can be combined to build complex mechanical constructions. Spheres are dropped onto a paddle wheel, which in turn sets two pistons into motion. Exit the demo with ESC.");
	drawMenuItem(7, "Spinning tops", "80 spinning tops are dropped onto a plane. Note the realistic motion from inertial effects and collisions between tops. When a top falls off the plane, a new one is dropped. Exit the demo with ESC.");
	drawMenuItem(8, "Dominos", "Domino is perhaps the most classic rigid body application there is. In this example 200 bricks are placed on a plane. Pull the dominos over with the mouse and watch them fall. Exit the demo with ESC.");
	drawMenuItem(9, "Vehicle", "This is a demonstration of the Meqon Vehicle Module. The vehicle module includes type dynamics, realistic suspension, simulation of engine, gearbox and clutch. Control the vehicle with arrow keys. Exit demo with ESC.");
	drawMenuItem(10, "Static mesh", "This example demonstrates collision with a large triangle mesh consisting of over 14 000 triangles and how it interacts with dynamic rigid bodies. Press B, S and C to drop more blocks, spheres and capsules. Exit the demo with ESC.");
	drawMenuItem(11, "Character - Rag doll", "This example demonstrates the Meqon Character Module, which can be used to simulate the human body. Press SPACE to drop new rag dolls and ESC to exit.");
	drawMenuItem(12, "Character - Procedural walk", "This example demonstrates limb controllers in the character module. Limb controllers are used to move bones in a character very much like I.K. Limb controllers in this example are used to make a character walk without any animation. Aim with mouse pointer and throw balls with 1-4. The characters tries to smash away the ball with their arms.");
	drawMenuItem(13, "Character - Animation blending", "This example demonstrates animation blending. The arms of a character are animated with a limited strength and the rest of the body is rag doll. Exit demo with ESC.");
	drawMenuItem(14, "Character - Limb controller", "Limb controllers can be used as advanced I.K. controllers. In this example, limb controllers are used so a character will reach his arms in the directino he falls. Exist demo with ESC.");
	drawMenuItem(15, "Particles", "In this demo, the Meqon Particle Module is used to create smoke which interacts with a number of rigid bodies. Drag the boxes around to see how they affect the particles. With SPACE you can throw bombs, that will detonate after two seconds. The force field module is used to simulate the explosion. Press ESC to exit.");
	drawMenuItem(16, "Liquid surface", "In this examples the liquid surface module is used to simulate a water surface with some objects floating on it. Notice the ripples on the surface and the realistic behavior of floating objects. Drop rag dolls with SPACE. Exit demo with ESC.");
	drawMenuItem(17, "Cloth", "This example demonstrates how easy it is to extend the functionality in the Meqon SDK. The verlet module is used to create cloth and an interaction is registered between cloth and rigid bodies. The verlet module handles efficient integration of constrained particle system. Note the stability and performance of the simulation. Exit demo with ESC.");
	drawMenuItem(18, "Castle", "This example shows how the engine copes with a typical game-like scenario. See how the engine handles collision detection with a fairly complex static environment with lots of dynamic objects interaction. Throw balls with ENTER. Also note that collisions are never missed even though the balls have a very high velocity and the overall stability of the simulation. Exit demo with ESC.");
   
	glColor3f(0.5f, 0.5f, 0.5f);
	Viewer::drawText(-0.9, -0.9f, "Copyright 2004 Meqon Research AB");
	Viewer::drawText(-0.9, -0.95f, "http://www.meqon.com");
}
#endif

int main(int argc, char* argv[]) {
	meqRegisterLicense();

#ifdef PS2
 	Example::initialize(640, 480);
#else
 	Example::initialize(800, 600);
#endif
	Viewer::loadLogo();
	SDL_Event event;
	while(!exitFlag) {
		while(SDL_PollEvent(&event)) {
			switch(event.type) {
			case SDL_QUIT :
				exitFlag=true;

				break;
			case SDL_KEYDOWN :
				onKeyDown(event.key);
				break;
			default:
				break;
			}
		}

#ifdef PS2
	ERenderer::ms_pkRenderer->begin();
#endif
		drawMenu();
		SDL_GL_SwapBuffers();
#ifndef PS2
		SDL_Delay(1);
#endif
	}
	Example::cleanUp();
	return 0;
}
