/*************************************************************************
 *
 * In this demo, the Meqon Particle Module is used to create a 
 * particle cloud which interacts with a number of rigid bodies. 
 * Drag the boxes around to see how they affect the particles. With
 * SPACE you can throw bombs, which will detonate after two seconds.
 * The force field module is used to simulate the explosion. Note
 * how the Bomb RigidBody is inherited from RigidBody.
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

// Size of the particle texture
#define TEX_SIZE 32

RBSphereGeometry bombGeo(0.1);
RBMaterial bombMat(1.0, 0.9, 0.2);

ParticleSystem *explPartSys;

// Create a subclass of 
class Bomb : public RigidBody{
public:
	Bomb(const Point &point) : RigidBody(point, 1.0), t(0) {
		insertElement(new RBSphereElement(&bombGeo, &bombMat));
		RBUtil::computeInertiaTensor(this);
		setDeactivationThreshold(0);
	}
	protected:
	real t;

	virtual void onUpdate(real dt){
		t+=dt;
		if (t > 2) requestNotification();
		RigidBody::onUpdate(dt);
	}

	virtual void onNotify(){
		if (t > 2) {
			// Use the force field module to detonate an explosion
			// at bomb origin of power 300. The radius of the explosion
			// is set to 3 meters. This means that the explosion will only 
			// affect bodies and particles within a radius of 3 meters.
			ForceFieldModule *ffm = (ForceFieldModule*)getEngine()->findModule(ForceFieldModuleCap);
			ffm->detonateExplosion(getOrigin(), 300, 3);

			// Emit 100 particles in random direction for the explosion.
			for(unsigned int i=0; i<100; i++){
				explPartSys->emit(getOrigin(), Vector(4*rand()/(real)RAND_MAX-2, 0.8*rand()/(real)RAND_MAX,4*rand()/(real)RAND_MAX-2), rand()/(real)RAND_MAX+2);
			}

			// Remove the bomb
			getEngine()->destroy(this);
		}
	}
};

class Particles : public Example {

	ParticleSystem *partsys;
	real angle;
	GLuint texId;

	// Generate a gaussian blob for smoke texture. This function 
	// will also load it into OpenGL.
	void genTexture(){
		int x,y;
		unsigned char *data;
		unsigned char c;
		float x2,y2;
		float a=1500;
		float k=0.15f;
		data=(unsigned char*)malloc(TEX_SIZE * TEX_SIZE * 4);
		for(y = 0; y < TEX_SIZE; y++) {
			for(x = 0; x < TEX_SIZE; x++) {
				x2=(x-TEX_SIZE/2.0f)/TEX_SIZE;
				y2=(y-TEX_SIZE/2.0f)/TEX_SIZE;
				c=(unsigned char)(a*k*(sqrt(2*k*3.14159f))*exp(-(x2*x2+y2*y2)/(2*k*k)));
				*(data + 4 * (y * TEX_SIZE + x) + 0) = 255;
				*(data + 4 * (y * TEX_SIZE + x) + 1) = 255;
				*(data + 4 * (y * TEX_SIZE + x) + 2) = 255;
				*(data + 4 * (y * TEX_SIZE + x) + 3) = c;
			}
		}
		glGenTextures(1, &texId);
		glBindTexture(GL_TEXTURE_2D, texId);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, TEX_SIZE, TEX_SIZE, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		free(data);
	}

  public:
	Particles() : Example() {
		// Load scene
		try{
			readerModule->loadXMLFromFile("data/boxes.xml");
		}
		catch(XMLParseException e){
			MEQ_CRITICAL(e);
		}
		// Create particle system for green smoke emitter
		// First parameter is maximum number of particles
		// Second parameter is particle weight
		// Third parameter is drag (lower is more drag, 1.0 is no drag)
		// Fourth parameter is acceleration vector
		// Fifth parameter is whether the particle system should be bounded
		// and thus allowed to interact with other objects.
		partsys=new ParticleSystem(1000, 0.1f, 0.2f, Vector(0,0.3f,0), true);
		partsys->setK(10);
		partsys->setD(1);
		engine->insert(partsys);
		// Block interactions between particle system and ground object
		engine->insert(new InteractionBlock(partsys, (BoundedEntity*)engine->find("ground")));

		// Create a second particle system for explosions
		explPartSys=new ParticleSystem(500, 0.2f, 0.01f, Vector(0,0.3f,0), true);
		engine->insert(explPartSys);
		engine->insert(new InteractionBlock(explPartSys, (BoundedEntity*)engine->find("ground")));

		// Genereate textures
		genTexture();

		// Initialize OpenGL to render transparent smoke polygons
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	}

	void simulate(real dt){
		//Emit particles
		for(unsigned int i=0; i<1+(unsigned int)(100*dt); i++){
			// Emit one particle
			// First parameter is particle position
			// Second parameter is particle velocity
			partsys->emit(Point(0,0,0), Vector(rnd(2)-1,rnd(0.3f),rnd(2)-1), rnd(1)+2);
		}
		Example::simulate(dt);
	}

	// Render a particle system using OpenGL
	void renderPartSys(ParticleSystem *ps, float r, float g, float b){
		Particle *part=ps->getParticles();
		glDisable(GL_LIGHTING);
		glEnable(GL_BLEND);
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, texId);
		glDepthMask(0);
		for(unsigned int i=0; i<ps->getParticleCount(); i++){
			Point pos=part[i].position;
			real l=part[i].timeLeftToLive/part[i].timeToLive;
			l = sin(l*M_PI);
			glVertex3f(pos.x, pos.y, pos.z);
			real size=0.4f-0.2*sqrt(l);
			glColor4f(r,g,b,0.4*sqrt(l));
			glPushMatrix();
			glTranslatef(pos.x, pos.y, pos.z);
			glRotatef(-viewer.getCameraYRotation(), 0, 1, 0);
			glRotatef(-viewer.getCameraXRotation(), 1, 0, 0);
			glBegin(GL_QUADS);
			glTexCoord2f(0,0);
			glVertex3f(-size,-size,0);
			  
			glTexCoord2f(1,0);
			glVertex3f(size,-size,0);
			  
			glTexCoord2f(1,1);
			glVertex3f(size,size,0);
			  
			glTexCoord2f(0,1);
			glVertex3f(-size,size,0);
			glEnd();
			glPopMatrix();
		}
		glEnable(GL_LIGHTING);
		glDisable(GL_BLEND);
		glDisable(GL_TEXTURE_2D);
		glDepthMask(1);
	}

	void render(){
		// First render the normal scene
		Example::render();
		// Now visualize the particles using OpenGL without
		// writing to the depth buffer.
		renderPartSys(partsys, 0.7, 0.9, 0.7);
		renderPartSys(explPartSys, 0.2, 0.2, 0.2);
	}

	// Throw a bomb when SPACE is pressed
	void onKeyDown(SDL_KeyboardEvent key) {
		if (key.keysym.sym==' '){ 
			Vector dir = viewer.getCameraPosition().getVectorTo(viewer.getCameraTarget());
			Bomb *bomb = new Bomb(viewer.getCameraPosition());
			bomb->setVelocity(dir.normalize().scale(3));
			engine->insert(bomb);
		}
		Example::onKeyDown(key);
	}
};
