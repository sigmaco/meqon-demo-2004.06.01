/*************************************************************************
 *
 * The scaffold is built from over 200 rigid bodies and 500 breakable
 * joints! The simulation results in over 1600 constraints which are
 * solved in real-time. Throw rocks at the scaffold with keys 1-5.
 * Note how realistic the scaffold breaks.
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

class Scaffold : public Example {
public:
	Scaffold() : Example() {
		// Adjust parameters on the solver. 10 iterations is enough.
		NewtoniqSolver *solver = (NewtoniqSolver *)rigidBodyModule->getSolver();
#ifdef PS2
		solver->setMaximumIterations(2);
#else
		solver->setMaximumIterations(10);
#endif

		// Create and insert the ground
		RigidBody *gnd=new RigidBody(Frame(Point(0, -0.25f, 0)));
		RBBoxGeometry *gndGeo = new RBBoxGeometry(10, 0.5f, 10);
		engine->insert(gndGeo);
		RBMaterial *mat = new RBMaterial(0.9f, 0.8f, 0.1f);
		engine->insert(mat);
		gnd->insertElement(new RBBoxElement(gndGeo, mat));
		engine->insertNamedItem(gnd, "ground");

		// Create the stick used vertically
		RigidBody *stick=new RigidBody(Frame(), 10);
		RBBoxGeometry *stickGeo = new RBBoxGeometry(0.1f, 0.95f, 0.1f);
		engine->insert(stickGeo);
		stick->insertElement(new RBBoxElement(stickGeo, mat));
		RBUtil::computeInertiaTensor(stick);
		stick->setType(4);

		// Avoid self-collision on scaffold. All parts of the scaffold
		// is set to type 4. This interaction block will prevent two bodies
		// of type 4 to interact.
		engine->insert(new InteractionBlock(4, 4));

		int i,j,k,l;

		// Create vertical sticks
		RigidBody *sticks[200];
		for (i=0; i<200; i++) sticks[i] = (RigidBody*)stick->clone();
#ifdef PS2
		int xcount = 5;
		int zcount = 2;
		int levels = 3;
#else
		int xcount = 9;
		int zcount = 2;
		int levels = 5;
#endif
		real x, z;
		for (l=0; l<levels; l++){
			for (j=0; j<zcount; j++){
				for (k=0; k<xcount; k++){
					int index = l*xcount*zcount+j*xcount+k;
					x = k - xcount/2.0f;
					z = j - zcount/2.0f;
					sticks[index]->setOrigin(x,0.5f+l,z);
					engine->insert(sticks[index]);
				}
			}
		}

		RigidBody *xsticks[200];
		for (i=0; i<200; i++) xsticks[i] = (RigidBody*)stick->clone();
		for (l=0; l<levels; l++){
			for (j=0; j<zcount; j++){
				for (k=0; k<xcount-1; k++){
					int index = l*xcount*zcount+j*xcount+k;
					x = k - xcount/2.0f + 0.5f;
					z = j - zcount/2.0f;
					xsticks[index]->setOrigin(x,1.0f+l,z);
					xsticks[index]->rotate(Vector(0,0,M_PI/2));
					engine->insert(xsticks[index]);
				}
			}
		}
		
		RigidBody *zsticks[200];
		for (i=0; i<200; i++) zsticks[i] = (RigidBody*)stick->clone();
		for (l=0; l<levels; l++){
			for (j=0; j<zcount-1; j++){
				for (k=0; k<xcount; k++){
					int index = l*xcount*zcount+j*xcount+k;
					x = k - xcount/2.0f;
					z = j - zcount/2.0f + 0.5f;
					zsticks[index]->setOrigin(x,1.0f+l,z);
					zsticks[index]->rotate(Vector(M_PI/2.0f,0,0));
					engine->insert(zsticks[index]);
				}
			}
		}

#ifdef PS2
		real ballBreak = 50;
		real oriBreak = 20;
#else
		real ballBreak = 100;
		real oriBreak = 50;
#endif
		RBBallJoint *bj;
		RBFixedOrientationJoint *fo;
		RBFixedJoint *fj;

		// Fixate vertical sticks to the ground
		for (j=0; j<zcount; j++){
			for (k=0; k<xcount; k++){
				int index = j*xcount+k;
				x = k - xcount/2.0f;
				z = j - zcount/2.0f;
				fj = new RBFixedJoint(gnd, sticks[index], Point(x, 0, z));
				fj->setBreakThreshold(150);
				engine->insert(fj);
			}
		}

		// Connect sticks with ball joints and fixed orientation joints
		for (l=0; l<levels-1; l++){
			for (j=0; j<zcount; j++){
				for (k=0; k<xcount; k++){
					int index = l*xcount*zcount + j*xcount + k;
					x = k - xcount/2.0f;
					z = j - zcount/2.0f;
					bj = new RBBallJoint(sticks[index], sticks[index+xcount*zcount], Point(x, l+1.0f, z));
					bj->setBreakThreshold(ballBreak);
					engine->insert(bj);
					fo = new RBFixedOrientationJoint(sticks[index], sticks[index+xcount*zcount]);
					fo->setBreakThreshold(oriBreak);
					engine->insert(fo);
				}
			}
		}

		// Connect sticks with ball joints and fixed orientation joints
		for (l=0; l<levels; l++){
			for (j=0; j<zcount; j++){
				for (k=0; k<xcount-1; k++){
					int index = l*xcount*zcount + j*xcount + k;
					x = k - xcount/2.0f;
					z = j - zcount/2.0f;
					bj = new RBBallJoint(xsticks[index], sticks[index], Point(x, l+1.0f, z));
					bj->setBreakThreshold(ballBreak);
					engine->insert(bj);
					bj = new RBBallJoint(xsticks[index], sticks[index+1], Point(x+1.0f, l+1.0f, z));
					bj->setBreakThreshold(ballBreak);
					engine->insert(bj);
					fo = new RBFixedOrientationJoint(xsticks[index], sticks[index]);
					fo->setBreakThreshold(oriBreak);
					engine->insert(fo);
				}
			}
		}
		
		// Connect sticks with ball joints and fixed orientation joints
		for (l=0; l<levels; l++){
			for (j=0; j<zcount-1; j++){
				for (k=0; k<xcount; k++){
					int index = l*xcount*zcount + j*xcount + k;
					x = k - xcount/2.0f;
					z = j - zcount/2.0f;
					bj = new RBBallJoint(zsticks[index], sticks[index], Point(x, l+1.0f, z));
					bj->setBreakThreshold(ballBreak);
					engine->insert(bj);
					bj = new RBBallJoint(zsticks[index], sticks[index+xcount], Point(x, l+1.0f, z+1.0f));
					bj->setBreakThreshold(ballBreak);
					engine->insert(bj);
					fo = new RBFixedOrientationJoint(zsticks[index], sticks[index]);
					fo->setBreakThreshold(oriBreak);
					engine->insert(fo);
				}
			}
		}

		// Adjust camera position
		viewer.setCameraPosition(Point(-5,3,-8));
	}

	void onKeyDown(SDL_KeyboardEvent key) {
		real mass=0;
		real radius=0;
		// Determine size and mass
		if (key.keysym.sym=='1'){ mass=10; radius=0.2f; }
		if (key.keysym.sym=='2'){ mass=40; radius=0.5f; }
		if (key.keysym.sym=='3'){ mass=200; radius=0.8f; }
		if (key.keysym.sym=='4'){ mass=1000; radius=1.2f; }
		if (key.keysym.sym=='5'){ mass=3000; radius=2.0f; }
		if (mass>0){
			// Create ball and insert into engine with initial
			// velocity chosen from camera angle
			RigidBody *ball=new RigidBody(Frame(), mass);
			ball->insertElement(new RBSphereElement(new RBSphereGeometry(radius), new RBMaterial(0.9f,0.8f,0.1f)));
			RBUtil::computeInertiaTensor(ball);
			Point p = viewer.getCameraPosition();
			p = p + Vector(-2,0,2);
			Point t = viewer.getCameraTarget();
			t = t + Vector(0,1,0);
			Vector dir = p.getVectorTo(t).normalize();
			ball->setOrigin(p+dir.scale(2));
			ball->setVelocity(dir.scale(30)+Vector(0,5,0));
			engine->insert(ball);
		}
		Example::onKeyDown(key);
	}

	void render(){
		Example::render();
		glColor3f(0.7,0.8,0.7);
#ifdef PS2
		viewer.drawText(-0.7,0.9, "Press shoulder buttons to throw balls!");
#else
		viewer.drawText(-0.7,0.9, "Press 1-5 to throw balls!");
#endif
	}
};
