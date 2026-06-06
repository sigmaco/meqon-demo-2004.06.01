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

#ifdef WIN32
#include "windows.h"
#endif

#if defined(__APPLE__) || defined(MACOSX)
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#include <GLUT/glut.h>
#elif defined(PS2)
#include "gel.h"
#include "glue.h"
#include "E.h"
#else
#include <GL/gl.h>
#include <GL/glu.h>
#include "GL/glut.h"
#endif


#ifndef M_PI
#	define M_PI 3.14159265358979323846
#endif


#include "meq_viewer.h"
#include "meq_logo.h"

#include "meq_headers.h"
#include "rigidbody/meq_rigidbody_headers.h"
#include "liquidsurface/meq_liquidsurface_headers.h"
#include "verlet/meq_vlt_headers.h"
#include "character/meq_character_headers.h"
#include "meq_boundingtwinbox.h"

#include <stdio.h>

////////////////////////////////////////////////////////////////////////////
/*!
 The Viewer is a utility class to visualize physical scenes using OpenGL.
 It has a movable camera and to possibility to draw shadows.
*/
////////////////////////////////////////////////////////////////////////////

namespace meq
{

const real COL_EPS=0.01f;

struct VoidHash {
	uint32 operator()(const void *e) const { return (uint32)e; } 
};


HashMap<void*,int,VoidHash> kConvexMeshCache;

int aConvexMeshCacheLists[1024];
int nConvexMeshCacheLists = 0;



int Viewer::instanceCount=0;
int Viewer::width=0;
int Viewer::height=0;
int Viewer::logoId=0;
int Viewer::sphereId=0;
int Viewer::boxId=0;
int Viewer::cylinderId=0;

GLUquadricObj *qobj;


void Viewer::init(int width, int height) {
	//setup viewport
	reshape(width, height);

	// sphere display list
	qobj=gluNewQuadric();
	sphereId=glGenLists(1);
	glNewList(sphereId, GL_COMPILE);
	gluSphere(qobj, 1, 10, 8);
	glEndList();


  //box display list
  // generate a box which is 1x1x1, centered around origo
  boxId=glGenLists(1);

  glNewList(boxId, GL_COMPILE);
  glBegin(GL_QUADS);
    //front
    glNormal3f(0,0,1);
    glVertex3f(0.5f,0.5f,0.5f);
    glVertex3f(-0.5f,0.5f,0.5f);
    glVertex3f(-0.5f,-0.5f,0.5f);
    glVertex3f(0.5f,-0.5f,0.5f);
    //back
    glNormal3f(0,0,-1);
    glVertex3f(0.5f,-0.5f,-0.5f);
    glVertex3f(-0.5f,-0.5f,-0.5f);
    glVertex3f(-0.5f,0.5f,-0.5f);
    glVertex3f(0.5f,0.5f,-0.5f);
    //top
    glNormal3f(0,1,0);
    glVertex3f(0.5f,0.5f,-0.5f);
    glVertex3f(-0.5f,0.5f,-0.5f);
    glVertex3f(-0.5f,0.5f,0.5f);
    glVertex3f(0.5f,0.5f,0.5f);
    //bottom
    glNormal3f(0,-1,0);
    glVertex3f(0.5f,-0.5f,0.5f);
    glVertex3f(-0.5f,-0.5f,0.5f);
    glVertex3f(-0.5f,-0.5f,-0.5f);
    glVertex3f(0.5f,-0.5f,-0.5f);
    //left
    glNormal3f(1,0,0);
    glVertex3f(-0.5f,0.5f,0.5f);
    glVertex3f(-0.5f,-0.5f,0.5f);
    glVertex3f(-0.5f,-0.5f,-0.5f);
    glVertex3f(-0.5f,0.5f,-0.5f);
    //right
    glNormal3f(-1,0,0);
    glVertex3f(0.5f,0.5f,-0.5f);
    glVertex3f(0.5f,-0.5f,-0.5f);
    glVertex3f(0.5f,-0.5f,0.5f);
    glVertex3f(0.5f,0.5f,0.5f);
  glEnd();
  glEndList();

	//load the meqon logo
	loadLogo();

	//lighting
	GLfloat lightdiffuse[] = { 1, 1, 1, 1 };
	GLfloat black[] = { 0.2, 0.2, 0.2, 1 };
	GLfloat lightambient[] = { 0, 0, 0, 1 };
	glLightfv(GL_LIGHT0, GL_DIFFUSE, lightdiffuse);
	glLightfv(GL_LIGHT0, GL_AMBIENT, lightambient);
	glLightfv(GL_LIGHT0, GL_SPECULAR, black);
	glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 0.9f);
	glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.01f);
	glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0);
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	glEnable(GL_NORMALIZE);

	//rendering
	glEnable(GL_DEPTH_TEST);
	glClearColor(0, 0, 0, 0);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDisable(GL_BLEND);
}

void Viewer::loadLogo() {
	GLuint id;
	glGenTextures(1, &id);
	logoId = id;
	glBindTexture(GL_TEXTURE_2D, logoId);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	unsigned char *buf = new unsigned char[gimp_image.width * gimp_image.height * 4];
	GIMP_IMAGE_RUN_LENGTH_DECODE(buf, gimp_image.rle_pixel_data, gimp_image.width * gimp_image.height, gimp_image.bytes_per_pixel);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, gimp_image.width, gimp_image.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, buf);
	delete[]buf;
}

void Viewer::drawLogo()
{
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glPushAttrib(GL_LIGHTING_BIT | GL_COLOR_BUFFER_BIT | GL_TEXTURE_BIT | GL_BLEND);

	glDisable(GL_LIGHTING);
	glEnable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBindTexture(GL_TEXTURE_2D, logoId);

	real x = -0.95f;
	real y = 0.72f;
	real w = 0.64f;
	real h = 0.21333f;
	
	glBegin(GL_QUADS);
	glColor4f(1, 1, 1, 1);
	glTexCoord2f(0, 1);
	glVertex3f(x, y, 0);
	glTexCoord2f(1, 1);
	glVertex3f(x + w, y, 0);
	glTexCoord2f(1, 0);
	glVertex3f(x + w, y + h, 0);
	glTexCoord2f(0, 0);
	glVertex3f(x, y + h, 0);
	glEnd();

	glPopAttrib();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();
}

void Viewer::reshape(int width, int height) {
	Viewer::width=width;
	Viewer::height=height;

	GLfloat h = (GLfloat) height / (GLfloat) width;
	glViewport(0, 0, (GLint) width, (GLint) height);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glFrustum(-1.0*0.1, 1.0*0.1, -h*0.1, h*0.1, 1.0*0.1, 500.0);
}

Viewer::Viewer() {
	autoShadows=true;
	showShadows=true;
	drawInteractions=false;
	drawBounds=false;
	//setCameraTarget(Point(0, 3, 0));
	//setCameraPosition(Point(0, 10, 120));
	instanceCount++;
}

int afCyl = -1;
int aiCyl = -1;

Viewer::~Viewer() {
	instanceCount--;
	unsigned int i;
	for(i = 0; i < triangleMeshDisplayLists.getCardinality(); i++){
		glDeleteLists(*triangleMeshDisplayLists.getElement(i), 1);
	}
	triangleMeshDisplayLists.clear();

	for(i = 0; i < kConvexMeshCache.getCardinality(); i++){
		glDeleteLists(*kConvexMeshCache.getElement(i), 1);
	}
	kConvexMeshCache.clear();

	if (afCyl != -1) {
		glDeleteLists(aiCyl, 1);
		afCyl = -1;
		aiCyl = -1;
	}
}

void Viewer::drawBox(const RBBoxGeometry* g) {
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glScalef(g->getCorner().x*2 + COL_EPS, g->getCorner().y*2 + COL_EPS, g->getCorner().z*2 + COL_EPS);
	glutSolidCube(1);
	glPopMatrix();
}


void Viewer::drawSphere(const RBSphereGeometry* g) {
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glScalef(g->getRadius(), g->getRadius(), g->getRadius());
	glCallList(sphereId);
	glPopMatrix();
}


void Viewer::drawConvexPolyhedron(const RBConvexPolyhedronGeometry* g) {

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	
	int iDisplayList;
	if (kConvexMeshCache.contains((void*)g))
	{
		iDisplayList = *kConvexMeshCache.find((void*)g);
	}
	else
	{
		iDisplayList = glGenLists(1);
		glNewList(iDisplayList, GL_COMPILE);

		//rendering
		for (unsigned int faceNr = 0; faceNr < g->getFaceCount(); faceNr++) {
			RBConvexPolyhedronGeometry::Face* face = g->getFace(faceNr);

			glBegin(GL_POLYGON);
			Vector v1 = face->vertices[0]->point.getVectorTo(face->vertices[1]->point);
			Vector v2 = face->vertices[1]->point.getVectorTo(face->vertices[2]->point);
			Vector n = v1.cross(v2).normalize();
			glNormal3f(n.x, n.y, n.z);
			for (unsigned int j = 0; j < face->vertices.getCardinality(); j++) {
				glTexCoord2f(face->vertices[j]->point.x * (real) 0.2f, face->vertices[j]->point.z * (real) 0.2f);
				glVertex3f(face->vertices[j]->point.x, face->vertices[j]->point.y, face->vertices[j]->point.z);
			}
			glEnd();
		}
		glEndList();

		kConvexMeshCache.insert( (void*)g, iDisplayList );
		aConvexMeshCacheLists[ nConvexMeshCacheLists++ ] = iDisplayList;
	}
	glCallList( iDisplayList );
	glPopMatrix();
}

void Viewer::drawCustomTriangleMesh(const RBCustomTriangleMeshGeometry* g) {
	int displayList;
	if (triangleMeshDisplayLists.contains((void*)g)){
		displayList = *triangleMeshDisplayLists.find((void*)g);
	} else	{
		displayList=glGenLists(1);
		glNewList(displayList, GL_COMPILE);
		Array<RBCustomTriangleMeshGeometry::Triangle> triList;
		g->collectTriangles(g->getAABB(), &triList);
		glBegin(GL_TRIANGLES);
		for (unsigned int i = 0;i<triList.getCardinality(); i++) {
			const RBCustomTriangleMeshGeometry::Triangle &tri=triList[i];
			Point v0, v1, v2;
			v0=tri.origin;
			v1=tri.origin+tri.edge0;
			v2=tri.origin+tri.edge1;

			try{
				Plane facePlane (v0,v1,v2);
				Vector n = facePlane.getNormal();
				glNormal3f(n.x, n.y, n.z);
				glVertex3f(v0.x,v0.y, v0.z);
				glVertex3f(v1.x,v1.y, v1.z);
				glVertex3f(v2.x,v2.y, v2.z);
			}
			catch (Exception){

			}
		}
		glEnd();
		glEndList();
		triangleMeshDisplayLists.insert((void*)g, displayList);
	}
	glLightModelf(GL_LIGHT_MODEL_TWO_SIDE , 1.0f);
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	//rendering
	glCallList(displayList);
	/*
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glTranslatef(0,0,0.3);
	glScalef(0.01, 0.01, 0.01);
	glCallList(sphereId);
	glPopMatrix();
	*/

	glPopMatrix();
	glLightModelf(GL_LIGHT_MODEL_TWO_SIDE , 0.0f);
}

void Viewer::drawHeightField(const RBHeightFieldGeometry* g) {
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	
	//rendering
	int32 xc = (int32)g->getXResolution();
	int32 yc = (int32)g->getZResolution();
	real xs = g->getXSize();
	real ys = g->getZSize();
	real xstep=xs/(xc-1);
	real ystep=ys/(yc-1);
	const real *hf = g->getHeightFieldData();
	real y0 = -xs / (real)2.0;
	int32 j;
	for (j = 0; j < yc-1; j++) {
		real x0 = -xs / (real)2.0;
		for (int32 i = 0; i < xc-1; i++) {
			glBegin(GL_TRIANGLES);
			
			Point a=Point(y0+i*xstep, hf[i], x0+j*ystep);
			Point b=Point(y0+(i+1)*xstep, hf[i+1], x0+j*ystep);
			Point c=Point(y0+i*xstep, hf[i+xc], x0+(j+1)*ystep);
			Point d=Point(y0+(i+1)*xstep, hf[i+xc+1], x0+(j+1)*ystep);

			Vector tmp=a.getVectorTo(c).cross(a.getVectorTo(b)).normalize();
			glNormal3f( tmp.x, tmp.y, tmp.z );
			glVertex3f( a.x, a.y, a.z );
			glVertex3f( b.x, b.y, b.z );
			glVertex3f( c.x, c.y, c.z );

			tmp=d.getVectorTo(b).cross(d.getVectorTo(c)).normalize();
			glNormal3f( tmp.x, tmp.y, tmp.z );
			glVertex3f( b.x, b.y, b.z );
			glVertex3f( d.x, d.y, d.z );
			glVertex3f( c.x, c.y, c.z );

			glEnd();
		}
		hf+=xc;
	}

	//wireframe
	glPushAttrib(GL_ALL_ATTRIB_BITS);
	//glDisable(GL_LIGHTING);
	//glDisable(GL_DEPTH_TEST);
	glLineWidth(2);
	glBegin(GL_LINES);
	glColor4f(1, 1, 1, (real)0.1);
	hf = g->getHeightFieldData();
	y0 = -xs / (real)2.0;
	for (j = 0; j < yc-1; j++) {
		real x0 = -xs / (real)2.0;
		for (int32 i = 0; i < xc-1; i++) {
			glBegin(GL_LINES);
			
			Point a=Point(y0+i*xstep, hf[i], x0+j*ystep);
			Point b=Point(y0+(i+1)*xstep, hf[i+1], x0+j*ystep);
			Point c=Point(y0+i*xstep, hf[i+xc], x0+(j+1)*ystep);

			glNormal3f( 0,1,0 );
			glVertex3f( a.x, a.y, a.z );
			glVertex3f( b.x, b.y, b.z );
			glVertex3f( a.x, a.y, a.z );
			glVertex3f( c.x, c.y, c.z );
			glVertex3f( b.x, b.y, b.z );
			glVertex3f( c.x, c.y, c.z );

			glEnd();
		}
		hf+=xc;
	}
	glEnd();
	glPopAttrib();

	glPopMatrix();
}

void Viewer::drawCapsule(const RBCapsuleGeometry* g) {
	glMatrixMode(GL_MODELVIEW);

	real length = g->getLength();
	real radius = g->getRadius();
	Vector ext = g->getExtent();

	glPushMatrix();
	glTranslatef(ext.x, ext.y, ext.z);
	glScalef(radius, radius, radius);
	glCallList(sphereId);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-ext.x, -ext.y, -ext.z);
	glScalef(radius, radius, radius);
	glCallList(sphereId);
	glPopMatrix();

	Vector dir = ext;
    Vector rot = Vector(0,0,1).cross(dir);
    
	glPushMatrix();
	glTranslatef(-ext.x, -ext.y, -ext.z);
	/*if (rot.getLength()>0.001){
		rot = rot.normalize();
		real ang = acosr(Vector(0,0,1).dot(dir))*180/M_PI;
		glRotatef(ang, rot.x, rot.y, rot.z);
	}*/
	Frame f (Matrix::createONBase(ext));
	float matrix[16];
	Util::createGLMatrixf(matrix, f);
	glMultMatrixf(matrix);

	//cache cylinder
	if( afCyl == -1 ) {
		qobj=gluNewQuadric();
		aiCyl=glGenLists(1);
		glNewList(aiCyl, GL_COMPILE);
		gluCylinder(qobj, 1, 1, 1, 16, 1);
		glEndList();
		afCyl = 1;
	}
	glRotatef(90,0,1,0);
	glScalef(radius, radius, length);
	glCallList(aiCyl);

	glPopMatrix();
}

void Viewer::drawRigidBody(RigidBody * rbo, bool flip, float alpha) {

	//object color/material
	if (rbo->getType() == -1) return;
	int colzz = rbo->getType()+1;
	GLfloat pick = 0.2f;
	GLfloat red[] = { 1, 0, 0, alpha };
	GLfloat white[] = { (real)0.5 + pick + (colzz % 2) / (real)10.0, (real)0.5 + pick + (colzz % 3) / (real)10.0, (real)0.5 + pick + (colzz % 4) / (real)10.0, alpha };
	GLfloat black[] = { 0, 0, 0, 1 };
	GLfloat spec[] = { 1, 1, 1, 1 };
	if (colzz==667){
		glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, red);
		glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, red);
	} else {
		glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, white);
		glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, white);
		glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
		glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
		glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 60);
	}

	const Array < Element * >*elements = rbo->getElements();

	for (unsigned int q = 0; q < elements->getCardinality(); q++) {

		RBElement *rbe = (RBElement *) elements->getElement(q);

		//Build GL matrix
		GLfloat matrix[16];
		Frame frame = rbe->getGlobalGeometryFrame();
		Util::createGLMatrixf(matrix, frame);
		
		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glMultMatrixf(matrix);
		
		if (flip) glScalef(1, -1, 1);
		
		unsigned int type = rbe->getElementId();
		
		if (type == RBSphereElementId) {
			drawSphere((RBSphereGeometry*)rbe->getGeometry());
		} else if (type == RBHeightFieldElementId) {
			drawHeightField((RBHeightFieldGeometry*)rbe->getGeometry());
		} else if (type == RBConvexPolyhedronElementId) {
			drawConvexPolyhedron((RBConvexPolyhedronGeometry*)rbe->getGeometry());
		} else if (type == RBBoxElementId) {
			drawBox((RBBoxGeometry*)rbe->getGeometry());
		} else if (type == RBTriangleMeshElementId || type == RBCustomTriangleMeshElementId) {
			drawCustomTriangleMesh((RBCustomTriangleMeshGeometry*)rbe->getGeometry());
		} else if (type == RBCapsuleElementId) {
			drawCapsule((RBCapsuleGeometry*)rbe->getGeometry());
		}

		glPopMatrix();
	}
}

void Viewer::drawVerletObject(const VLTObject* vlt){

	glPushAttrib(GL_LIGHTING | GL_DEPTH_TEST);
	
	glDisable(GL_LIGHTING);
	glDisable(GL_DEPTH_TEST);
	GLfloat pointSize = 2;
	GLfloat pointColor[4] = {.8, 0, 0, 1};
	GLfloat lineWidth = 1;
	GLfloat lcColor[4] = {0, .5, .3, 1};
	GLfloat acColor[4] = {.7, .3, 0, 1};
	GLfloat sacColor[4] = {.6, .7, 0, 1};
	
	Point p;
	VLTLinearConstraint* lc;
	VLTAngularConstraint* ac;
	VLTSimpleAngularConstraint* sac;

	// draw points
	glPointSize(pointSize);
	glColor3fv(pointColor);
	glBegin(GL_POINTS);
	for(uint32 i = 0; i < vlt->getNumParticles(); i++){
		p = vlt->getParticlePosition(i);
		glVertex3f((GLfloat)p.x, (GLfloat)p.y, (GLfloat)p.z);
	}
	glEnd();
	
	// draw linear constraints
	glColor3fv(lcColor);
	glLineWidth(lineWidth);

	glBegin(GL_LINES);
	for(uint32 j = 0; j < vlt->getNumLinearConstraints(); j++){
		lc = vlt->getLinearConstraint(j);
		p = vlt->getParticlePosition(lc->getParticle0());
		glVertex3f((GLfloat)p.x, (GLfloat)p.y, (GLfloat)p.z);
		p = vlt->getParticlePosition(lc->getParticle1());
		glVertex3f((GLfloat)p.x, (GLfloat)p.y, (GLfloat)p.z);
	}
	glEnd();

	//draw angular constraints
	glColor3fv(acColor);
	glBegin(GL_LINES);
	for(uint32 k = 0; k < vlt->getNumAngularConstraints(); k++){
		ac = vlt->getAngularConstraint(k);
		p = vlt->getParticlePosition(ac->getParticle(1));
		glVertex3f((GLfloat)p.x, (GLfloat)p.y, (GLfloat)p.z);
		p = vlt->getParticlePosition(ac->getParticle(2));
		glVertex3f((GLfloat)p.x, (GLfloat)p.y, (GLfloat)p.z);

	}
	glEnd();

	//draw simpleangular constraints
	glColor3fv(sacColor);
	glBegin(GL_LINES);
	for(uint32 l = 0; l < vlt->getNumSimpleAngularConstraints(); l++){
		sac = vlt->getSimpleAngularConstraint(l);
		p = vlt->getParticlePosition(sac->getParticle(1));
		glVertex3f((GLfloat)p.x, (GLfloat)p.y, (GLfloat)p.z);
		p = vlt->getParticlePosition(sac->getParticle(2));
		glVertex3f((GLfloat)p.x, (GLfloat)p.y, (GLfloat)p.z);

	}
	glEnd();

	glPopAttrib();

}


void Viewer::drawCharacter(Character* ch){
	//return;
	Bone* bone;
	Frame frame;
	
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);
	glEnable(GL_BLEND);
	
	for (uint i = 0; i < ch->getBoneCount(); i++){
		
		bone = ch->getBone(i);
		frame = bone->getAbsoluteFrame();

		//Build GL matrix
		GLfloat matrix[16];
		Util::createGLMatrixf(matrix, frame);

		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glMultMatrixf(matrix);
		
		glBegin(GL_LINES);
			glColor4f(1.0,0.0,0.0,1.0);
			glVertex3f(0.0,0.0,0.0);
			glVertex3f(1.0,0.0,0.0);

			glColor4f(0.0,1.0,0.0,1.0);
			glVertex3f(0.0,0.0,0.0);
			glVertex3f(0.0,1.0,0.0);

			glColor4f(0.0,0.0,1.0,1.0);
			glVertex3f(0.0,0.0,0.0);
			glVertex3f(0.0,0.0,1.0);
		glEnd();

		glPopMatrix();
	
	}

	glEnable(GL_LIGHTING);
	glDisable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);
}


void Viewer::drawLiquidSurface(const LiquidSurface* ls) {

	//Build GL matrix
	GLfloat matrix[16];
	Frame frame = ls->getFrame();
	Util::createGLMatrixf(matrix, frame);
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glMultMatrixf(matrix);
	glShadeModel(GL_SMOOTH);

	//rendering
	int32 xc = (int32)ls->getXResolution();
	int32 yc = (int32)ls->getZResolution();
	real xs = ls->getXSize();
	real ys = ls->getZSize();
	real xstep=xs/(xc-1);
	real ystep=ys/(yc-1);
	const real *hf = ls->getHeightData();
	real y0 = -xs / (real)2.0;
	int32 j;
	glBegin(GL_TRIANGLES);
	for (j = 0; j < yc-1; j++) {
		real x0 = -ys / (real)2.0;
		for (int32 i = 0; i < xc-1; i++) {
			Point a=Point(y0+i*xstep, hf[i], x0+j*ystep);
			Point b=Point(y0+(i+1)*xstep, hf[i+1], x0+j*ystep);
			Point c=Point(y0+i*xstep, hf[i+xc], x0+(j+1)*ystep);
			Point d=Point(y0+(i+1)*xstep, hf[i+xc+1], x0+(j+1)*ystep);
			// todo: optimize (!)
			//Vector tmp=a.getVectorTo(c).cross(a.getVectorTo(b)).normalize();
			Vector tmp;
			real k = 5;

			if (i>0 && j>0) tmp = Vector(k*(hf[i-1] - hf[i+1]), 1, k*(hf[i-xc] - hf[i+xc])).normalize();
			else tmp.set(0,1,0);
			glNormal3f( tmp.x, tmp.y, tmp.z );
			glVertex3f( a.x, a.y, a.z );

			if (i>0 && i<xc-2 && j>0) tmp = Vector(k*(hf[i-0] - hf[i+2]), 1, k*(hf[i-xc+1] - hf[i+xc+1])).normalize();
			else tmp.set(0,1,0);
			glNormal3f( tmp.x, tmp.y, tmp.z );
			glVertex3f( b.x, b.y, b.z );

			if (i>0 && i<xc-2 && j>0 && j<yc-2) tmp = Vector(k*(hf[i-1+xc] - hf[i+1+xc]), 1, k*(hf[i-0] - hf[i+2*xc])).normalize();
			else tmp.set(0,1,0);
			glNormal3f( tmp.x, tmp.y, tmp.z );
			glVertex3f( c.x, c.y, c.z );

			if (i>0 && i<xc-2 && j>0) tmp = Vector(k*(hf[i-0] - hf[i+2]), 1, k*(hf[i-xc+1] - hf[i+xc+1])).normalize();
			else tmp.set(0,1,0);
			glNormal3f( tmp.x, tmp.y, tmp.z );
			glVertex3f( b.x, b.y, b.z );

			if (i>0 && i<xc-2 && j>0 && j<yc-2) tmp = Vector(k*(hf[i-0+xc] - hf[i+2+xc]), 1, k*(hf[i+1] - hf[i+2*xc+1])).normalize();
			else tmp.set(0,1,0);
			glNormal3f( tmp.x, tmp.y, tmp.z );
			glVertex3f( d.x, d.y, d.z );

			if (i>0 && i<xc-2 && j>0 && j<yc-2) tmp = Vector(k*(hf[i-1+xc] - hf[i+1+xc]), 1, k*(hf[i-0] - hf[i+2*xc])).normalize();
			else tmp.set(0,1,0);
			glNormal3f( tmp.x, tmp.y, tmp.z );
			glVertex3f( c.x, c.y, c.z );
		}
		hf+=xc;
	}
	glEnd();
	glPopMatrix();
}

void Viewer::drawCollisionDetector(const RBCollisionDetector * detector) {
}

void Viewer::drawInteraction(const Interaction * interaction) {
}

////////////////////////////////////////////////////////////////////////////
/*!
	 Draw the scene using OpenGL. This function will extract geometry 
	 from an engine object and visualize the geometry using OpenGL.
	 This method should be called once per frame, when the graphics
	 should be rendered, typically after the simulate(real ) function
	 has been called in the engine.
	 The Viewer must be initialized with the init() method before 
	 this method can be used.

	 \param engine   
	 The engine object to be visualized.
 */
////////////////////////////////////////////////////////////////////////////


uint32 g_nContacts = 0;
Point g_aContacts[200];

void drawContact( const Point& kP )
{
	if( g_nContacts < 200 )
		g_aContacts[g_nContacts++] = kP;
}

void Viewer::drawScene(const Engine * engine)
{
	//cls
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	//lighting
	GLfloat dir[4]={0,0,0,1};
	glLightfv(GL_LIGHT0, GL_POSITION, dir);

	glTranslatef(0,0,-distance);
	glRotatef(xRotation,1,0,0);
	glRotatef(yRotation,0,1,0);
	glTranslatef(-target.x,-target.y,-target.z);

	//Normal rendering
	glPushAttrib(GL_COLOR_BUFFER_BIT);
	glDisable(GL_STENCIL_TEST);
	glDisable(GL_BLEND);
	uint32 e;	
	const Array < Item * >*allObj = engine->getItems();
	for (e = 0; e < allObj->getCardinality(); e++) {
		if (allObj->getElement(e)->hasCapability(RigidBodyCap)) {
			RigidBody *obj=(RigidBody *) allObj->getElement(e);
			drawRigidBody(obj, false, (obj->isActive()?1.0f:1.0f));
		} else if (allObj->getElement(e)->hasCapability(LiquidSurfaceCap)) {
			LiquidSurface *ls=(LiquidSurface *) allObj->getElement(e);
			drawLiquidSurface(ls);			
		} else if (allObj->getElement(e)->hasCapability(CharacterCap)) {
			Character *ch=(Character *) allObj->getElement(e);
//			drawCharacter (ch);
		}
	}

	if (drawBounds || drawInteractions){
		glDisable(GL_DEPTH_TEST);
		glDisable(GL_LIGHTING);
		glEnable(GL_BLEND);
	}

  if (drawBounds){
    for (e = 0; e < allObj->getCardinality(); e++) {
      if (allObj->getElement(e)->hasCapability(BoundedEntityCap)) {
        BoundedEntity *be=(BoundedEntity *) allObj->getElement(e);
        
        for(unsigned int q=0; q<be->getElements()->getCardinality(); q++){
          

          if(be->getElements()->getElement(q)->getBounds()->hasCapability(BoundingSphereCap))
          {
            BoundingSphere *b=(BoundingSphere*)be->getElements()->getElement(q)->getBounds();
            Point p=b->getOrigin();
            real r=b->getRadius();
            if (be->isActive()) glColor4f(0.5, 0.1, 0.1, 0.15f);
            else glColor4f(0.1, 0.1, 0.1, 0.15f);
            glPushMatrix();
            glTranslatef(p.x, p.y, p.z);
            glScalef(r,r,r);
            glCallList(sphereId);
            glPopMatrix();
          } else if(be->getElements()->getElement(q)->getBounds()->hasCapability(BoundingTwinBoxCap))
          {
            BoundingTwinBox *tb=(BoundingTwinBox*)be->getElements()->getElement(q)->getBounds();
            Point p=tb->getOBB()->center;
            Vector e=tb->getAABBExtent();
            
            glDisable(GL_DEPTH_TEST);
            glDisable(GL_LIGHTING);
            glEnable(GL_BLEND);
            glLightModelf(GL_LIGHT_MODEL_TWO_SIDE , 1.0f);

            OBB o = *tb->getOBB();
            glPushMatrix();
            glMatrixMode(GL_MODELVIEW);
            
            float mt[16];
            Util::createGLMatrixf(mt, Frame(o.matrix, o.center));
            /*if (be->isActive())*/ glColor4f(0.0f,1.0f,0.0f,0.2f);
            //else glColor4f(0.1, 0.1, 0.1, 0.15f);
            glMultMatrixf(mt);
            glScalef(o.extent.x*2, o.extent.y*2, o.extent.z*2);
            
            glCallList(boxId);
            glPopMatrix();

            glPushMatrix();
            if (be->isActive()) glColor4f(1.0f,0.0f,0.0f,0.2f);
            else glColor4f(0.1, 0.1, 0.1, 0.15f);
            glTranslatef(p.x,p.y,p.z);
            glScalef(e.x*2, e.y*2, e.z*2);
                        
            glCallList(boxId);
            glPopMatrix();
          
            glLightModelf(GL_LIGHT_MODEL_TWO_SIDE , 0.0f);
            glEnable(GL_DEPTH_TEST);
            glEnable(GL_LIGHTING);
            glDisable(GL_BLEND);

        }
		else if(be->getElements()->getElement(q)->getBounds()->hasCapability(BoundingAABBCap))
		{
			BoundingAABB *aabb=(BoundingAABB*)be->getElements()->getElement(q)->getBounds();
			Point p=aabb->origin;
			Vector e=aabb->corner;

			glDisable(GL_DEPTH_TEST);
			glDisable(GL_LIGHTING);
			glEnable(GL_BLEND);
			glLightModelf(GL_LIGHT_MODEL_TWO_SIDE , 1.0f);
			glPushMatrix();
			if (be->isActive()) glColor4f(1.0f,0.0f,0.0f,0.2f);
			else glColor4f(0.1, 0.1, 0.1, 0.15f);
			glTranslatef(p.x,p.y,p.z);
			glScalef(e.x*2, e.y*2, e.z*2);

			glCallList(boxId);
			glPopMatrix();

			glLightModelf(GL_LIGHT_MODEL_TWO_SIDE , 0.0f);
			glEnable(GL_DEPTH_TEST);
			glEnable(GL_LIGHTING);
			glDisable(GL_BLEND);

		}
        }
      }
    }
  }

	if (drawInteractions){
		glBegin(GL_LINES);
		for (e = 0; e < allObj->getCardinality(); e++) {
			if (allObj->getElement(e)->hasCapability(BoundedEntityCap)) {
				BoundedEntity *be=(BoundedEntity *) allObj->getElement(e);
				for(unsigned int q=0; q<be->getElements()->getCardinality(); q++){
					//BoundingSphere *b=(BoundingSphere*)be->getElements()->getElement(q)->getBounds();
					for(unsigned int qe=0; qe<be->getElements()->getElement(q)->getVolatileInteractions()->getCardinality(); qe++){
						ElementInteraction *ii=(ElementInteraction*)be->getElements()->getElement(q)->getVolatileInteractions()->getElement(qe);
						if (ii->isActive()) glColor4f(0.8, 0.4, 0.4, 0.3f);
						else glColor4f(0.4, 0.4, 0.4, 0.3f);
						Element *e1=ii->getElement1();
						Element *e2=ii->getElement2();
            Point p1, p2;
            if(e1->getBounds()->hasCapability(BoundingSphereCap))
            {
			  BoundingSphere *b1=(BoundingSphere*)e1->getBounds();
              p1=b1->getOrigin();
			} else if(e1->getBounds()->hasCapability(BoundingTwinBoxCap)){
				BoundingTwinBox *tw1=(BoundingTwinBox*)e1->getBounds();
				p1=tw1->getOBB()->center;
			} else if(e1->getBounds()->hasCapability(BoundingAABBCap)){
				BoundingAABB *ab1=(BoundingAABB*)e1->getBounds();
				p1=ab1->origin;
            }

            if(e1->getBounds()->hasCapability(BoundingSphereCap))
            {
              BoundingSphere *b2=(BoundingSphere*)e2->getBounds();
              p2=b2->getOrigin();
            } else if(e2->getBounds()->hasCapability(BoundingTwinBoxCap)){
              BoundingTwinBox *tw2=(BoundingTwinBox*)e2->getBounds();
              p2=tw2->getOBB()->center;
			} else if(e2->getBounds()->hasCapability(BoundingAABBCap)){
				BoundingAABB *ab2=(BoundingAABB*)e2->getBounds();
				p2=ab2->origin;
            }
						
						glVertex3f(p1.x, p1.y, p1.z);
						glVertex3f(p2.x, p2.y, p2.z);
					}
				}
			}
		}
		glEnd();
	}
/*
	glPushAttrib(GL_ALL_ATTRIB_BITS);
	glDisable(GL_LIGHTING);
	glDisable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);
	glLineWidth(2);
	glPointSize(2);
	const Set<Interaction*> *allInt=engine->getActiveInteractions();
	for (e = 0; e < allInt->getCardinality(); e++) {
		if (allInt->getElement(e)->hasCapability(RBConvexPolyhedronTriangleMeshDetectorCap)) {
			RBConvexPolyhedronTriangleMeshDetector* d=(RBConvexPolyhedronTriangleMeshDetector*)allInt->getElement(e);
			for(uint32 ci=0; ci<d->constraints.getCardinality(); ci++) {
				RBContactConstraint *cc=d->constraints.getElement(ci);
				if(cc->getConstraintError()>0)
					glColor3f(0,1,0);
				else
					glColor3f(1,0,0);
				Vector n=cc->getAxis();
				Point p1=cc->getPoint();
				Point p2=p1+n.scale(cc->getConstraintError());
				glBegin(GL_POINTS);
				glVertex3f(p1.x, p1.y, p1.z);
				glEnd();
				glBegin(GL_LINES);
				glVertex3f(p1.x, p1.y, p1.z);
				glVertex3f(p2.x, p2.y, p2.z);
				glEnd();
			}
		}
	}
	glPopAttrib();
*/


	glColor3f(1,0,0);
	float aRed[3] = {1,0,0};
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, aRed);
	
	for( e=0; e<g_nContacts; e++ )
	{
		Point p = g_aContacts[e];
		real r = 0.2f;
    glPushMatrix();
		glTranslatef( p.x, p.y, p.z );
    glScalef(r,r,r);
    glCallList(sphereId);
    glPopMatrix();
	}
	
	g_nContacts = 0;

/*

	// Draw constraints?
	glPushAttrib(GL_ALL_ATTRIB_BITS);
	glDisable(GL_LIGHTING);
	glDisable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);
	glLineWidth(2);
	glPointSize(2);

	
	RigidBodyModule *rbm = (RigidBodyModule *)engine->findModule(RigidBodyModuleCap);
	const Array<RBConstraint*> *cc=rbm->getConstraints();

	char tmp[100];
	sprintf( tmp, "jfd: %d", cc->getCardinality() );
	drawText( 0,0,tmp );

	for (e = 0; e < cc->getCardinality(); e++) {
		if (cc->getElement(e)->hasCapability(RBContactConstraintCap)){
			RBContactConstraint *contact = (RBContactConstraint *)contact;
			if(contact->getConstraintError()>0) glColor3f(0,1,0);
			else glColor3f(1,0,0);
			Vector n=contact->getAxis();
			Point p1=contact->getPoint();
			Point p2=p1+n.scale(contact->getConstraintError());

#ifdef PS2
			real r = 5.0f;
      glPushMatrix();
			glTranslatef( p1.x, p1.y, p1.z );
      glScalef(r,r,r);
      glCallList(sphereId);
      glPopMatrix();
#else
			glBegin(GL_POINTS);
			glVertex3f(p1.x, p1.y, p1.z);
			glEnd();
			glBegin(GL_LINES);
			glVertex3f(p1.x, p1.y, p1.z);
			glVertex3f(p2.x, p2.y, p2.z);
			glEnd();
#endif
		}
	}
	
	

	glPopAttrib();
*/

	if (drawBounds || drawInteractions){
		glEnable(GL_LIGHTING);
		glDisable(GL_BLEND);
		glEnable(GL_DEPTH_TEST);
	}

	glPopAttrib();
	drawLogo();
	glFlush();
}

void Viewer::setTargetDistance(real distance) {

	this->distance=distance;

	Frame camFrame;
	camFrame.rotate(-(real)(M_PI/180.0)*xRotation, 0, 0);
	camFrame.rotate(0, -(real)(M_PI/180.0)*yRotation, 0);
	camFrame.setOrigin(target);
	position=camFrame.transformToParent(Point(0,0,distance));

}

void Viewer::setCameraPosition(const Point & position) {

	this->position=position;

	Vector look=target.getVectorTo(position);
	distance=look.getLength();
	real pitch=(real)asinr(look.y/distance);
	yRotation=(real)((look.z>=0)?180/M_PI*asinr(-look.x/distance/cosr(pitch)):180-180/M_PI*asinr(-look.x/distance/cos(pitch)));
	xRotation=(real)(180/M_PI*pitch);
}

void Viewer::setCameraTarget(const Point & target) {

	this->target=target;

	Vector look=target.getVectorTo(position);
	distance=look.getLength();
	real pitch=(real)asinr(look.y/distance);
	yRotation=(real)((look.z>=0)?180/M_PI*asinr(-look.x/distance/cosr(pitch)):180-180/M_PI*asinr(-look.x/distance/cos(pitch)));
	xRotation=(real)(180/M_PI*pitch);
}

real Viewer::getTargetDistance() const {
	return distance;
}

Point Viewer::getCameraTarget() const {
	return target;
}

Point Viewer::getCameraPosition() const {
	return position;
}

void Viewer::enableShadows(bool enabled) {
	showShadows=true; 
}

void Viewer::toggleShadows() {
	showShadows=!showShadows; 
}

void Viewer::arcRotate(float dx, float dy) {

	xRotation+=dx;
	yRotation+=dy;

	Frame camFrame;
	camFrame.rotate(-(real)M_PI/(real)180.0*xRotation, 0, 0);
	camFrame.rotate(0, -(real)M_PI/(real)180.0*yRotation, 0);
	camFrame.setOrigin(target);
	position=camFrame.transformToParent(Point(0,0,distance));

}

Vector Viewer::getPixelDirection(int x, int y) const {
	Frame camFrame;
	camFrame.rotate(-(real)M_PI/(real)180.0*xRotation, 0, 0);
	camFrame.rotate(0, -(real)M_PI/(real)180.0*yRotation, 0);
	GLfloat h = (GLfloat) height / (GLfloat) width;
	real xx=x/(real)width*(real)2.0-(real)1.0;
	real yy=-y/(real)height*(real)2.0*h+h;
	return camFrame.transformToParent(Vector(xx,yy,-1).normalize());
}


void Viewer::drawBar(real x, real y, real w, real h){
	glPushAttrib(GL_LIGHTING | GL_BLEND | GL_STENCIL_TEST | GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);
	glEnable(GL_BLEND);
	glDisable(GL_STENCIL_TEST);
	glDisable(GL_DEPTH_TEST);

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glBegin(GL_QUADS);
	glVertex3f(x,y,0);
	glVertex3f(x+w,y,0);
	glVertex3f(x+w,y+h,0);
	glVertex3f(x,y+h,0);
	glEnd();

	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	glPopAttrib();
  }
  
	void gdrawText(real x, real y, const char *str)
	{
		Viewer::drawText(x,y,str);
	}

  void Viewer::drawText(real x, real y, const char *str){

#ifdef PS2
		if( EFont::getFont() == NULL )
			EFont::setFont( new EFont( "font\\testfont" ) );
	
		ERGBA32 kCol = gelGetColor();

		EFont::getFont()->setColor( kCol );
		EFont::getFont()->drawText( x, y, str );

#else
	glPushAttrib(GL_LIGHTING | GL_BLEND | GL_STENCIL_TEST | GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);
	glEnable(GL_BLEND);
	glDisable(GL_STENCIL_TEST);
	glDisable(GL_DEPTH_TEST);

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glTranslatef(x,y,0);
	glScalef(0.0003,0.0003,0.0003);

	int32 i=0;
	while(str[i]!='\0') glutStrokeCharacter(GLUT_STROKE_MONO_ROMAN, str[i++]);
	
	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	glPopAttrib();
#endif
  }

#ifdef MEQ_PROFILING
  void Viewer::drawProfiler(){
	char str[256];
	glColor4f(0,0,0,0.4);
	drawBar(0.65,-1,0.35,2);
	real hh=0;

	real tot=Profiler::getAccTime(0);

	glColor4f(1,1,1,1);
	real factor=1.0f/0.01f*1.5f;
	drawBar(0.94f,-0.9f,0.02f, tot*factor);
	sprintf(str, "%.2f ms", 1000*tot);
	drawText(0.7f, 0.9f, str);
	drawText(0.7, 0.40, "Total");

	real acc=0;
	int i;
	for(i=1; i<MEQ_PROFILE_TASKS; i++){
		acc+=Profiler::getAccTime(i);
		real w=0.02f;
		real h=Profiler::getAccTime(i) * factor;
		real x=0.97f;
		real y=-0.90f+hh;
		hh+=h;
		glColor4f(0.5+(i+2)%3,0.5+(i%3),0.5+((i+1)%3),1);
		drawBar(x,y,w,h);
		sprintf(str, "%.2f %i%%", 1000*Profiler::getAccTime(i), (int)(100*(Profiler::getAccTime(i)/tot)));	  
		drawText(0.7, 0.9-i*0.05, str);

		if (i==1) drawText(0.7, 0.35, "Proximity");
		if (i==2) drawText(0.7, 0.30, "Collision");
		if (i==3) drawText(0.7, 0.25, "Solver");
		if (i==4) drawText(0.7, 0.20, "Bounds");
		if (i==5) drawText(0.7, 0.15, "Safetime");
		if (i==6) drawText(0.7, 0.10, "Update");
	}

	glColor4f(1,1,1,1);
	sprintf(str, "%.2f %i%%", 1000*(tot-acc), (int)(100*((tot-acc)/tot)));
	drawText(0.7, 0.9-i*0.05, str);
	sprintf(str, "Overhead");
	drawText(0.7, 0.05, str);
	/*
	sprintf(str, "MM: %i kB allocated in %i allocations", 
		MemoryManager::getInstance()->getAllocationSize()/1024, 
		MemoryManager::getInstance()->getAllocationCount()); 
	glColor3f(0.7f, 1.0f, 0.7f);
	drawText(-0.95f, -0.90f, str);
	*/
	sprintf(str, "SysAlc: %i kB allocated in %i allocations", 
		MemoryManager::getInstance()->getAllocator()->getAllocationSize()/1024, 
		MemoryManager::getInstance()->getAllocator()->getAllocationCount()); 
	glColor3f(0.7f, 1.0f, 0.7f);
	drawText(-0.95f, -0.95f, str);
  }
  #endif
}
