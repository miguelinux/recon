#ifndef GLCANVAS_H
#define GLCANVAS_H

#include <gtkgl--/gdkgl.h>
#include <gtkgl--/glarea.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <math.h>
#include <stdio.h>
#include <iostream>

#include "GlExtern.h"

// Instancias externas de las variables globales
extern GlExtern *glExt;

class GlCanvas : public Gtk::GLArea {	
   private:
     int Width, Height;
     gfloat AngX, AngY, AngZ;
     gfloat TransX, TransY, TransZ;	 
     bool realized; 
     bool bdibuja; // boolean de dibuja en glExtern

     gdouble basex,basey;     

     // take over some impl methods
     virtual void realize_impl();
     virtual gint motion_notify_event_impl(GdkEventMotion*); 
     virtual gint button_press_event_impl(GdkEventButton*); 
     virtual gint button_release_event_impl(GdkEventButton*); 
     virtual gint expose_event_impl(GdkEventExpose* expose);
     virtual gint configure_event_impl(GdkEventConfigure *event);
     
     void Init();
     
   public:   
     

	GlCanvas(int w, int h);  // Width and Height of the viewport.
	~GlCanvas();

	void SetDefaultPosition();
	void setPosition(gfloat aX, gfloat aY, gfloat aZ, gfloat tX, gfloat tY, gfloat tZ);

	void TransRel(float, float, float);	 
	void RotRel(float, float, float);

	void SetXAngle(float);
	void SetYAngle(float);
	void SetZAngle(float);
	 	 
	void SetXTrans(float);
	void SetYTrans(float);
	void SetZTrans(float);
	 
	// Habilita la bandera para dibujar con glExtern
	void dibExt(bool bdib = true);

	// Recalculates the 3D view transform    
	void RecalcView(); 

	// Guarda la imagen como ppm
	void save_as_ppm(const char *filename);

	// Funcion en Principal para dibujar en el glExtern
	void dibuja();

	// signals to update scrollbars 
	SigC::Signal1<void,gfloat>actAngX;
	SigC::Signal1<void,gfloat>actAngY;
	SigC::Signal1<void,gfloat>actAngZ;

	SigC::Signal1<void,gfloat>actTranX;
	SigC::Signal1<void,gfloat>actTranY;
	SigC::Signal1<void,gfloat>actTranZ;

};

#endif

