#include "GlExtern.h"

extern ConfigProg *confProg;

GlExtern::GlExtern(){

  dibujaLines3D = false;
  dibujaLines3DLoop = false;
  dibujaWalls3D = false;
  dibujaPoint3DQuads = false;
  dibujaArPosePoints = false;

  GeneralQuadric = gluNewQuadric();

  g410Opciones=0;
  glOpciones=0;

  glPiso = 0;
  glCielo = 0;

  myColor[0]=0.0f;
  myColor[1]=0.0f;
  myColor[2]=0.0f;

}

GlExtern::~GlExtern(){
  gluDeleteQuadric(GeneralQuadric);
  if(glPiso) delete glPiso;
  if(glCielo) delete glCielo;
}

void GlExtern::dibuja(){
  ejesXYZ();

  geometer->glGeometer.dibuja();

  glConf.dibuja(g410Opciones);

  texturas();

  if (g410Opciones & G410_PUNTO){
    glDrawPoints(pun3D);
  }
  
  if (dibujaArPosePoints) {

    glDrawPunto2D( pun2D );

    glPushMatrix();
      if ( geometer->usaSim() )
        geometer->glGeometer.gotoLaserZero();
      else
        geometer->glGeometer.gotoLaser();
      glDrawArPosePoints( punArPose );
    glPopMatrix();

    glPushMatrix();
      if ( geometer->usaSim() )
        geometer->glGeometer.gotoLaserHeightZero();
      else
        geometer->glGeometer.gotoLaserHeight();
      glDrawArPosePoints( punArPoseGlobal, 0.8,0 );
    glPopMatrix();

  }

  glPushMatrix();
    if ( geometer->usaSim() )
      geometer->glGeometer.gotoLaserZero();
    else
      geometer->glGeometer.gotoLaser();

    if (dibujaPoint3DQuads)
      glDrawPoint3DQuads( pun3D );
    if (dibujaLines3DLoop)
      glDrawLines3DLoop( punArPose );
    if (dibujaLines3D)
      glDrawLines3D(geometer->Line3DVector);
    if (dibujaWalls3D)
      glDrawWalls3D(geometer->Line3DVector);
  glPopMatrix();

  glPushMatrix();
    if (glOpciones & GLEXT_M3D)
      glDrawLines3D(lin3D,0.0,0.0,0.0);
      //glDrawLines3D(lin3D,0.0,0.0,0.0,true);
      //glDrawLines3D(lin3D,1,1,0);
    glDrawLines3D(lin3DL,0,1,0);
    glDrawLines3D(lin3DG,1,0,1);
  glPopMatrix();
}

void GlExtern::ejesXYZ() {
  // Draw axes
  
  glBegin(GL_LINES);
    glColor3f(1, 0, 0);
    glVertex3f(0, 0, 0);
    glVertex3f(20000, 0, 0);

    glColor3f(0, 1, 0);
    glVertex3f(0, 0, 0);
    glVertex3f(0, 20000, 0);

    glColor3f(0, 0, 1);
    glVertex3f(0, 0, 0);
    glVertex3f(0, 0, 20000);
  glEnd();
  
}

void GlExtern::glVertex(Point3D p) {
  glVertex3f(p.x, p.y, p.z);
}

void glColor(int color = 0xFFFFFF){
  glColor4ub( ((color & 0xFF0000) >> 16 ),
	      ((color & 0xFF00) >> 8),
	       (color & 0xFF),
	     (~(color & 0xFF000000) >> 24 ) );
}

void GlExtern::glDrawLines3D(bool drawL){
  dibujaLines3D = drawL;
}

void GlExtern::glDrawLines3D(std::vector<Line3D> lines3D, float R, float G, float B, bool autoColor) {

  myColor[0]=0.0f; myColor[1]=0.0f; myColor[2]=0.0f;
  glBegin(GL_LINES);
    for (std::vector<Line3D>::iterator it = lines3D.begin(); it != lines3D.end(); it++) {
      if (autoColor) rotaColor();
        else glColor3f(R,G,B);
      glVertex( it->p1 ); glVertex( it->p2 );
    }
  glEnd();
  glPointSize(3);
  glBegin(GL_POINTS);
    for (std::vector<Line3D>::iterator it = lines3D.begin(); it != lines3D.end(); it++) {
      glColor3f(1.0f,1.0f,0.0f);
      glVertex( it->p1 );
      glColor3f(0.0f,1.0f,1.0f);
      glVertex( it->p2 );
    }
  glEnd();
  glPointSize(1);
}

void GlExtern::glDrawWalls3D(bool drawW) {
  dibujaWalls3D = drawW;
}

void GlExtern::glDrawWalls3D(std::vector<Line3D> lines3D, float alto) {

  glColor3f(0.7,0.7,0.7);
  glBegin(GL_QUADS);
    for (std::vector<Line3D>::iterator it = lines3D.begin(); it != lines3D.end(); it++) {    
      glVertex( it->p1 + Point3D(0, alto/2, 0) ); 
      glVertex( it->p1 + Point3D(0,-alto/2, 0) ); 
      glVertex( it->p2 + Point3D(0,-alto/2, 0) );
      glVertex( it->p2 + Point3D(0, alto/2, 0) );
    }      
  glEnd();
}

void GlExtern::glDrawPoint3DQuads(bool drawQ){
  dibujaPoint3DQuads = drawQ;
}

void GlExtern::glDrawPoint3DQuads(std::vector<Point3D> vp0){
  glColor3f(1,1,0);
  glBegin(GL_QUADS);
    for(std::vector<Point3D>::iterator it =vp0.begin(); it != vp0.end(); it++){
      glVertex( *it );
    }
  glEnd();
}

void GlExtern::glDrawPoints(std::vector<Point3D> vp0){
  glColor3f(0,0,0);
  glPointSize(3);
  glBegin(GL_POINTS);
    for(std::vector<Point3D>::iterator it =vp0.begin(); it != vp0.end(); it++){
      glVertex( *it );
    }
  glEnd();
  glPointSize(1);
}

void GlExtern::glDrawArPosePoints(bool drawArP){
  dibujaArPosePoints = drawArP;
}

void GlExtern::glDrawArPosePoints(std::vector<ArPose> points, float R, float G, float B){
  glColor3f(R,G,B);
  glPointSize(2);
  glBegin(GL_POINTS);
  for (std::vector<ArPose>::iterator it = points.begin(); it != points.end(); it++) {
    glVertex( pl2dapl3d( it->getX(), it->getY() ) );
  }
  glEnd();
  glPointSize(1);
}

void GlExtern::glDrawLines3DLoop(bool drawLLoop){
  dibujaLines3DLoop = drawLLoop;
}

void GlExtern::glDrawLines3DLoop(std::vector<ArPose> points0){
  glColor3f(0,0,1);
  glBegin(GL_LINE_LOOP);
  for (std::vector<ArPose>::iterator it = points0.begin(); it != points0.end(); it++) {
    glVertex( pl2dapl3d( it->getX(), it->getY() ) );
    
  }
  glEnd();
}

void GlExtern::glDrawPunto2D(std::vector<Point3D> points, float R, float G, float B){
  glColor3f(R,G,B);
  glPointSize(2);
  glBegin(GL_POINTS);
  for (std::vector<Point3D>::iterator it = points.begin(); it != points.end(); it++) {
    glVertex( *it );
  }
  glEnd();
  glPointSize(1);
}

void GlExtern::glAddPoint3D(Point3D p0){
  pun3D.push_back( p0 );
}

void GlExtern::glAddArPosePoints(std::vector<ArPose> arP0, std::vector<ArPose> arP1, std::vector<Point3D>  pun2D1){
  punArPose.clear(); punArPose = arP0;
  punArPoseGlobal.clear(); punArPoseGlobal = arP1;
  pun2D.clear(); pun2D = pun2D1;
}


void GlExtern::glAddMap3D(std::vector<Line3D> lines3, bool agregar){
  if (agregar){
    for(std::vector<Line3D>::iterator it =lines3.begin(); it != lines3.end(); it++){
	    lin3D.push_back( *it );
    }
  }
  else {
    lin3D.clear(); lin3D = lines3;
  }
}

void GlExtern::glAddLMap3D(std::vector<Line3D> lines3){
  lin3DL.clear(); lin3DL = lines3;
}

void GlExtern::glAddGMap3D(std::vector<Line3D> lines3){
  lin3DG.clear(); lin3DG = lines3;
}

Point3D GlExtern::pl2dapl3d(float px, float py){
  Point3D salida;

  salida.z = px;	//= px + 100; 
  salida.x = -py;	//= -(py + 50);
  salida.y = 0;		//= ALTURA_DEL_LASER;  

  return (salida);
}

void GlExtern::opciones(int opcion){
  dibujaLines3D = (bool)(opcion & GLEXT_L3D);
  dibujaLines3DLoop = (bool)(opcion & GLEXT_L3DLOOP);
  dibujaWalls3D = (bool)(opcion & GLEXT_W3D);
  dibujaPoint3DQuads = (bool)(opcion & GLEXT_P3DQ);
  dibujaArPosePoints = (bool)(opcion & GLEXT_P3D);
  glOpciones=opcion;
}

void GlExtern::eOpciones(int eOp){
  g410Opciones=eOp;
}

void GlExtern::texturas(){

  float tamanio = 1;
  float escala  = 10000;
  float theta, st, ct;

  glShadeModel (GL_FLAT);
  glEnable (GL_DEPTH_TEST);
  glDepthFunc (GL_LESS);

  glPolygonMode(GL_BACK,GL_LINE);

  if((glOpciones & GLEXT_TEXTURA) && (glOpciones & GLEXT_PLANO) ) {
    glEnable (GL_TEXTURE_2D);
    if(!glPiso) glPiso  = new GlTextura (confProg->getPiso().c_str());
    if(glPiso->ok) glPiso->bind (0);
  }

  if(glOpciones &  GLEXT_PLANO) {
    glColor3f(0.5f,0.5f,0.5f);
    glPushMatrix();
     glScalef(escala,escala,escala);
      glBegin (GL_QUADS);
      glTexCoord2f(-2.0, 2.0); glVertex3f(-tamanio, 0.0,  tamanio);
      glTexCoord2f(-2.0,-2.0); glVertex3f(-tamanio, 0.0, -tamanio);
      glTexCoord2f( 2.0,-2.0); glVertex3f( tamanio, 0.0, -tamanio);
      glTexCoord2f( 2.0, 2.0); glVertex3f( tamanio, 0.0,  tamanio);
     glEnd();
    glPopMatrix();
  }

  if((glOpciones & GLEXT_TEXTURA) && (glOpciones & GLEXT_CIELO) ) {
    glEnable (GL_TEXTURE_2D);
    if(!glCielo) glCielo  = new GlTextura (confProg->getCielo().c_str());
    if(glCielo->ok) glCielo->bind (0);
  }

  if(glOpciones &  GLEXT_CIELO) {
    glPushMatrix();
     glScalef(escala,escala,escala);
     //glScalef(100,100,100);
     glRotatef(180,0,0,1);
     glColor3f(0.5f, 0.825f, 1.0);
     glBegin(GL_TRIANGLE_FAN);
      glTexCoord2f(0.5, 0.5);
      glVertex3f(0.0, tamanio, 0.0);
      for (theta = 0.0; theta < (2.1 * M_PI); theta += M_PI / 8) {
	ct = cos(theta);
	st = sin(theta);
	glTexCoord2f(0.5 + 0.3 * ct, 0.5 + 0.3 * st);
	glVertex3f(ct * tamanio * 0.7071,
		   tamanio * 0.7071,
		   st * tamanio * 0.7071);
      }
     glEnd();

     glBegin(GL_TRIANGLE_STRIP);
      for (theta = 0.0; theta < (2.1 * M_PI); theta += M_PI / 8) {
	ct = cos(theta);
	st = sin(theta);
	glTexCoord2f(0.5 + 0.3 * ct, 0.5 + 0.3 * st);
	glVertex3f(ct * tamanio * 0.7071,
		   tamanio * 0.7071,
		   st * tamanio * 0.7071);
	glTexCoord2f(0.5 + 0.5 * ct, 0.5 + 0.5 * st);
	glVertex3f(ct * tamanio, 0,
		   st * tamanio);
      }
     glEnd();
    glPopMatrix();
  }

  glPolygonMode(GL_BACK,GL_FILL);
  glDisable (GL_TEXTURE_2D);
  glShadeModel (GL_SMOOTH);
  glEnable (GL_DEPTH_TEST);

}


void GlExtern::rotaColor() {
  if (myColor[0]==1.0f){
    myColor[0]=-0.25;
    if (myColor[1]==1.0f){
      myColor[1]=-0.25;
      if (myColor[2]==1.0f){
        myColor[2]=-0.25;
      }
      myColor[2]+=0.25;
    }
    myColor[1]+=0.25;
  }
  myColor[0]+=0.25;
  glColor3fv(myColor);
}

