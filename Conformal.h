#ifndef CONFORMAL_H
#  define CONFORMAL_H 

#  include <vector>
#  include <geovis/G410.h>
//#  include "G410.h"

namespace Conformal {

  class circulo {
    public:
	clifford z; // Circulo en conformal Dual
	float    a; // Angulo de rotación del circulo
	float    r; // Radio del circulo
	Point3D  c; // Centro del circulo
	Point3D  n; // Normal del circulo
	bool     t; // Dibuja el circulo solido o solo contorno
  };

  class esfera {
    public:
	clifford s; // Esfera en conformal Dual
	float    r; // Radio de la esfera
	Point3D  c; // Centro de la esfera
	bool     t; // La esfera es solida (glu) o transparte (glut)
  };

  class plano : public circulo {
    public:
	clifford p; // Plano en conformal Dual
  };

  class ppuntos{
    public:
	clifford pp; // Par de puntos en conformal Dual
	Point3D  p1; // Primer punto
	Point3D  p2; // Segundo punto
  };

  class linea : public ppuntos {
    public:
	clifford l;  // Linea en conformal Dual
  };

  class Entidades {

    public:   

	Entidades();
	~Entidades();

	clifford Ic;	// I (pseudoescalar) Conformal
	clifford Ie;	// Ie (pseudoescalar) Euclidiano

	/*************** CIRCULO ****************/
	// extrae los datos necesarios del circulo
	circulo extractCir(clifford z1, float angulo = 15, bool solido = false);

	/*************** ESFERA ****************/
	// extrae los datos necesarios de la esfera
	esfera extractEsf(clifford s1, bool solido = false);

	/*************** PLANO ****************/
	// extrae los datos necesarios del plano
	plano extractPla(clifford p1, bool solido = true);

	/*************** LINEA ****************/
	// extrae los datos necesarios de la linea
	linea extractLin(clifford p1, clifford p2);
	linea extractLin(Point3D p1, Point3D p2);

	/*************** Par de Puntos ****************/
	// extrae los datos necesarios de la linea
	ppuntos extractPpun(clifford p1, clifford p2);
	ppuntos extractPpun(Point3D p1, Point3D p2);

	// Hace el producto cruz de dos puntos o vectores
	Point3D pCruz(Point3D p1, Point3D p2);
	// Hace el producto punto de dos puntos o vectores
	float pPunto(Point3D p1, Point3D p2);
	// Hade la normalización de un puto o vector
	Point3D normaliza(Point3D p0);

  };

}; // namespace Conformal

// Impreción de las entidades
std::ostream& operator<<(std::ostream& out, Conformal::circulo zo);
std::ostream& operator<<(std::ostream& out, Conformal::esfera so);
std::ostream& operator<<(std::ostream& out, Conformal::plano po);
std::ostream& operator<<(std::ostream& out, Conformal::ppuntos ppo);
std::ostream& operator<<(std::ostream& out, Conformal::linea lo);

#endif

