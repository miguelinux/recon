#ifndef MAPA3D_H
#  define MAPA3D_H

#include <geovis/Match.h>
#include <geovis/line3d.h>
#include <geovis/BodyEye.h>
#include <geovis/LaserLines.h>

#include <fstream>
#include <set>

#include "Conformal.h"

#define ERR_THETA 4.0
#define ERR_RHO  25.0
#define ERR_X_Y_DIS  500.0 // Error de distancias en X y Y
#define ERR_MAG  150.0 // Error de magnitud de la diferencia de momento

// Coordenadas de Hough
struct houghCoor {

  double rho, theta; // Rho y Theta coorrespondientes
  short lin;  // Num. de lina a la que pertenecen

  bool operator()(houghCoor chp1, houghCoor chp2) const
  {
    return chp1.rho < chp2.rho;
  }
};


class Mapa3D { 

  private:
   BodyEye *myBodyeye;  // Tranformaciones entre el mundo y las entidades

   int nSets;  // Numero de muestras tomadas
   std::vector<Conformal::linea> mapaG, mapaL;	// mapas Global y Local
   std::vector<LaserLines::Line> linesG, linesL;	// lineas Global y Local

   // The lines used for tracking and motion estimation
   Match::LineParams La[MAX_LINE_MATCHES], Lb[MAX_LINE_MATCHES];
   // The number of lines stored
   int nLa, nLb, nMatches, *matches;
   Corner c1,c2;
   Point3D p1,p2;
   houghCoor hcp;

   double errX, errY, errTh;

   std::set<houghCoor, houghCoor> sHG,sHL; // setHough[Global | Local]

   std::ofstream logArchivo;

  public:
   Conformal::Entidades cnfml;

   Mapa3D();
   Mapa3D(BodyEye *mBe);
   ~Mapa3D();

   // Establece el BodyEye
   void setBE(BodyEye *mBe);

   // Carga un archivo con lecturas del laser
   std::vector<Corner> loadLaserReadings(const char *FileName);

   // Crea las lineas apartir de el vector de Corners dados
   std::vector<LaserLines::Line> getLaserLines(std::vector<Corner> corners,
						double THRESHOLD,
						int MinPoints = 10,
						bool DoFit = true);

   // Guarda las Lineas de Laser en 3D
   void saveLaserLines3D(const char *FileName, std::vector<Line3D> vL3D);

   // Carga los datos de un archivo a mapaG
   void cargaMG(const char *FileName);

   // Obtiene los parametros de la linea
   void parametros(std::vector<Conformal::linea> lines, bool esGlobal = false);

   // Pasa una LaserLine a Linea en conformal
   std::vector<Conformal::linea> aConformal(std::vector<LaserLines::Line> lines);
   // Pasa una Line3D a Linea en conformal
   std::vector<Conformal::linea> aConformal(std::vector<Line3D> vLin3D);

   // Tranforma las Lineas localas al mapa global
   std::vector<Conformal::linea> transLaG(std::vector<Conformal::linea> lctmp);

   // Fusiona las Lineas del mapa global con el mapa Local
   void fuseMatchLines(int *matches);

   // Verifica que no halla sobrelapamiento en las lineas
   void verifik(int *matches);

   // Procesa la creación del mapa, corr = true, si se corriguio el error de odometria
   void procesa(std::vector<LaserLines::Line> lines, char corr = 0);

   // Obtiene lineas en 3D de las lineas dadas
   std::vector<Line3D> getL3D(std::vector<LaserLines::Line> lines);

   // Obtiene las lineas Locales
   std::vector<Line3D> getLL3D();

   // Obtiene las lineas Globales
   std::vector<Line3D> getGL3D();

   // Limpia todos los datos
   void clear();

   // Hace el match de las lineas con conformal
   std::vector<short> matchPP();

   // Devuelve los errores de posición causados por la odometria
   void calcError(float *eX, float *eY, float *eTh);

   // Tranforma puntos del laser de 2D a 3D (igual a glExtern)
   Point3D pl2dapl3d(float px, float py);

   // Transforma puntos de 3D a puntos de 2D
   Corner pl3dapl2d(Point3D p3D);


};

#endif

