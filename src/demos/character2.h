/*************************************************************************
 *
 * This example demonstrates limb controllers in the character module.
 * Limb controllers are used to move bones in a character very much like 
 * I.K. Limb controllers in this example are used to make a character walk
 * without any animation. All animations are procedural. 
 *
 * Aim with mouse pointer and throw balls with 1-4. When a ball gets close
 * to a character it tries to smash away the ball with it's arms. When a
 * character gets upset he will raise his arms over his head and run.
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

#define AMMO_COUNT 20

class Dude {
	Engine *engine;
	RigidBody *gnd;
	Character *character;
	CharacterUprightLock *upright;
	CharacterHeightLock *hLock;
	CharacterAnimator *animator;
	CharacterLimbController *lHand;
	CharacterLimbController *rHand;
	CharacterLimbController *lFoot;
	CharacterLimbController *rFoot;
	real footLift;
	real footWidth;
	real handLift;
	real handWidth;
	real stepLength;
	real cycleSpeed;
	RBJoint *footJoint;
	real timer;
	real madTimer;
	real deadTimer;
	bool dead;
public:

	Dude(Engine* e, ReaderModule *readerModule, RigidBody *g, int counter)
	{
		engine = e;
		gnd = g;

		timer = 0;
		madTimer = -15;
		deadTimer = -15;

		dead = false;

		char dir[100];
		itoa(counter, dir, 10);
		try{
			readerModule->getInputItemContainer()->setDirectory(dir);
			readerModule->loadXMLFromFile("data/charactertest.xml");
		} catch(XMLParseException e){
			MEQ_CRITICAL(e);
		}
		readerModule->getInputItemContainer()->setDirectory("/");
		String ch(dir);
		ch += "/character";
		character = (Character*)engine->find(ch.getArray());

		upright = new CharacterUprightLock(character->getBone("pelvis"), Vector(0,1,0), 5000, 1000, 1000);
		engine->insert(upright);

		hLock = new CharacterHeightLock(character->getBone("pelvis"), Vector(0,-1,0), 1.1, 5000, 1000);
		engine->insert(hLock);

		lHand = new CharacterLimbController(character->getBone("leftlowerarm"), character->getBone("pelvis"), Point(0.3,0,0), Point(0,2,0), 0, 10);
		engine->insert(lHand);

		rHand = new CharacterLimbController(character->getBone("rightlowerarm"), character->getBone("pelvis"), Point(0.3,0,0), Point(0,2,0), 0, 10);
		engine->insert(rHand);

		lFoot = new CharacterLimbController(character->getBone("leftfoot"), character->getBone("pelvis"), Point(0.05,0,0), Point(0,0,0), 1000, 10);
		engine->insert(lFoot);

		rFoot = new CharacterLimbController(character->getBone("rightfoot"), character->getBone("pelvis"), Point(0.05,0,0), Point(0,0,0), 1000, 10);
		engine->insert(rFoot);

		animator = new CharacterAnimator(character);
		engine->insert(animator);
		animator->setStrength(0);

		animator->setMaximumAngularVelocity(10);
		animator->setMasterStrength(0.5);
		for (unsigned int i=0; i<character->getBoneCount(); i++){
			animator->setTarget(i, character->getBone(i)->getFrame());
		}
		animator->setStrength(character->getBoneIndex("head"), 2);
		animator->setStrength(character->getBoneIndex("spine"), 2);

		setPreset(1);

		footJoint = NULL;
	}

	void setPreset(int i){
		switch(i){
			case 1:
				footLift = 0.3;
				footWidth = 0.1;
				handLift = -0.05;
				handWidth = 0.3;
				stepLength = 0.4;
				cycleSpeed = 5;
				break;
			case 2:
				footLift = 0.4;
				footWidth = 0.15;
				handLift = 0.8;
				handWidth = 0.4;
				stepLength = 0.5;
				cycleSpeed = 10;
				break;
		}
	}

	Character* getCharacter(){
		return character;
	}

	void simulate(real dt, RigidBody *ammo){
		if (footJoint){
			engine->destroy(footJoint);
			footJoint = NULL;
		}

		Point pelvis = character->getBone("pelvis")->getAbsoluteFrame().getOrigin();

		if (pelvis.getMagnitude() > 15){
			Frame f(Point(0,2,0)); 
			f.rotate(0,0,1.54f);
			character->getBone("pelvis")->setFrame(f);
			character->reshape();
			character->resetDynamics();
		}

		Point spine = character->getBone("spine")->getAbsoluteFrame().getOrigin();
		Point head = character->getBone("head")->getAbsoluteFrame().getOrigin();
		Vector front = character->getBone("pelvis")->getAbsoluteFrame().getBase().getColumnVector(2);
		Vector side = character->getBone("pelvis")->getAbsoluteFrame().getBase().getColumnVector(1);
		Point ground = pelvis;
		ground.y = 0;
		if (pelvis.y<1.2 && !dead){
			lHand->setStrength(200);
			rHand->setStrength(200);
			lFoot->setStrength(100*cycleSpeed);
			rFoot->setStrength(100*cycleSpeed);
			lHand->setTargetPoint(pelvis-side.scale(handWidth)-front.scale(stepLength*sinr(timer*cycleSpeed))+Vector(0,handLift,0));
			rHand->setTargetPoint(pelvis+side.scale(handWidth)+front.scale(stepLength*sinr(timer*cycleSpeed))+Vector(0,handLift,0));
			lFoot->setTargetPoint(ground-side.scale(footWidth)+front.scale(stepLength*sinr(timer*cycleSpeed))+Vector(0,cosr(timer*cycleSpeed)>0?footLift:0,0));
			rFoot->setTargetPoint(ground+side.scale(footWidth)-front.scale(stepLength*sinr(timer*cycleSpeed))+Vector(0,cosr(timer*cycleSpeed)>0?0:footLift,0));

			if (cosr(timer*cycleSpeed)>0) {
				Point footPos = character->getBone("rightfoot")->getRigidBody()->getOrigin();
				if (footPos.y<0.1){
					footJoint = new RBFixedJoint(character->getBone("rightfoot")->getRigidBody(), gnd, footPos);
					engine->insert(footJoint);
				}
			} else {
				Point footPos = character->getBone("leftfoot")->getRigidBody()->getOrigin();
				if (footPos.y<0.1){
					footJoint = new RBFixedJoint(character->getBone("leftfoot")->getRigidBody(), gnd, footPos);
					engine->insert(footJoint);
				}
			}
		} else {
			lHand->setStrength(0);
			rHand->setStrength(0);
			lFoot->setStrength(0);
			rFoot->setStrength(0);
		}

		if (ammo){
			Point ball = ammo->getOrigin();
			Vector ballvel = ammo->getVelocity();
			real balldist = (ball-pelvis).getLength();
			if (balldist<5 && ballvel.getLength()>2 && (ball-pelvis).dot(front)>0 && front.dot(ballvel)<0)
			{
				lHand->setStrength(min(1000, 5000/(balldist*balldist)));
				rHand->setStrength(min(1000, 5000/(balldist*balldist)));
				lHand->setTargetPoint(ball);
				rHand->setTargetPoint(ball);
			} 
		} 

		if (dead && timer>deadTimer+10){
			dead = false;
			character->touch();
			animator->setMasterStrength(0.5);
			upright->setK(5000);
			upright->setD(1000);
			upright->setRotD(200);
			hLock->setK(5000);
			hLock->setD(1000);
		}
		if (upright->getDeviation()>0.3 && timer>deadTimer+15){
			if (!dead){
				deadTimer = timer;
				dead = true;
				animator->setMasterStrength(0);
				upright->setK(0);
				upright->setD(0);
				upright->setRotD(0);
				hLock->setK(0);
				hLock->setD(0);
			}
		} else if(upright->getDeviation()>0.15 && timer>deadTimer+15){
			setPreset(2);
			madTimer = timer;
		} else if(timer>madTimer+5)
		{
			setPreset(1);
		}

		timer += dt;
	}
};


class ProceduralWalk : public Example {
	Array<Dude*> dudes;
	RBMaterial *mat;
	int dudeCounter;
	int mousex, mousey;
	RigidBody *ammo[AMMO_COUNT];
	RigidBody *gnd;
	RBSphereGeometry *ammoSphereGeo;
	int ammoCount;
	real dudeTimer;
	friend class Dude;
public:
	ProceduralWalk() : Example(){
		//rigidBodyModule->setActivationThreshold(0.001);

		// Create and insert the ground
		mat=new RBMaterial(1.1f, 0.9f, 0.1f);
		gnd=new RigidBody(Frame(Point(0,-0.25,0)));
		RBBoxGeometry *gndGeo = new RBBoxGeometry(100,0.5,100);
		gnd->insertElement(new RBBoxElement(gndGeo, mat));
		gnd->setType(2);
		engine->insertNamedItem(gnd, "ground");
		engine->insert(gndGeo);
		engine->insert(mat);

		//Setup rigid body module
		((NewtoniqSolver*)rigidBodyModule->getSolver())->setMaximumIterations(10);

		dudeCounter = 0;
		spawnDude();

		viewer.setCameraPosition(Point(0,2,10));

		ammoSphereGeo = new RBSphereGeometry(0.2);
		engine->insert(ammoSphereGeo);
		ammoCount = 0;
		for (unsigned int i=0; i<AMMO_COUNT; i++) ammo[i] = NULL;
		dudeTimer = 0;
	}

	void spawnDude(){
		dudes.insert(new Dude(engine, readerModule, gnd, dudeCounter++));
	}

	void throwSphere(real power){
		Vector ahead = (viewer.getCameraTarget()-viewer.getCameraPosition()).normalize();
		Frame frame (viewer.getCameraPosition()+ahead);
		ammoCount++;
		ammoCount = ammoCount % AMMO_COUNT;
		if(ammo[ammoCount] == NULL){
			ammo[ammoCount] = new RigidBody(frame, (real)25.0);
			ammo[ammoCount]->insertElement(new RBSphereElement(ammoSphereGeo, mat));
			RBUtil::computeInertiaTensor(ammo[ammoCount]);
			ammo[ammoCount]->setType(5);
			engine->insert(ammo[ammoCount]);
		}
		ammo[ammoCount]->setFrame(frame);
		ammo[ammoCount]->setVelocity(viewer.getPixelDirection((mousex-(float)viewer.getWidth()/2)*1.2+(float)viewer.getWidth()/2,
														    (mousey-(float)viewer.getHeight()/2)*1.2+(float)viewer.getHeight()/2).normalize().scale(power));
	}

	void onMouseMotion(SDL_MouseMotionEvent motion)
	{
		mousex = motion.x;
		mousey = motion.y;
		Example::onMouseMotion(motion);
	}

	void onKeyDown(SDL_KeyboardEvent key) {
		unsigned int i;
		switch(key.keysym.sym) {
		case SDLK_1:
			throwSphere(10);
			break;
		case SDLK_2:
			throwSphere(20);
			break;
		case SDLK_3:
			throwSphere(40);
			break;
		case SDLK_4:
			throwSphere(60);
			break;
		case SDLK_e:
			for (i=0; i<dudes.getCardinality(); i++)
				dudes[i]->setPreset(1);
			break;
		case SDLK_r: 
			for (i=0; i<dudes.getCardinality(); i++)
				dudes[i]->setPreset(2);
			break;
		default: 
			break;
		}

		Example::onKeyDown(key);
	}

	void simulate(real dt){
		dudeTimer+=dt;
		if (dudeTimer>1 && dudes.getCardinality() < 10){
			spawnDude();
			dudeTimer = 0;
		}
		for (unsigned int i=0; i<dudes.getCardinality(); i++)
			dudes[i]->simulate(dt, ammoCount>0?ammo[ammoCount % AMMO_COUNT]:NULL);

		Example::simulate(dt);

	}
};
