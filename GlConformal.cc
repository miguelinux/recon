#include "GlConformal.h"

GlConformal::GlConformal() {
  GeneralQuadric = gluNewQuadric();
}

GlConformal::~GlConformal(){
  gluDeleteQuadric(GeneralQuadric);
}

void GlConformal::dibuja(int valOp){
  if (valOp & G410_ESFERA)	{ glColor3f(1.0f,0.0f,0.0f); dibujaEsferas(); }
  if (valOp & G410_CIRCULO)	{ glColor3f(0.0f,1.0f,0.0f); dibujaCirculos(); }
  if (valOp & G410_PLANO)	{ glColor3f(0.0f,0.0f,1.0f); dibujaPlanos(); }
  if (valOp & G410_LINEA)	{ glColor3f(1.0f,1.0f,0.0f); dibujaLineas(); }
}

void GlConformal::addCirculo(clifford z0, float angulo, bool solido){
  Conformal::circulo zD = extractCir(z0,angulo, solido);
  Z.push_back( zD );
}

void GlConformal::dibujaCirculo(clifford z0, float angulo, bool solido){
  Conformal::circulo zD = extractCir(z0,angulo, solido);
  dibujaCirculo( zD );
}

void GlConformal::dibujaCirculo(Conformal::circulo circ0){
  int cont, pasos = int( ceil(360.0f / circ0.a) );
  clifford rotor,rotorI;
  //	Secrean los rotores			 (circ0.a*M_PI/180)/2
  rotor=makeRotor(circ0.n.x,circ0.n.y,circ0.n.z, (circ0.a/360)*M_PI );
  rotorI=invRotor(rotor);

  // Se localiza un vector perpendicular al vector normal
  Point3D p(circ0.n.x + 1,circ0.n.y + 2,circ0.n.z + 3);
  Point3D vecN=pCruz(circ0.n,p);

  // Se normaliza y multiplica por el radio
  vecN=normaliza(vecN);
  vecN=vecN*circ0.r;

  clifford punto(vecN.x, vecN.y, vecN.z);

  if (circ0.t)
    glBegin(GL_POLYGON);
  else
    glBegin(GL_LINE_LOOP);

    for (cont=0;cont<pasos;cont++) {
      p.x=punto.get(1) + circ0.c.x;
      p.y=punto.get(2) + circ0.c.y;
      p.z=punto.get(3) + circ0.c.z;

      glVertex3f(p.x,p.y,p.z);

      punto = rotor * punto * rotorI;
    }

  glEnd();

}

void GlConformal::dibujaCirculos(){
  for (std::vector<Conformal::circulo>::iterator it = Z.begin(); it != Z.end(); it++) {
    dibujaCirculo( *it );
  }
}

/***********************************************************/

void GlConformal::addEsfera(clifford s0, bool solido){
  Conformal::esfera sD = extractEsf(s0,solido);
  S.push_back( sD );
}

void GlConformal::dibujaEsfera(clifford s0, bool solido){
  Conformal::esfera sD = extractEsf(s0,solido);
  dibujaEsfera( sD );
}

void GlConformal::dibujaEsfera(Conformal::esfera esf0){
  glPushMatrix();
    glTranslatef(esf0.c.x,esf0.c.y,esf0.c.z);
    if (esf0.t)
      gluSphere(GeneralQuadric, esf0.r, 12, 8);
    else
      glutWireSphere(esf0.r,12,8);
  glPopMatrix();
}

void GlConformal::dibujaEsferas(){
  for (std::vector<Conformal::esfera>::iterator it = S.begin(); it != S.end(); it++) {
    dibujaEsfera( *it );
  }
}

/***********************************************************/

void GlConformal::addPlano(clifford p0, bool solido){
  Conformal::plano pD = extractPla(p0, solido);
  P.push_back( pD );
}

void GlConformal::dibujaPlano(clifford p0, bool solido){
  Conformal::plano pD = extractPla(p0, solido);
  dibujaPlano( pD );
}

void GlConformal::dibujaPlano(Conformal::plano pla0){
  int cont, pasos = 4;
  clifford rotor,rotorI;
  //	Secrean los rotores		      (pla0.a*M_PI/180)/2
  rotor=makeRotor(pla0.n.x,pla0.n.y,pla0.n.z, (0.25)*M_PI );
  rotorI=invRotor(rotor);

  // Se localiza un vector perpendicular al vector normal
  Point3D p(pla0.n.x + 1,pla0.n.y + 2,pla0.n.z + 3);
  Point3D vecN=pCruz(pla0.n,p);

  // Se normaliza y multiplica por el radio
  vecN=normaliza(vecN);
  vecN=vecN*pla0.r;

  clifford punto(vecN.x, vecN.y, vecN.z);

  if (pla0.t)
    glBegin(GL_QUADS);
  else
    glBegin(GL_LINE_LOOP);

    for (cont=0;cont<pasos;cont++) {
      p.x=punto.get(1) + pla0.c.x;
      p.y=punto.get(2) + pla0.c.y;
      p.z=punto.get(3) + pla0.c.z;

      glVertex3f(p.x,p.y,p.z);

      punto = rotor * punto * rotorI;
    }

  glEnd();

}

void GlConformal::dibujaPlanos(){
  for (std::vector<Conformal::plano>::iterator it = P.begin(); it != P.end(); it++) {
    dibujaPlano( *it );
  }
}

/***********************************************************/

void GlConformal::addLinea(clifford p0, clifford p00){
  Conformal::linea lD = extractLin(p0,p00);
  L.push_back( lD );
}

void GlConformal::addLinea(Point3D p0, Point3D p00){
  Conformal::linea lD = extractLin(p0,p00);
  L.push_back( lD );
}

void GlConformal::dibujaLinea(Point3D p0, Point3D p00){
  Conformal::linea lD = extractLin(p0,p00);
  dibujaLinea( lD );
}

void GlConformal::dibujaLinea(clifford p0, clifford p00){
  Conformal::linea lD = extractLin(p0,p00);
  dibujaLinea( lD );
}

void GlConformal::dibujaLinea(Conformal::linea lin0){
  glBegin(GL_LINES);
    glVertex3f(lin0.p1.x,lin0.p1.y,lin0.p1.z);
    glVertex3f(lin0.p2.x,lin0.p2.y,lin0.p2.z);
  glEnd();
}

void GlConformal::dibujaLineas(){
  for (std::vector<Conformal::linea>::iterator it = L.begin(); it != L.end(); it++) {
    dibujaLinea( *it );
  }
}

