#ifndef GLCONFORMAL_H
#define GLCONFORMAL_H 

#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include "Conformal.h"

class GlConformal : public Conformal::Entidades {
  private:
	std::vector<Conformal::circulo> Z;
	std::vector<Conformal::esfera>  S;
	std::vector<Conformal::linea>   L;
	std::vector<Conformal::plano>   P;

  public:   

	GlConformal();
	~GlConformal();

	// Quadrics are used to draw many different shapes.
	GLUquadricObj *GeneralQuadric;

	// Dibuja las entidades especifiadas por valOp
	void dibuja(int valOp = 0xFF000);

	/*************** CIRCULO ****************/
	// Agrega un Circulo al vector Z
	void addCirculo(clifford z0, float angulo = 15, bool solido = false);
	// Dibuja un Circulo
	void dibujaCirculo(clifford z0, float angulo = 15, bool solido = false);
	// Dibuja un Circulo
	void dibujaCirculo(Conformal::circulo circ0);
	// Dibuja los Circulos del vector Z
	void dibujaCirculos();

	/*************** ESFERA ****************/
	// Agrega una Esfera al vector S
	void addEsfera(clifford s0, bool solido = false);
	// Dibuja una Esfera
	void dibujaEsfera(clifford s0, bool solido = false);
	// Dibuja una Esfera
	void dibujaEsfera(Conformal::esfera esf0);
	// Dibuja las Esfera del vector S
	void dibujaEsferas();

	/*************** PLANO ****************/
	// Agrega un Plano al vector P
	void addPlano(clifford p0, bool solido = true);
	// Dibuja un Plano
	void dibujaPlano(clifford p0, bool solido = true);
	// Dibuja un Plano
	void dibujaPlano(Conformal::plano pla0);
	// Dibuja los Plano del vector P
	void dibujaPlanos();

	/*************** LINEA ****************/
	// Agrega una Linea al vector L
	void addLinea(clifford p0, clifford p00);
	void addLinea(Point3D p0, Point3D p00);
	// Dibuja un Linea
	void dibujaLinea(Point3D p0, Point3D p00);
	void dibujaLinea(clifford p0, clifford p00);
	// Dibuja un Plano
	void dibujaLinea(Conformal::linea lin0);
	// Dibuja los Plano del vector P
	void dibujaLineas();
};

#endif

