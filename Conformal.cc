#include "Conformal.h"

namespace Conformal {

Entidades::Entidades() {
  InitG410();
  Ic.v[31]=-1;	// I (pseudoescalar) Conformal
  Ie.v[16]=-1;	// Ie (pseudoescalar) Euclidiano
}

Entidades::~Entidades(){
}

circulo Entidades::extractCir(clifford z1, float angulo, bool solido){
  clifford z, lineaD, planoD, p, centroC;
  circulo  circ;
  //float norma;

  z = z1 * Ic;
  lineaD = z ^ ee;
  planoD = z1 ^ ee;
  p = planoD * Ic;

  // Circulo
  circ.z = z1;
  circ.t = solido;

  // Angulo
  circ.a = angulo;
  
  // Normal
  circ.n.x = lineaD.get(145);
  circ.n.y = lineaD.get(245);
  circ.n.z = lineaD.get(345);
/*
  norma = sqrt((circ.n.x*circ.n.x) + (circ.n.y*circ.n.y) + (circ.n.z*circ.n.z));

  circ.n.x /= norma;
  circ.n.y /= norma;
  circ.n.z /= norma;
*/
  circ.n = normaliza(circ.n);

  // Radio
  circ.r = sqrt( fabs( dot(z1,z1).get(0) / dot(planoD,planoD).get(0) ) ) / 2;

  centroC = dot( dot( lineaD, p ), eb );
  centroC.normalizeE();

  // Centro
  circ.c.x = -1 * centroC.get(1);
  circ.c.y = -1 * centroC.get(2);
  circ.c.z = -1 * centroC.get(3);

  return(circ);

}

/***********************************************************/

esfera Entidades::extractEsf(clifford s1, bool solido){
  clifford s; //, cen;
  esfera esf;
  double nor;

  s = s1 * Ic;

  // normalizamos la esfera dividiendo entre e0
  nor = s.get(5) - s.get(4);
  s = s / nor;
  
  //cen = s + 0.25*(s*s*ee);
  //cen = (s ^ e45)* e45;

  // Esfera
  esf.s = s1;
  esf.t = solido;
  // radio
  esf.r = sqrt( dot(s,s).get(0) );
  esf.c.x =  s.get(1);
  esf.c.y =  s.get(2);
  esf.c.z =  s.get(3);
  /*
  esf.c.x = -1 * cen.get(1);
  esf.c.y = -1 * cen.get(2);
  esf.c.z = -1 * cen.get(3);
  */

  return esf;

}

/***********************************************************/

plano Entidades::extractPla(clifford p1, bool solido){
  clifford z, lineaD, planoD, p, centroC;
  plano  plan;
  //float norma;

  z = p1 * Ic;
  lineaD = z ^ ee;
  planoD = p1 ^ ee;
  p = planoD * Ic;

  // Circulo del plano
  plan.z = p1;

  // Plano 
  plan.p = p1 ^ ee;
  plan.t = solido;

  // Angulo
  plan.a = 90;
  
  // Normal
  plan.n.x = lineaD.get(145);
  plan.n.y = lineaD.get(245);
  plan.n.z = lineaD.get(345);
/*
  norma = sqrt((plan.n.x*plan.n.x) + (plan.n.y*plan.n.y) + (plan.n.z*plan.n.z));

  plan.n.x /= norma;
  plan.n.y /= norma;
  plan.n.z /= norma;
*/
  plan.n = normaliza(plan.n);

  // Radio
  //plan.r = sqrt( fabs( dot(p1,p1).get(0) / dot(planoD,planoD).get(0) ) ) / 2;
  plan.r = sqrt( fabs( dot(p1,p1).get(0) / dot(planoD,planoD).get(0) ) );

  centroC = dot( dot( lineaD, p ), eb );
  centroC.normalizeE();

  // Centro
  plan.c.x = -1 * centroC.get(1);
  plan.c.y = -1 * centroC.get(2);
  plan.c.z = -1 * centroC.get(3);

  return(plan);

}

/***********************************************************/

linea Entidades::extractLin(clifford p1, clifford p2){
  linea lin;
  // Par de puntos
  p1.setC(p1.get(1), p1.get(2), p1.get(3));
  p2.setC(p2.get(1), p2.get(2), p2.get(3));
  lin.pp= p1 ^ p2;
  // Primer y Segundo punto
  lin.p1=Point3D(p1.get(1), p1.get(2), p1.get(3));
  lin.p2=Point3D(p2.get(1), p2.get(2), p2.get(3));
  // Linea 
  lin.l = lin.pp ^ einf;
  return(lin);
}

linea Entidades::extractLin(Point3D p1, Point3D p2){
  linea lin;
  clifford a(p1.x,p1.y,p1.z), b(p2.x,p2.y,p2.z);
  // Par de puntos
  lin.pp= a ^ b;
  // Primer y Segundo punto
  lin.p1=p1;
  lin.p2=p2;
  // Linea 
  lin.l = lin.pp ^ einf;
  return(lin);
}

/***********************************************************/

ppuntos Entidades::extractPpun(clifford p1, clifford p2){
  ppuntos pdp;
  // Par de puntos
  pdp.pp= p1 ^ p2;
  // Primer y Segundo punto
  pdp.p1=Point3D(p1.get(1), p1.get(2), p1.get(3));
  pdp.p2=Point3D(p2.get(1), p2.get(2), p2.get(3));
  return(pdp);
}

ppuntos Entidades::extractPpun(Point3D p1, Point3D p2){
  ppuntos pdp;
  clifford a(p1.x,p1.y,p1.z), b(p2.x,p2.y,p2.z);
  // Par de puntos
  pdp.pp= a ^ b;
  // Primer y Segundo punto
  pdp.p1=p1;
  pdp.p2=p2;
  return(pdp);
}

/***********************************************************/

Point3D Entidades::pCruz(Point3D p1, Point3D p2){
  Point3D res;
  res.x = p1.y * p2.z - p1.z * p2.y;
  res.y = p1.z * p2.x - p1.x * p2.z;
  res.z = p1.x * p2.y - p1.y * p2.x;
  return res;
}

float Entidades::pPunto(Point3D p1, Point3D p2){
  return (p1.x*p2.x + p1.y*p2.y + p1.z*p2.z);
}

Point3D Entidades::normaliza(Point3D p0) {
  Point3D res;
  float norma;

  norma = sqrt((p0.x*p0.x) + (p0.y*p0.y) + (p0.z*p0.z));

  res.x = p0.x/norma;
  res.y = p0.y/norma;
  res.z = p0.z/norma;

  return res;
}

}; //namespace Conformal 

std::ostream& operator<<(std::ostream& out, Conformal::circulo zo) {
  out << "z : " << zo.z << std::endl;
  out << "radio  : " << zo.r << std::endl;
  out << "angulo : " << zo.a << std::endl;
  out << "centro : " << zo.c << std::endl;
  out << "normal : " << zo.n << std::endl;
  return out;
}

std::ostream& operator<<(std::ostream& out, Conformal::esfera so){
  out << "s : " << so.s << std::endl;
  out << "radio  : " << so.r << std::endl;
  out << "centro : " << so.c << std::endl;
  return out;
}

std::ostream& operator<<(std::ostream& out, Conformal::plano po) {
  out << "p : " << po.p << std::endl;
  out << "z : " << po.z << std::endl;
  out << "radio  : " << po.r << std::endl;
  out << "angulo : " << po.a << std::endl;
  out << "centro : " << po.c << std::endl;
  out << "normal : " << po.n << std::endl;
  return out;
}

std::ostream& operator<<(std::ostream& out, Conformal::ppuntos ppo) {
  out << "pp : " << ppo.pp << std::endl;
  out << "p1 : " << ppo.p1 << std::endl;
  out << "p2 : " << ppo.p2 << std::endl;
  return out;
}

std::ostream& operator<<(std::ostream& out, Conformal::linea lo) {
  out << "l  : " << lo.l << std::endl;
  out << "pp : " << lo.pp << std::endl;
  out << "p1 : " << lo.p1 << std::endl;
  out << "p2 : " << lo.p2 << std::endl;
  return out;
}

