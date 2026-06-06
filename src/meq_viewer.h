/*************************************************************************
 *
 * Copyright 2004 Meqon Research AB
 *
 * Meqon Research AB
 * SE-601 86 Norrk”ping
 *
 * http://www.meqon.com
 * info@meqon.com
 *
 ************************************************************************/

#ifndef MEQ_VIEWER_H
#define MEQ_VIEWER_H

#ifdef WIN32
#include <windows.h>
#endif

#if defined(__APPLE__) || defined(MACOSX)
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#include <GLUT/glut.h>
#elif defined(PS2)
#include "gel.h"
#include "glue.h"
#else
#include <GL/gl.h>
#include <GL/glu.h>
#include "GL/glut.h"
#endif

#include "meq_math.h"
#include "meq_hashmap.h"

namespace meq
{
	class Entity;
	class Engine;
	class RBBoxGeometry;
	class RBSphereGeometry;
	class RBConvexPolyhedronGeometry;
	class RBHeightFieldGeometry;
	class RBCustomTriangleMeshGeometry;
	class RigidBody;
	class RBCollisionDetector;
	class Interaction;
	class LiquidSurface;
	class RBCapsuleGeometry;
	class VLTObject;
	class Character;
	
	struct VisualAttributes {
		GLfloat color[4];
	};
	
	////////////////////////////////////////////////////////////////////////////
	/*!
		The Viewer is a utility class for visualizing physical objects
		using Open GL.
	 */
	////////////////////////////////////////////////////////////////////////////
	class Viewer
	{
	
	protected:

		//static members
		static int instanceCount;
		static int width;
		static int height;
		static int logoId;
		static int sphereId;
    		static int boxId;
		static int cylinderId;

		struct VoidHash {
			uint32 operator()(const void *e) const { return (uint32)e; } 
		};
		HashMap<void*,int,VoidHash> triangleMeshDisplayLists;

		//interaction rendering
		void drawCollisionDetector(const RBCollisionDetector * d);
		void drawInteraction(const Interaction * interaction);

		//rigid body geometry rendering
		void drawBox(const RBBoxGeometry *g);
		void drawSphere(const RBSphereGeometry *g);
		void drawConvexPolyhedron(const RBConvexPolyhedronGeometry *g);
		void drawHeightField(const RBHeightFieldGeometry *g);
		void drawCustomTriangleMesh(const RBCustomTriangleMeshGeometry *g);
		void drawCapsule(const RBCapsuleGeometry *g);

		//rigid body rendering
		void drawRigidBody(RigidBody *e, bool flip, float alpha);

		//liquid surface rendering
		void drawLiquidSurface(const LiquidSurface *ls);

		//verlet object erndering
		void drawVerletObject(const VLTObject* vlt);

		//Character rendering
		void drawCharacter(Character* ch);

		Point target;
		Point position;
		real distance;
		GLfloat xRotation;
		GLfloat yRotation;
		bool autoShadows;
		bool showShadows;

		static void drawBar(real x, real y, real w, real h);

		struct StringHash {
			unsigned int operator()(const char *str) const { 
				unsigned int sum=0;
				unsigned int i=0;
				while(str[i]!='\0'){
					sum=(i+1)*str[i];
					i++;
				}
				return sum;
			} 
		};
		HashMap<const char *, VisualAttributes*, StringHash> attributes;

		bool drawInteractions;
		bool drawBounds;

public:

		//static methods
		static void loadLogo();
		static void drawLogo();
		static void drawText(real x, real y, const char *str);

		////////////////////////////////////////////////////////////////////////////
		/*!
		   Default constructor.
		 */
		////////////////////////////////////////////////////////////////////////////
		Viewer();

		////////////////////////////////////////////////////////////////////////////
		/*!
		   Destructor.
		 */
		////////////////////////////////////////////////////////////////////////////
		~Viewer();

		////////////////////////////////////////////////////////////////////////////
		/*!
			Initializes OpenGL. 
			Must be called when there is an active OpenGL context.
		 */
		////////////////////////////////////////////////////////////////////////////
		static void init(int width, int height);

		////////////////////////////////////////////////////////////////////////////
		/*!
		  Reshapes the OpenGL viewport.
			Affects all Viewers.
		 */
		////////////////////////////////////////////////////////////////////////////
		static void reshape(int width, int height);

		void setAttributes(const char* name, VisualAttributes* attributes) {
		}

		const VisualAttributes* getAttributes(const char* name) {
			return NULL;
		}

	
		////////////////////////////////////////////////////////////////////////////
		/*!
		   Set the camera position to target distance.
			 Affects camera position.

		   \param distance
		   Camera position to target distance in world coordiantes.
		 */
		////////////////////////////////////////////////////////////////////////////
		void setTargetDistance(const real distance);

		////////////////////////////////////////////////////////////////////////////
		/*!
		   Set the camera position.

		   \param position   
		   Camera position in world coordiantes.
		 */
		////////////////////////////////////////////////////////////////////////////
		void setCameraPosition(const Point & position);

		////////////////////////////////////////////////////////////////////////////
		/*!
		   Set the camera target. The camera will look at this point.
		   Using this method together with setCameraPosition works
		   like a normal lookat function.

		   \param target 
		   A point in world coordinates to look at.
		 */
		////////////////////////////////////////////////////////////////////////////
		void setCameraTarget(const Point & target);
		
		////////////////////////////////////////////////////////////////////////////
		/*!
		   \return  The current camera position to target distance.
		 */
		////////////////////////////////////////////////////////////////////////////
		real getTargetDistance() const;


		////////////////////////////////////////////////////////////////////////////
		/*!
		   \return  The current camera target.
		 */
		////////////////////////////////////////////////////////////////////////////
		Point getCameraTarget() const ;

		////////////////////////////////////////////////////////////////////////////
		/*!
		   \return  The current camera position.
		 */
		////////////////////////////////////////////////////////////////////////////
		Point getCameraPosition() const ;

		real getCameraXRotation(){ return xRotation; }
		real getCameraYRotation(){ return yRotation; }

		////////////////////////////////////////////////////////////////////////////
		/*!
		   Turn on/off shadows. 

		   \param enabled
		   Turn shadows on if true.
		 */
		////////////////////////////////////////////////////////////////////////////
		void enableShadows(bool enabled);

		////////////////////////////////////////////////////////////////////////////
		/*!
		   Toggle shadows on and off. 
		 */
		////////////////////////////////////////////////////////////////////////////
		void toggleShadows();

		////////////////////////////////////////////////////////////////////////////
		/*!
		   Arc-rotate about the current camera target.
			 \param dx rotation about the x-axis in degrees.
			 \param dy rotation about the y-axis in degrees.
		 */
		////////////////////////////////////////////////////////////////////////////
		void arcRotate(float dx, float dy);

		////////////////////////////////////////////////////////////////////////////
		/*!
		   Returns the Vector from the current camera position to the point (x, y)
			 on the viewplane.
		 */
		////////////////////////////////////////////////////////////////////////////
		Vector getPixelDirection(int x, int y) const ;

		////////////////////////////////////////////////////////////////////////////
		/*!
		   Renders the contents in Engine.
		 */
		////////////////////////////////////////////////////////////////////////////
		void drawScene(const Engine * engine);

		unsigned int getWidth(){
			return width;
		}

		unsigned int getHeight(){
			return height;
		}

		void enableDrawBounds(bool enabled){
			drawBounds=enabled;
		}

		void enableDrawInteractions(bool enabled){
			drawInteractions=enabled;
		}

		bool isEnabledDrawBounds(){
			return drawBounds;
		}

		bool isEnabledDrawInteractions(){
			return drawInteractions;
		}

		static void drawProfiler();
	};
}

#endif
