/*************************************************************************
*
* A demonstration of the vehicle module. The vehicle module uses
* raycast wheels and can simulate engine, gearbox, cluths, suspension, etc.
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
#include "liquidsurface/meq_liquidsurface_headers.h"

class Vehicle : public Example {
public:
	Car *car;
	bool kUp, kDown, kLeft, kRight;

	int m_iDisk;
	int m_iCylinder;

	Vehicle() : Example() {
		readerModule->loadXMLFromFile("data/vehicle/static.xml");
		
		// Create engine
		VehicleMotor *motor=new OttoEngine(1000,2000);
		motor->setMomentOfInertia(0.5f);
		motor->setAngularVelocity(0);
		motor->setAngularAcceleration(0);
		motor->setInput(0);


		// Create gearbox (only two gears in this example forward, backward)
		Array<real> ratios;
		ratios.insert(-4.0f);
		ratios.insert(2.00f);
		Gearbox *gearbox=new Gearbox(ratios);
		gearbox->setFinalDriveRatio(3.48f);
		gearbox->setGear(0);

		// create drivetrain
		DriveTrain *drivetrain=new DriveTrain(motor, gearbox);

		// Create car
		Frame f;
		f.setOrigin(Point(40,-0.3,-20));
		car=new Car(f, 1651, Matrix());
		car->setDeactivationThreshold(0);
	
		car->getWheel((Car::Wheels)0)->setSpringStiffness(20000);
		car->getWheel((Car::Wheels)1)->setSpringStiffness(20000);
		car->getWheel((Car::Wheels)2)->setSpringStiffness(20000);
		car->getWheel((Car::Wheels)3)->setSpringStiffness(20000);
		car->getWheel((Car::Wheels)0)->setSpringDamping(1200);
		car->getWheel((Car::Wheels)1)->setSpringDamping(1200);
		car->getWheel((Car::Wheels)2)->setSpringDamping(1200);
		car->getWheel((Car::Wheels)3)->setSpringDamping(1200);

		RBMaterial *carMaterial=new RBMaterial(0.9f,0.8f,0.1f);

		RBConvexPolyhedronGeometry *carBaseGeometry=createCarBase(car->getTrackWidth()*0.9f, 1.4f*car->getCenterOfMassHeight(), car->getWheelBase());
		RBConvexPolyhedronElement *carBaseElement=new RBConvexPolyhedronElement(carBaseGeometry, carMaterial, Frame(Matrix::identity(), Point(0,0.1f,0)));
		car->insertElement(carBaseElement);

		RBConvexPolyhedronGeometry *carCockpitGeometry=createCarCockpit(car->getTrackWidth()*0.9f, 1.4f*car->getCenterOfMassHeight(), car->getWheelBase());
		RBConvexPolyhedronElement *carCockpitElement=new RBConvexPolyhedronElement(carCockpitGeometry, carMaterial, Frame(Matrix::identity(), Point(0,0.1f,0)));
		car->insertElement(carCockpitElement);

		RBUtil::computeInertiaTensor(car);

		car->setDriveTrain(drivetrain);
		car->setDynamic(true);
		car->setActive(true);
		engine->insertNamedItem(car, "car");

		kUp = false;
		kDown = false;
		kLeft = false;
		kRight = false;

		viewer.setCameraPosition(Point(35,5,-25));
		viewer.setCameraTarget(Point(40,0,-20));

		GLUquadricObj *qobj=gluNewQuadric();

		m_iDisk	= glGenLists(1);
		glNewList( m_iDisk, GL_COMPILE );
		gluDisk(qobj, 0, 1, 8, 1);
		glEndList();

		m_iCylinder	= glGenLists(1);
		glNewList( m_iCylinder, GL_COMPILE );
		gluCylinder(qobj, 1, 1, 1, 8, 1);
		glEndList();

	}

	void simulate(real dt){
		Example::simulate(dt);

		car->setSteeringAngle(0);
		car->getDriveTrain()->getMotor()->setInput(0);
		car->getDriveTrain()->getGearbox()->setClutch(0);
		
		if (kUp){
			car->getDriveTrain()->getGearbox()->setGear(1);
			car->getDriveTrain()->getMotor()->setInput(1);
			car->getDriveTrain()->getGearbox()->setClutch(1);
		}
		if (kDown){
			car->getDriveTrain()->getGearbox()->setGear(0);
			car->getDriveTrain()->getMotor()->setInput(1);
			car->getDriveTrain()->getGearbox()->setClutch(1);
		}
		
		if (kLeft) car->setSteeringAngle(0.5);
		if (kRight) car->setSteeringAngle(-0.5);
	}

	void onKeyDown (SDL_KeyboardEvent key){
		switch (key.keysym.sym)
		{
#ifdef PS2
		case SDLK_RETURN:
#endif //PS2
		case SDLK_UP: { kUp = true; break; }
		case SDLK_DOWN: { kDown = true; break; }
		case SDLK_LEFT: { kLeft = true; break; }
		case SDLK_RIGHT: { kRight = true; break; }
		default: break;
		}
		Example::onKeyDown (key);
	}

	void onKeyUp (SDL_KeyboardEvent key){
		switch (key.keysym.sym)
		{
#ifdef PS2
		case SDLK_RETURN:
#endif //PS2
		case SDLK_UP:{ kUp = false; break; }
		case SDLK_DOWN: { kDown = false; break; }
		case SDLK_LEFT: { kLeft = false; break; }
		case SDLK_RIGHT: { kRight = false; break; }
		default: break;
		}
		Example::onKeyUp (key);
	}

	void render(){
	
		try{
			Point p=car->getOrigin()-car->getVelocity().normalize().scale(3);
			Point cam=viewer.getCameraPosition() + viewer.getCameraPosition().getVectorTo(p).scale(car->getVelocity().getLength()*0.002f);
			viewer.setCameraTarget(car->getOrigin());
			real lastY=viewer.getCameraPosition().y;
			Point hit;
			rigidBodyModule->raycast(cam, Vector(0,-1,0), NULL, &hit);
			real cy = car->getOrigin().y;
			real height = MAX(hit.y +2, cy);
			cam.y=lastY + 0.1f*(height-lastY);
			viewer.setCameraPosition(cam);

		} catch (NullVectorException) {}

		Example::render();
		float aWhite[4] = {0.5,0.5,0.5,0.2};
		glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, aWhite);
		DrawWheel(car->getWheel((Car::Wheels)0));
		DrawWheel(car->getWheel((Car::Wheels)1));
		DrawWheel(car->getWheel((Car::Wheels)2));
		DrawWheel(car->getWheel((Car::Wheels)3));
	}

	RBConvexPolyhedronGeometry * createCarBase(real xSize, real ySize, real zSize) {
		const real unit_cube[8][3]={
			{ -1, -1,  1.3f },
			{  1, -1,  1.3f },
			{ -0.9f, -1, -1.2f },
			{  0.9f, -1, -1.2f },
			{ -1,  0,  1.3f },
			{  1,  0,  1.3f },
			{ -0.9f,  1.2f, -1.1f },
			{  0.9f,  1.2f, -1.1f }
		};

		const int polygons[30]={
			0,2,3,1,-1,
				4,5,7,6,-1,
				0,1,5,4,-1,
				1,3,7,5,-1,
				3,2,6,7,-1,
				2,0,4,6,-1,
		};

		Point *points=new Point[8];
		for(uint32 i=0; i<8; i++){
			points[i].set(0.5f*xSize*unit_cube[i][0],0.5f*ySize*unit_cube[i][1],0.5f*zSize*unit_cube[i][2]);
		}
		RBConvexPolyhedronGeometry* g=new RBConvexPolyhedronGeometry();
		g->loadGeometry(points, 8, (int *)polygons, 30);

		delete [] points;

		return g;
	}

	RBConvexPolyhedronGeometry * createCarCockpit(real xSize, real ySize, real zSize) {
		const real unit_cube[8][3]={
			{ -0.9f, 0.5f,  0.4f },
			{  0.9f, 0.5f,  0.4f },
			{ -0.9f, 1.2f, -1.1f },
			{  0.9f, 1.2f, -1.1f },
			{ -0.5f,  3.0f,  0 },
			{  0.5f,  3.0f,  0 },
			{ -0.5f,  3.0f, -0.8f },
			{  0.5f,  3.0f, -0.8f }
		};

		const int polygons[30]={
			0,2,3,1,-1,
				4,5,7,6,-1,
				0,1,5,4,-1,
				1,3,7,5,-1,
				3,2,6,7,-1,
				2,0,4,6,-1,
		};

		Point *points=new Point[8];
		for(uint32 i=0; i<8; i++){
			points[i].set(0.5f*xSize*unit_cube[i][0],0.5f*ySize*unit_cube[i][1],0.5f*zSize*unit_cube[i][2]);
		}
		RBConvexPolyhedronGeometry* g=new RBConvexPolyhedronGeometry();
		g->loadGeometry(points, 8, (int *)polygons, 30);

		delete[] points;
		return g;
	}

	void DrawWheel(const WheelElement* wheel) {
		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();

		GLfloat matrix[16];
		Frame frame = wheel->getGlobalWheelFrame();
		Util::createGLMatrixf(matrix, frame);
		glMultMatrixf(matrix);
		glScalef(0.4f*wheel->getRadius(), wheel->getRadius(), wheel->getRadius());	

		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glRotatef(90,0,1,0);

		glCallList( m_iCylinder );
		glTranslatef(0,0,1);
		glCallList( m_iDisk );

		glTranslatef(0,0,-1);
		glRotatef(180,0,1,0);
		glCallList( m_iDisk );

		glMatrixMode(GL_MODELVIEW);
		glPopMatrix();
		glPopAttrib();

		glPushAttrib(GL_LIGHTING_BIT | GL_COLOR_BUFFER_BIT | GL_TEXTURE_BIT);
		glPopAttrib();

		glMatrixMode(GL_MODELVIEW);
		glPopMatrix();
	}
};

