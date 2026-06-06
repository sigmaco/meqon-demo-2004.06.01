/*************************************************************************
*
* This example demonstrates how easy it is to extend the functionality
* in the Meqon SDK. The verlet module is used to create cloth and
* an interaction is registered between the cloth and rigid bodies.
* The verlet module handles efficient integration of constrained 
* particle system.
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

const int ClothElementCap = 1;		// Capabilities between 1 and 999 are free to use
const int ClothInteractionCap = 2;
const int ClothElementId = 20;		// Choose an unused element id
const int xResolution = 50;			// The resolution of the curtain (number of particles)
const int yResolution = 30;
const real xScale = 0.2;			// Separation between particles
const real yScale = 0.2;

// The cloth element does the bounds calculations for the proximity detection
// The bounds should enclose all particles in the object. In this case, we just
// set the bounds to some large size. A better way is to actually loop through
// the particles and update the bounds for a tighter fit.
class ClothElement : public Element{
public:
	MEQ_DECLARE_ITEM(ClothElement, Element);

	virtual unsigned int getElementId() const{
		return ClothElementId;
	}

protected:
	// Only implement twinbox bounds. This bounds type is used by the
	// default proximity detector.
	virtual void computeBounds(){
		if (bounds->hasCapability(BoundingTwinBoxCap)){
			BoundingTwinBox *twbox=(BoundingTwinBox*)bounds;
			twbox->setOBBOrigin(Point(0,4,0));
			twbox->setOBBExtent(Vector(5,5,5)); // That size should be enough
		}
	}
};



// The cloth object extends a verlet object. Verlet objects are automatically
// integrated by the verlet module each simulation step. A verlet object is
// a bounded entity and an element is automatically inserted upon creation.
class Cloth : public VLTObject{
public:
	Cloth(){
		// Create and insert a cloth element to enable interaction
		clothElement = new ClothElement();
		insertElement(clothElement);

		// Insert cloth particles as rectangular shape.
		// Each particle has the same mass (1)
		int i;
		int j;
		for (j=0; j<yResolution; j++){
			for (i=0; i<xResolution; i++){
				insertParticle(i*xScale - 4, 6, -j*yScale, 1);
			}
		}

		// Insert horizontal constraints. The cloth is made from
		// stiff linear constraints, which means that it tries to
		// keep a certain destance between a particle pair.
		for (j=0; j<yResolution; j++){
			for (i=0; i<xResolution-1; i++){
				insertLinearConstraint(new VLTStiffLinearConstraint(this, j*xResolution + i, j*xResolution + i + 1));
			}
		}
		// Insert vertical constraints
		for (j=0; j<yResolution-1; j++){
			for (i=0; i<xResolution; i++){
				insertLinearConstraint(new VLTStiffLinearConstraint(this, j*xResolution + i, (j+1)*xResolution + i));
			}
		}
	}

	~Cloth(){
		removeElement(clothElement);
		delete clothElement;
	}

	// This method is called by the engine upon each simulation step.
	// This implementation nails the top particles to a fixed position
	// in space.
	virtual void onUpdate(real dt){
		for (int i=0; i<xResolution; i++){
			setParticlePosition(i, Point(i*xScale - 4, 6, 0));
		}
		VLTObject::onUpdate(dt);
	}

protected:
	ClothElement *clothElement;	
};



// This class implements interactino between cloth and rigid bodies.
// The getClosestPoint method is used for distance calculations. Cloth
// particles that are too close are translated out from the body and
// the body is given a slight push in the other direction.
class ClothInteraction : public ElementInteraction{
public:
	MEQ_DECLARE_ITEM(ClothInteraction, ElementInteraction);

protected:
	virtual void onInsert(){
		// Make sure elements are in correct order. Later on we expect
		// the first element to be the cloth element. This way we don't
		// have to check each time step.
		if (!element1->hasCapability(ClothElementCap)) swapElements();
	}

	virtual void onInteract(real dt){
		// Retrieve the geometry and frame for the rigid body element that interacts
		RBGeometry *geo = ((RBElement*)element2)->getGeometry();
		Frame f = ((RBElement*)element2)->getGlobalGeometryFrame();
		RigidBody *rb = (RigidBody*)element2->getBoundedEntity();

		// Retrieve cloth pointer
		Cloth *cloth = (Cloth*)element1->getBoundedEntity();

		// Now loop through the particles and see if anyone is too close. This
		// is usually quite expesive, but since we know how the particles are arranged
		// we can do a smart optimization. If the distance to a particle is large,
		// we don't have to check distance again until we have walked that distance
		// along the cloth. The countDown variable tracks the number of particles
		// that is safe to skip before we need to check again
		int countDown = 0;
		for(unsigned int i=0; i<cloth->getNumParticles(); i++){
			//Reset countDown at beginning of each row
			if (i%xResolution==0) countDown=0;
			if (countDown == 0){
				bool pen;
				Vector normal;
				real eps = 0.15;	// Some space between cloth and rigid body
				// Transform paticle to geometry local space
				Point p = f.transformToLocal(cloth->getParticlePosition(i));
				// Do the distance query
				Point c = geo->getClosestPoint(p, &pen, &normal);
				real dist = c.getDistanceTo(p);
				if (pen) dist = -dist;
				if (dist < eps){
					// Set particle to valid position
					cloth->setParticlePosition(i, f.transformToParent(c + normal.scale(eps)));
					// Give rigid body slight push
					real s = (eps-dist);
					if (s>0.5f) s = 0.5f;
					rb->applyForce(f.transformToParent(c), -f.transformToParent(normal).scale(50*s*rb->getMass()));
				} else {
					// Calculate number of particles to skip if distance was large
					countDown = dist/xScale;
					if (countDown>0) countDown--;
				}
			} else countDown--;
		}
	}
};



class ClothDemo : public Example {
public:
	Cloth *cloth;

	ClothDemo() : Example() {
		
		// Register the interaction for spheres and boxes.
		engine->registerVolatileInteraction(RBSphereElementId, ClothElementId, ClothInteraction());
		engine->registerVolatileInteraction(RBBoxElementId, ClothElementId, ClothInteraction());

		// Load the scene
		try{
			readerModule->loadXMLFromFile("data/cloth.xml");
		} catch(XMLParseException e){
			MEQ_CRITICAL(e);
		}

		// Set some more damping on the verlet module
		vltModule->setDamping(0.5);
		((VLTIterativeSolver*) vltModule->getSolver())->setMaximumIterations(4);

		// Create and insert cloth
		cloth = new Cloth();
		engine->insert(cloth);

		// Adjust camera position
		viewer.setCameraPosition(Point(6, 3, 6));
		viewer.setCameraTarget(Point(0, 1, 0));
	}

	//Compute an approximate normal to the cloth at particle (x,y)
	inline Vector computeNormal(int x, int y){
		real px1, px2, py1, py2;
		px1 = px2 = py1 = py2 = cloth->getParticlePosition(y*xResolution + x).z;
		if (x>0) px1 = cloth->getParticlePosition(y*xResolution + x - 1).z;
		if (x<xResolution-1) px2 = cloth->getParticlePosition(y*xResolution + x + 1).z;
		if (y>0) py1 = cloth->getParticlePosition((y-1)*xResolution + x).z;
		if (y<yResolution-1) py2 = cloth->getParticlePosition((y+1)*xResolution + x).z;
		return Vector(px1-px2, py1-py2, 0.5).normalize();
	}

	// Use fixed time step for this demo
	virtual void simulate(real dt){
		dt = 0.01f;
		Example::simulate(dt);
	}

	// Render the cloth using triangle strips
	void render(){
		Example::render();
	
		float aRed[4] = {0.7,0.1,0.1,0.9};
		
		glPushAttrib(GL_ALL_ATTRIB_BITS);
		glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, aRed);
		glEnable(GL_BLEND);
		Point p;
		Vector n;
		int i,j;
		for (j=0; j<yResolution-1; j++){
			glBegin(GL_TRIANGLE_STRIP);
			for (i=0; i<xResolution; i++){
				p = cloth->getParticlePosition(j*xResolution + i);
				n = computeNormal(i, j);
				glNormal3f(n.x, n.y, n.z);
				glVertex3f(p.x, p.y, p.z);
				p = cloth->getParticlePosition((j+1)*xResolution + i);
				n = computeNormal(i, j+1);
				glNormal3f(n.x, n.y, n.z);
				glVertex3f(p.x, p.y, p.z);
			}
			glEnd();
		}
		glEnd();
		glDisable(GL_BLEND);
		glPopAttrib();
	}
};
