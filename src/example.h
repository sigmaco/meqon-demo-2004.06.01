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

#ifndef EXAMPLE_H
#define EXAMPLE_H

#ifdef WIN32
#define AUDIO
#include <windows.h>
#endif

#if defined(__APPLE__) || defined(MACOSX)
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#include <GLUT/glut.h>
#else
#include <GL/gl.h>
#include <GL/glu.h>
#include "GL/glut.h"
#endif


#include "SDL.h"

#include <iostream>
#include <stdlib.h>

#include "meq_sdk.h"
#include "meq_viewer.h"

#define MOVIE_FPS		30
#define	MOVIE_SUBSTEPS	6

using namespace meq;

/*! \mainpage Meqon Example Class
 * Example is a utility class designed to aid in the developement of
 * the Megon SDK samples and other simple test applications.
 * It takes care of housekeeping chores such as SDL initialization,
 * event handling, simulation stepping, OpenGL visualization, camera control,
 * user-scene interaction and simple sound replay.
 */
class Example {

public:

	/*! Reference to meqon physics engine */
	Engine *engine;

	/*! Reader instance */
	ReaderModule *readerModule;
	RigidBodyModule *rigidBodyModule;
	SerializeModule* serializeModule;
	VLTModule* vltModule;

	/*! Viewer instance */
	Viewer viewer;
	

	////////////////////////////////////////////////////////////////////////////
	/*!
	Initialization method. Call this first. It will open a window
	and set up the environment.
	\param
	width Width (in pixels) of the application window.
	\param
	height height (in pixels) of the application window.
	*/
	////////////////////////////////////////////////////////////////////////////
	static void initialize(int width, int height);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Call this before exit.
	*/
	////////////////////////////////////////////////////////////////////////////
	static void cleanUp();

	////////////////////////////////////////////////////////////////////////////
	/*!
	Constructor
	\param
	width Width (in pixels) of the application window.
	\param
	height height (in pixels) of the application window.
	*/
	////////////////////////////////////////////////////////////////////////////
	Example();

	////////////////////////////////////////////////////////////////////////////
	/*!
	Destructor
	*/
	////////////////////////////////////////////////////////////////////////////
	virtual ~Example();

	////////////////////////////////////////////////////////////////////////////
	/*!
	Load a .wav sample from a file.
	The .wav fil
	\param
	file Filename of the .wav to be loaded.
	\return 
	Index of the loaded sample. This can be passed to playWAV in order
	to play the sample. A negative return value indicates failure.
	*/
	////////////////////////////////////////////////////////////////////////////
	int loadWAV(const char* file);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Play a previously loaded .wav sample.
	\param
	index Index of the sample. The value returned by loadWAV.
	*/
	////////////////////////////////////////////////////////////////////////////
	void playWAV(int index);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Set the maximum value for mouse force.
	\param
	force Maximum mouse force value in N.
	*/
	////////////////////////////////////////////////////////////////////////////
	void setMaxForce(real force);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Get the maximum value for mouse force.
	\return
	Maximum mouse force value in N.
	*/
	////////////////////////////////////////////////////////////////////////////
	real getMaxForce() const;

	////////////////////////////////////////////////////////////////////////////
	/*!
	Set the maximum value for mouse impulse. This is the impulse equivalent of
	setMaxForce.
	\param
	impulse Maximum mouse impulse value in N*s.
	*/
	////////////////////////////////////////////////////////////////////////////
	void setMaxImpulse(real impulse);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Get the maximum value for mouse impulse. This is the impulse equivalent of
	getMaxForce.
	\return
	Maximum mouse impulse value in N*s.
	*/
	////////////////////////////////////////////////////////////////////////////
	real getMaxImpulse() const;

	////////////////////////////////////////////////////////////////////////////
	/*!
	Set the spring stiffness, used when mouse force mode is spring.
	\param
	stiffness Spring stiffness in N/m.
	*/
	////////////////////////////////////////////////////////////////////////////
	void setMouseSpring(real stiffness);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Get the spring stiffness, used when mouse force mode is spring.
	\return
	Spring stiffness in N/m.
	*/
	////////////////////////////////////////////////////////////////////////////
	real getMouseSpring() const;

	////////////////////////////////////////////////////////////////////////////
	/*!
	Set the spring damping, used when mouse force mode is spring.
	\param
	damping Spring damping in N/m/s.
	*/
	////////////////////////////////////////////////////////////////////////////
	void setMouseDamper(real damping);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Get the spring damping, used when mouse force mode is spring.
	\return
	Spring damping in N/m/s.
	*/
	////////////////////////////////////////////////////////////////////////////
	real getMouseDamper() const;

	////////////////////////////////////////////////////////////////////////////
	/*!
	Set the mouse force, used when mouse force mode is push.
	\param
	force Mouse force in N.
	*/
	////////////////////////////////////////////////////////////////////////////
	void setMouseForce(real force);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Get the mouse force, used when mouse force mode is push.
	\return
	Mouse force in N.
	*/
	////////////////////////////////////////////////////////////////////////////
	real getMouseForce() const;

	////////////////////////////////////////////////////////////////////////////
	/*!
	Set the pause state of the simulation.
	\param
	paused The desired pause state.
	*/
	////////////////////////////////////////////////////////////////////////////
	void setPaused(const bool paused);
	
	////////////////////////////////////////////////////////////////////////////
	/*!
	Get the pause state of the simulation.
	\return
	The pause state.
	*/
	////////////////////////////////////////////////////////////////////////////
	bool getPaused() const;

	////////////////////////////////////////////////////////////////////////////
	/*!
	Toggle the pause state of the simulation.
	*/
	////////////////////////////////////////////////////////////////////////////
	void togglePaused();

	////////////////////////////////////////////////////////////////////////////
	/*!
	Main loop of the Example object. Called by client applications.
	*/
	////////////////////////////////////////////////////////////////////////////
	void run();

	////////////////////////////////////////////////////////////////////////////
	/*!
	Enable disable screen capture recording
	*/
	////////////////////////////////////////////////////////////////////////////
	void setRecording(bool recording){
		record=recording;
	}

protected:

	//
  // simulation state
	//
	Timer timer;	// timer instance - used to calculate appropriate simulation timestep
	int	frame;		// frame counter
	bool paused;	// pause state flag

	//
	// picking & mouse-force
	//
	// enumeration of the various mouse-force modes
	enum ForceMode {
		FORCEMODE_NONE=0,			// no mouse force
		FORCEMODE_RB_SPRING=1,		// mouse acts as a spring on a rb
		FORCEMODE_RB_PUSH=2,		// mouse pushes rb objects away from viewer
		FORCEMODE_BONE_SPRING=3,	// mouse acts as a spring on a bone
		FORCEMODE_BONE_PUSH=4		// mouse pushes bones away from viewer
	};

	RigidBody *mouseAnchor;					// mouse picking body
	RBSpringDamper *mouseJoint;				// mouse picking joint
	RigidBody *pickRB;					// RigidBody influenced by mouse-force
	Point pickPointRB;					// point in local object coordinates where mouse-force is applied
	Vector pickNormalRB;					// not used
		
	ForceMode forceMode;					// current mouse-force mode
	Vector pickDirection;					// vector pointing from the viewer to the pick-point
	real pickDistance;					// distance from viewer to the pick-point along pickDirection
	real pickTime;						// timestamp for when object was picked
	real pickThreshold;
	real mouseForce;					// mouse force strength in (N) when in push mode
	real mouseSpring;					// mouse force spring stiffness in (N/m) when in spring mode
	real mouseDamper;					// mouse force spring damping in (N/m/s) when in spring mode
	real maxImpulse;					// maximum impulse magnitude for mouse force - to prevent accidents
	real maxForce;						// maximum force magnitude for mouse force - to prevent accidents
	real simulationTime;				// accumulated simulation time
	real simTimeReal;					// real simulation time last step
	int numSteps;						// number of simulation steps
	//
	// sound
	//
	struct SoundSample;
	Array<SoundSample> samples;	// array of loaded sound samples
	#ifdef AUDIO
	static SDL_AudioSpec audioSpec;			// format of the sound device
	#endif

	bool showProfiling;
	bool record;
	bool slowMotion;
	bool exitFlag;
	bool singleStep;
	bool singleStepTakeStepFlag;
	static SDL_Surface *screen;
	static int width;
	static int height;

	////////////////////////////////////////////////////////////////////////////
	/*!
	Save screen buffer to disk
	*/
	////////////////////////////////////////////////////////////////////////////
	void recordFrame();

	////////////////////////////////////////////////////////////////////////////
	/*!
	Dispatcher for SDL events. Called by run.
	*/
	////////////////////////////////////////////////////////////////////////////
	void dispatch();
	
	////////////////////////////////////////////////////////////////////////////
	/*!
	Event handler for SDL_QUIT.
	\param quit SDL_QuitEvent structure (see SDL documentation for details)
	*/
	////////////////////////////////////////////////////////////////////////////
	virtual void onQuit(SDL_QuitEvent quit);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Event handler for SDL_MOUSEBUTTONDOWN.
	\param button SDL_MouseButtonEvent structure (see SDL documentation for details)
	*/
	////////////////////////////////////////////////////////////////////////////
	virtual void onMouseDown(SDL_MouseButtonEvent button);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Event handler for SDL_MOUSEBUTTONUP.
	\param button SDL_MouseButtonEvent structure (see SDL documentation for details)
	*/
	////////////////////////////////////////////////////////////////////////////
	virtual void onMouseUp(SDL_MouseButtonEvent button);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Event handler for SDL_MOUSEMOTION.
	\param motion SDL_MouseMotionEvent structure (see SDL documentation for details)
	*/
	////////////////////////////////////////////////////////////////////////////
	virtual void onMouseMotion(SDL_MouseMotionEvent motion);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Event handler for SDL_KEYDOWN.
	\param key SDL_KeyboardEvent structure (see SDL documentation for details)
	*/
	////////////////////////////////////////////////////////////////////////////
	virtual void onKeyDown(SDL_KeyboardEvent key);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Event handler for SDL_KEYUP.
	\param key SDL_KeyboardEvent structure (see SDL documentation for details)
	*/
	////////////////////////////////////////////////////////////////////////////
	virtual void onKeyUp(SDL_KeyboardEvent key);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Event handler for other SDL events.
	Overload this function to react on other events than those for which there
	are specific handlers.
	\param event SDL_Event structure (see SDL documentation for details)
	*/
	////////////////////////////////////////////////////////////////////////////
	virtual void onEvent(SDL_Event event);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Advances the simulation. Called by run.
	*/
	////////////////////////////////////////////////////////////////////////////
	virtual void simulate(real dt);

	////////////////////////////////////////////////////////////////////////////
	/*!
	Renders the scene. Called by run.
	*/
	////////////////////////////////////////////////////////////////////////////
	virtual void render();

	////////////////////////////////////////////////////////////////////////////
	/*!
	Return accumulated simulation time.
	*/
	////////////////////////////////////////////////////////////////////////////
	real getSimulationTime(){
		return simulationTime;
	}
};


////////////////////////////////////////////////////////////////////////////
// Example - implementation
////////////////////////////////////////////////////////////////////////////

Uint32 audio_len;

Uint8 *audio_pos;

SDL_Surface *Example::screen = NULL;
int Example::width=0;
int Example::height=0;
#ifdef AUDIO
SDL_AudioSpec Example::audioSpec;			// format of the sound device
#endif

void fill_audio(void *udata, Uint8 *stream, int len)
{
	#ifdef AUDIO
	// only play if we have data left
	if ( audio_len > 0 ) {
		// mix in as much as possible
		len = ( (unsigned int)len > audio_len ? audio_len : len );
		memcpy(stream, audio_pos, len);
		//SDL_MixAudio(stream, audio_pos, len, SDL_MIX_MAXVOLUME);
		audio_pos += len;
		audio_len -= len;
	}
	#endif
}

// structure used to store information on loaded wave samples
struct Example::SoundSample {
	Uint8 *data;	// data bufer
	Uint32 size;	// data buffer size
};

inline real rnd(real max) { 
	return max*rand()/(real)RAND_MAX;
} 

void Example::initialize(int w, int h) {
	width=w;
	height=h;
	// Open a window with an OpenGL context. Please check SDL manual for details.
	SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
	atexit(SDL_Quit);
	SDL_WM_SetCaption("Meqon Game Dynamics Demo", NULL);
	SDL_WM_SetIcon(SDL_LoadBMP("data/ball.bmp"), NULL);
	SDL_GL_SetAttribute( SDL_GL_DOUBLEBUFFER, 1);
	//SDL_GL_SetAttribute( SDL_GL_STENCIL_SIZE, 8);
	SDL_GL_SetAttribute( SDL_GL_DEPTH_SIZE, 16);
	screen = SDL_SetVideoMode( width, height, 32, SDL_OPENGL);
	if(screen == NULL ) {
		std::cerr << "Couldn't set GL mode: " << SDL_GetError() << std::endl;
		exit(1);
	}

	glEnable(GL_DEPTH_TEST);
	glClearColor(0, 0, 0, 0);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDisable(GL_BLEND);

	#ifdef AUDIO
	//initialize audio
	SDL_AudioSpec desired;
	
	desired.freq=22050;
	desired.format=AUDIO_U8;
	desired.channels=1;
	desired.samples=1024;
	desired.callback=fill_audio;
	desired.userdata=NULL;

	audio_pos=NULL;
	audio_len=0;

	if ( SDL_OpenAudio(&desired, &audioSpec) < 0 ){
		fprintf(stderr, "Couldn't open audio: %s\n", SDL_GetError());
		exit(-1);
	}

	SDL_PauseAudio(0);
	#endif
}

void Example::cleanUp() {
	#ifdef AUDIO
	SDL_CloseAudio();
	#endif
}

Example::Example() {
	// create the default engine
	//engine = new Engine(new SphereProximityDetector());
  	//engine = new Engine(new TwinBoxProximityDetector());
  	//engine = new Engine(new HashGridProximityDetector());
	//engine = new Engine(new SweepPruneTwinBoxProximityDetector());
	engine = new Engine(new SweepPruneProximityDetector());
	//engine->setScale(1);
	//engine->setBoundsEnlargementFactor(0);
	//engine = new Engine(NULL);
	engine->insert(new ParticleModule());
	engine->insert(new ForceFieldModule());
	engine->insert(new VehicleModule());
	engine->insert(new LiquidSurfaceModule());
	engine->insert(new CharacterModule());
	serializeModule = new SerializeModule();
	engine->insert(serializeModule);
	vltModule = new VLTModule(new VLTIterativeSolver());
	engine->insert(vltModule);

	//insert the reader module
	readerModule=new ReaderModule();
	engine->insert(readerModule);

	//insert the rb module
	NewtoniqSolver *newSolver = new NewtoniqSolver();
	rigidBodyModule = new RigidBodyModule(newSolver);
	rigidBodyModule->setDeactivationThreshold(0.04f );
	rigidBodyModule->setActivationThreshold(0.01f);
	engine->insert(rigidBodyModule);

 	engine->insertNamedItem(new Gravity(Vector(0,-10,0)), "gravity");
	//engine->setInteractionMode(Engine::ONLY_ACTIVE);
	mouseAnchor = new RigidBody();
	engine->insert(mouseAnchor);

	// initialize viewer
	Viewer::init(width, height);
	viewer.setCameraPosition(Point(0,1,2));
	viewer.setCameraTarget(Point(0,0,0));

	// initialize state variables
	paused=true;
	frame=0;
	simulationTime=0;
	record=0;
	slowMotion=false;
	showProfiling=false;
	exitFlag=false;
	singleStep=false;
	singleStepTakeStepFlag = false;
	numSteps = 1;
	pickRB = NULL;
	forceMode=FORCEMODE_NONE;
	simTimeReal = 0.01f;

	// initialize mouse force variables
	mouseForce=(real)0.2;
	mouseSpring=1000;
	mouseDamper=1000;
	maxImpulse=5;
	maxForce=100;
}

Example::~Example() {
	#ifdef AUDIO
	for(unsigned int i=0; i<samples.getCardinality(); i++)
		SDL_FreeWAV(samples[i].data);
	#endif
	engine->destroyAll();
	delete engine;
}

int Example::loadWAV(const char* file) {
	#ifdef AUDIO
	SDL_AudioSpec wav;
	SoundSample sample;
	if( SDL_LoadWAV(file, &wav, &sample.data, &sample.size) == NULL ){
		fprintf(stderr, "Could not open test.wav: %s\n", SDL_GetError());
		return -1;
	}		
	samples.insert(sample);
	return samples.getCardinality()-1;
	#else
	return 0;
	#endif
}

void Example::playWAV(int index) {
	#ifdef AUDIO
	SDL_PauseAudio(1);
	SDL_LockAudio();
	audio_pos=samples[index].data;
	audio_len=samples[index].size;
	SDL_UnlockAudio();
	SDL_PauseAudio(0);
	#endif
}

void Example::setMaxForce(real force) { setMaxImpulse(engine->getTimeStep()*force); }

real Example::getMaxForce() const { return getMaxImpulse()/engine->getTimeStep(); }

void Example::setMaxImpulse(real impulse) { maxImpulse=impulse; }

real Example::getMaxImpulse() const { return maxImpulse; }

void Example::setMouseSpring(real stiffness) { mouseSpring=stiffness; }

real Example::getMouseSpring() const { return mouseSpring; }

void Example::setMouseDamper(real damping) { mouseDamper=damping; }

real Example::getMouseDamper() const { return mouseDamper; }

void Example::setMouseForce(real force) { mouseForce=force; }

real Example::getMouseForce() const { return mouseForce; }

void Example::setPaused(const bool paused) { this->paused=paused; }

bool Example::getPaused() const { return paused; }

void Example::togglePaused() { paused=!paused; }

void Example::run() {
	setPaused(false);
	// main simulation loop
	while(!exitFlag) {
		// dispatch SDL events
		dispatch();
		// simulate the physical world
		if(!paused) {
			if (record){
				for(int i=0; i<MOVIE_SUBSTEPS; i++){
					real dt = 1/(real)MOVIE_FPS/(real)MOVIE_SUBSTEPS;
					if (slowMotion) dt*=0.1f;
					simulate(dt);
					simulationTime+=dt;
				}
			} else if (!singleStep || (singleStep&&singleStepTakeStepFlag))			{
				real realDt = timer.getTime();
				timer.reset();

				if (realDt>0.02f) 
					realDt=0.02f;

				numSteps = (int)(0.005f / simTimeReal);
				real dt;
				
				if (singleStep){
					dt = 0.01f;
					numSteps = 1;
				} else if (numSteps <= 1){
					dt = realDt;
					numSteps = 1;
				} else {
					if (numSteps > 5) numSteps = 5;
					dt = realDt / (real)numSteps;
				}

				if (slowMotion) dt*=0.1f;
				if (dt>0.02f) 
					dt=0.02f;
				for (int s=0; s<numSteps; s++){
					Timer physicsTimer;
#ifdef MEQ_PROFILING 
					Profiler::reset();
#endif
					simulate(dt);
					simTimeReal = physicsTimer.getTime();
					simulationTime+=dt;
				}
				/*
				simulate(realDt);
				simulationTime+=realDt;
				*/
				singleStepTakeStepFlag=false;
			}
			frame++;
		}

		// render the scene
		render();
		glFlush();
		// swap buffers

		SDL_GL_SwapBuffers();

		// Screen capture
		if (record) recordFrame();
	}
}

void Example::recordFrame(){
		glFlush();
		glFinish();
		glReadBuffer(GL_FRONT);
		unsigned char *frameBuffer=(unsigned char *)malloc(viewer.getWidth()*viewer.getHeight()*32);
		glReadPixels(0, 0, viewer.getWidth(), viewer.getHeight(), GL_RGB, GL_UNSIGNED_BYTE, frameBuffer);
		unsigned char *frameBuffer2=(unsigned char *)malloc(viewer.getWidth()*viewer.getHeight()*32);
		for(unsigned int y=0; y<viewer.getHeight(); y++){
			memcpy(frameBuffer2+y*viewer.getWidth()*3, frameBuffer+(viewer.getHeight()-y)*viewer.getWidth()*3, viewer.getWidth()*3);
		}
		SDL_Surface *surface=SDL_CreateRGBSurfaceFrom(frameBuffer2, viewer.getWidth(), viewer.getHeight(), 24, viewer.getWidth()*3, 0x000000ff, 0x0000ff00, 0x00ff0000, 0x000000);
		char fileName[100];
		sprintf(fileName, "movie/shot%05d.bmp", frame);
		SDL_SaveBMP(surface, fileName);
		free(frameBuffer2);
		free(frameBuffer);
}
		
void Example::dispatch() {
	SDL_Event event;	
	while(SDL_PollEvent(&event)) {
		switch(event.type) {
		case SDL_QUIT :
			onQuit(event.quit);
			break;
		case SDL_MOUSEBUTTONDOWN:
			onMouseDown(event.button);
			break;
		case SDL_MOUSEBUTTONUP :
			onMouseUp(event.button);
			break;
		case SDL_MOUSEMOTION :
			onMouseMotion(event.motion);
			break;
		case SDL_KEYDOWN :
			onKeyDown(event.key);
			break;
		case SDL_KEYUP :
			onKeyUp(event.key);
			break;
		default :
			onEvent(event);
			break;
		}
	}
}

void Example::onQuit(SDL_QuitEvent quit) {
	exit(0);
}

void Example::onMouseDown(SDL_MouseButtonEvent button) {
	if (button.button==SDL_BUTTON_LEFT) {
		pickDirection=viewer.getPixelDirection(button.x,button.y);
		Array<int> avoid;
		avoid.insert(-1);

		// raycast for rigid bodies
		bool rbPicked = rigidBodyModule->raycast(viewer.getCameraPosition(),pickDirection,&pickRB,&pickPointRB,&pickNormalRB, NULL, &avoid) && pickRB->isDynamic();
		real rbDistance = viewer.getCameraPosition().getDistanceTo(pickPointRB);
		
		if (rbPicked) {
			forceMode = FORCEMODE_RB_SPRING;
		} else {
			forceMode = FORCEMODE_NONE;
		}

		if(forceMode == FORCEMODE_RB_SPRING){
			pickDistance = rbDistance;
			pickRB->setActive(true);
			pickThreshold = pickRB->getDeactivationThreshold();
			pickRB->setDeactivationThreshold(0);
			real k = pickRB->getMass()*300;
			mouseAnchor->setOrigin(pickPointRB);
			mouseJoint = new RBSpringDamper(mouseAnchor, pickPointRB, pickRB, pickPointRB, k, k*0.2f, 0);
			engine->insert(mouseJoint);
			pickPointRB=pickRB->getFrame().transformToLocal(pickPointRB);
		} 
		
	} else if (button.button > 1) {
		pickDistance=viewer.getCameraPosition().getDistanceTo(viewer.getCameraTarget());
		pickDirection=viewer.getPixelDirection(button.x,button.y);
		if(rigidBodyModule->raycast(viewer.getCameraPosition(),pickDirection,&pickRB,&pickPointRB,&pickNormalRB) && pickRB->isDynamic()) {
			pickTime=(real)SDL_GetTicks();
			forceMode=FORCEMODE_RB_PUSH;
			pickRB->setActive(true);
		} else {
			forceMode=FORCEMODE_NONE;
		}
	}
}

void Example::onMouseUp(SDL_MouseButtonEvent button) {
	if(forceMode==FORCEMODE_RB_SPRING) {
		pickRB->setDeactivationThreshold(pickThreshold);
		engine->destroy(mouseJoint);
		forceMode=FORCEMODE_NONE;
	} else if(forceMode==FORCEMODE_RB_PUSH) {
		Vector impulse=pickDirection.scale(mouseForce*(SDL_GetTicks()-pickTime));
		real strength=impulse.getLength();
		if(strength>maxImpulse) impulse=impulse.scale(maxImpulse/strength);
		pickRB->applyImpulse(pickPointRB, impulse.scale(pickRB->getMass()));
		forceMode=FORCEMODE_NONE;
	}
}

void Example::onMouseMotion(SDL_MouseMotionEvent motion) {
	if(forceMode==FORCEMODE_NONE) {
		if(motion.state==SDL_BUTTON_LEFT) {
			viewer.arcRotate((real)0.2*motion.yrel,(real)0.2*motion.xrel);
		} else if (motion.state>0){
			viewer.setTargetDistance(viewer.getTargetDistance() + (real)0.02 * motion.yrel);
		}
	}
}

void Example::onKeyDown(SDL_KeyboardEvent key) {
	switch(key.keysym.sym) {
		case SDLK_ESCAPE: exitFlag=true; break;
		case 'p': togglePaused(); break;
		case SDLK_F5: singleStep=false; slowMotion=false; paused=false; break;
		case SDLK_F6: singleStep=true; singleStepTakeStepFlag=true; break;
		case SDLK_F8: slowMotion=!slowMotion; break;
		case SDLK_F9: record=!record; break;
		case SDLK_F10: showProfiling=!showProfiling; break;
		case SDLK_F11: viewer.enableDrawBounds(!viewer.isEnabledDrawBounds()); break;
		case SDLK_F12: viewer.enableDrawInteractions(!viewer.isEnabledDrawInteractions()); break;
//		case SDLK_F7: MemoryManager::getInstance()->dumpAllocationData(); break;
		case SDLK_DELETE: MemoryManager::getInstance()->flush(127); break;
		default: break;
	}
}

void Example::onKeyUp(SDL_KeyboardEvent key) {
}

void Example::onEvent(SDL_Event event) {
}

void Example::simulate(real dt) {
	if(forceMode==FORCEMODE_RB_SPRING) {
		//Point pick=pickRB->getFrame().transformToParent(pickRBPoint);
		int x, y;
		SDL_GetMouseState(&x,&y);
		//Vector view=viewer.getCameraPosition().getVectorTo(viewer.getCameraTarget()).normalize();
		//Point mouse=viewer.getCameraPosition()+viewer.getPixelDirection(x,y).scale(viewer.getCameraPosition().getVectorTo(pick).dot(view));
		Point mouse=viewer.getCameraPosition()+viewer.getPixelDirection(x,y).scale(pickDistance);
		//Vector distance=pick.getVectorTo(mouse);
		//Vector spring=distance.scale(mouseSpring*pickRB->getMass());
		//try {
		//	distance.normalize();
		//} catch(NullVectorException) {
		//}
		//Vector damper=distance.scale(pickRB->getVelocity().dot(distance)*mouseDamper*pickRB->getMass());
		//Vector force=spring - damper;
		//real strength=force.getLength();
		//if(strength>maxForce*pickRB->getMass()) force=force.scale(maxForce*pickRB->getMass()/strength);
		pickRB->setActive(true);
		//pickRB->applyForce(pick, force);
		mouseAnchor->setFrameWithDynamics(Frame(mouse));
	}

	engine->simulate(dt);
}

void Example::render() {
	viewer.drawScene(engine);
	if(forceMode==FORCEMODE_RB_SPRING) {
		int x, y;
		SDL_GetMouseState(&x,&y);
		Point pick=pickRB->getFrame().transformToParent(pickPointRB);
		Vector view=viewer.getCameraPosition().getVectorTo(viewer.getCameraTarget()).normalize();
		Point mouse=viewer.getCameraPosition()+viewer.getPixelDirection(x,y).scale(viewer.getCameraPosition().getVectorTo(pick).dot(view));
		glBegin(GL_LINES);
		glVertex3f(pick.x, pick.y, pick.z);
		glVertex3f(mouse.x, mouse.y, mouse.z);
		glEnd();
	}

#ifdef MEQ_PROFILING	
	if (showProfiling){
		Viewer::drawProfiler();
		char str[50];
		sprintf(str, "%i x", numSteps);
		viewer.drawText(0.7f, 0.95f, str);
	}
	Profiler::reset(); 
#endif 
}

#endif
