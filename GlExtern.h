#ifndef GLEXTERN_H
#define GLEXTERN_H 

#include <GL/gl.h>
#include <GL/glu.h>

#include <vector>
#include <geovis/geometer.h>
#include <geovis/line3d.h>
#include "GlConformal.h"

#include "GlTextura.h"

#include "ConfigProg.h"

//#define ALTURA_DEL_LASER 500

//**********************************************//
#  define GLEXT_P3D	0x0010
#  define GLEXT_P3DQ	0x0020
#  define GLEXT_L3D	0x0040
#  define GLEXT_L3DLOOP	0x0080
#  define GLEXT_W3D	0x0100
#  define GLEXT_M3D	0x0200
//**********************************************//
#  define GLEXT_TEXTURA	0x00100000
#  define GLEXT_PLANO	0x00200000
#  define GLEXT_CIELO	0x00400000

// Instancias externas de las variables globales
extern Geometer *geometer;

class GlExtern {
  private:
	bool dibujaLines3D;
	bool dibujaLines3DLoop;
	bool dibujaWalls3D;
	bool dibujaPoint3DQuads;
	bool dibujaArPosePoints;

	std::vector<Point3D>  pun3D;
	std::vector<ArPose>   punArPose;
	std::vector<ArPose>   punArPoseGlobal;
	std::vector<Point3D>  pun2D;
	std::vector<Line3D>   lin3D, lin3DL, lin3DG;

	int g410Opciones;
	int glOpciones;

	GlTextura  *glPiso;
	GlTextura  *glCielo;

        float myColor[3];

	void rotaColor();

  public:   

	GlExtern();
	~GlExtern();

        // Quadrics are used to draw many different shapes.
	GLUquadricObj *GeneralQuadric;

	GlConformal glConf;

	bool esLaserVisible;

	// Función principal que dibuja en el canvas OpenGL
	void dibuja();

	void ejesXYZ();

	// Función que dibuja un vertice en OpenGL
	void glVertex(Point3D p);
	// Pone  el color de acuerdo a AARRGGBB en formato decimal, donde alfa es FF = transparente y 00 = solido
	void glColor(int color = 0xFFFFFF);

	// Función que avilita a glDrawLines3D
	void glDrawLines3D(bool drawL);
	// Función que dibuja lineas en 3D
	void glDrawLines3D(std::vector<Line3D> lines3D, float R=1.0f, float G=1.0f, float B=1.0f, bool autoColor = false);

	// Función que avilita a glDrawWalls3D
	void glDrawWalls3D(bool drawW);
	// Función que dibuja paredes en 3D
	void glDrawWalls3D(std::vector<Line3D> lines3D, float alto = 1000);

	// Habilita glDrawPoint3DQuads
	void glDrawPoint3DQuads(bool drawQ);
	// Dibuja rectangulos con 4 puntos
	void glDrawPoint3DQuads(std::vector<Point3D> vp0);

	// Dibuja los puntos
	void glDrawPoints(std::vector<Point3D> vp0);

	// Habilita a glDrawArPosePoints
	void glDrawArPosePoints(bool drawArP);
	// Dibuja los puntos obtenidos por el laser
	void glDrawArPosePoints(std::vector<ArPose> points, float R=0, float G=1, float B=0);
	
	// Habilita a glDrawLines3DLoop
	void glDrawLines3DLoop(bool drawLLoop);
	// Dibuja Lineas uniendo los puntos obtenidos por el Laser
	void glDrawLines3DLoop(std::vector<ArPose> points0);
		
        void glDrawPunto2D(std::vector<Point3D> points, float R=1, float G=1, float B=1);


	void glAddPoint3D(Point3D p0);
	void glAddArPosePoints(std::vector<ArPose> arP0, std::vector<ArPose> arP1, std::vector<Point3D>  pun2D1);
	void glAddMap3D(std::vector<Line3D> lines3, bool agregar = false);
	void glAddLMap3D(std::vector<Line3D> lines3);
	void glAddGMap3D(std::vector<Line3D> lines3);

	// Punto Laser 2D a Punto Laser 3D
	Point3D pl2dapl3d(float px, float py);

	// Habilita las todas las opciones mediante un parametro
	void opciones(int opcion);
	void eOpciones(int eOp);

	void texturas();

};

#endif

