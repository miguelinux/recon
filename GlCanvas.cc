#include "GlCanvas.h"

float whiteLight[] = { 1.0, 1.0, 1.0 };
float lightPos[2][4] = { 
	{ 0, 0, 0, 1 },
	{ -100, -300, -300, 1 }
      };

GlCanvas::GlCanvas(int w, int h) : Gtk::GLArea() {
  Width = w; Height = h;

  set_events(GDK_EXPOSURE_MASK|
             GDK_BUTTON_MOTION_MASK|
             GDK_POINTER_MOTION_HINT_MASK|
             GDK_BUTTON_PRESS_MASK|
             GDK_BUTTON_RELEASE_MASK);

  SetDefaultPosition();
  realized = false;
  bdibuja = true;
}

GlCanvas::~GlCanvas() { 
}

void GlCanvas::realize_impl() {
   std::cerr << "Realizing glCanvas" << std::endl;
   // We must call the real realize_impl so the object is marked realized
   Gtk::GLArea::realize_impl();
   realized = true;
   // We can initialize the coordinate system now
   Init();
}      

gint GlCanvas::motion_notify_event_impl(GdkEventMotion *event)
  {

   gdouble x,y;
   gfloat xChange,yChange;
   GdkModifierType state;

   // Calculate the relative motion of the cursor
   if (event->is_hint) {
      gint tx,ty;
      gdk_window_get_pointer(event->window, &tx, &ty, &state);
      x=gdouble(tx);
      y=gdouble(ty);
   } 
   else {
      x = event->x;
      y = event->y;
      state=GdkModifierType(event->state);
   }

   if (state&GDK_BUTTON1_MASK) { 

     xChange=-0.25*(GLfloat)(basex-x);
     yChange=-0.25*(GLfloat)(basey-y);
     basex=event->x;
     basey=event->y;
 
     // Transform curser motions into object rotations
     AngY+=cos(AngX/180.0*M_PI)*xChange;
     AngZ-=sin(AngX/180.0*M_PI)*xChange;
     AngX+=yChange;
 
     // Limit the values of rotation
     while (AngX<0)   AngX+=360;
     while (AngX>360) AngX-=360;
     while (AngY<0)   AngY+=360;
     while (AngY>360) AngY-=360;
     while (AngZ<0)   AngZ+=360;
     while (AngZ>360) AngZ-=360;

     // Signal the scrollbars which the new values
     actAngX(AngX);
     actAngY(AngY);
     actAngZ(AngZ);
	
     // redraw the object
     dibuja();

     return TRUE;
   }

   if (state&GDK_BUTTON3_MASK) {

     xChange=10.0*(GLfloat)(basex-x);
     yChange=10.0*(GLfloat)(basey-y);
     basex=event->x;
     basey=event->y;

     // Transform curser motions into object rotations
     TransX-=xChange;
     TransY+=yChange;
 
     // Signal the scrollbars which the new values
     actTranX(TransX);
     actTranY(TransY);

     // redraw the object
     dibuja();

     return TRUE;
   }

   if (state&GDK_BUTTON2_MASK) {

     yChange=50.0*(GLfloat)(basey-y);
     basex=event->x;
     basey=event->y;

     // Transform curser motions into object rotations
     TransZ+=yChange;
 
     // Signal the scrollbars which the new values
     actTranZ(TransZ);

     // redraw the object
     dibuja();

     return TRUE;
   }

   return TRUE;

  }

gint GlCanvas::button_press_event_impl(GdkEventButton *event) 
  {basex=event->x;
   basey=event->y;
   return TRUE;
  }
gint GlCanvas::button_release_event_impl(GdkEventButton *event) 
  {return TRUE;}

gint GlCanvas::configure_event_impl(GdkEventConfigure *event)
  {
   return TRUE;
  }

gint GlCanvas::expose_event_impl(GdkEventExpose *event)
  {
   // we are CPU intensive so we should wait for the last event
   if (event->count>0) return 0;
   dibuja();
   return TRUE;
  }

void GlCanvas::Init() {
  if (make_current()) {
	// GL Viewport and Perspective Transform inits    
	//glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClearColor(0.25f, 0.25f, 0.25f, 1.0f);
	//glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	//glClearColor(0.5f, 0.825f, 1, 1.0f);
  
	// Set the viewport.
	glViewport(0,0, Width,Height);

	// Reset transform
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	float Aspect = (float )Width/(float )Height;
	gluPerspective(30.0f, Aspect, 1.0f, 25000.0f);
	glMatrixMode(GL_MODELVIEW);	
	RecalcView();	
	std::cerr << "GlCanvas initialized" << std::endl;
  }
}


void GlCanvas::SetDefaultPosition() {
  AngX = 180; AngY = 0; AngZ = 0;
  TransX = 0; TransY = -520; TransZ = -2250;

  actAngX(AngX); actAngY(AngY); actAngZ(AngZ);

  actTranX(TransX); actTranY(TransY); actTranZ(TransZ);
}

void GlCanvas::setPosition(gfloat aX, gfloat aY, gfloat aZ,
			   gfloat tX, gfloat tY, gfloat tZ) {

     AngX=aX;   AngY=aY;   AngZ=aZ;
     TransX=tX; TransY=tY; TransZ=tZ;	 

     while (AngX<0)   AngX+=360;
     while (AngX>360) AngX-=360;
     while (AngY<0)   AngY+=360;
     while (AngY>360) AngY-=360;
     while (AngZ<0)   AngZ+=360;
     while (AngZ>360) AngZ-=360;

  actAngX(AngX); actAngY(AngY); actAngZ(AngZ);

  actTranX(TransX); actTranY(TransY); actTranZ(TransZ);
}

void GlCanvas::SetXAngle(float a) {
  AngX = a;
}

void GlCanvas::SetYAngle(float a) {
  AngY = a;
}

void GlCanvas::SetZAngle(float a) {
  AngZ = a;
}

void GlCanvas::SetXTrans(float s) {
  TransX = s;
}

void GlCanvas::SetYTrans(float s) {
  TransY = s;
}

void GlCanvas::SetZTrans(float s) {
  TransZ = s;
}

void GlCanvas::TransRel(float vx, float vy, float vz) {
  TransX += vx;
  TransY += vy;
  TransZ += vz;
}

void GlCanvas::RotRel(float ax, float ay, float az) {
  AngX += ax;
  AngY += ay;
  AngZ += az;

  // Limit the values of rotation
  while (AngX<0)   AngX+=360;
  while (AngX>360) AngX-=360;
  while (AngY<0)   AngY+=360;
  while (AngY>360) AngY-=360;
  while (AngZ<0)   AngZ+=360;
  while (AngZ>360) AngZ-=360;

}

void GlCanvas::dibExt(bool bdib){
  bdibuja=bdib;
}

void GlCanvas::RecalcView() {
  if (make_current()) {
    // Enable light 0
	glLightfv(GL_LIGHT0, GL_DIFFUSE, whiteLight);
	glLightfv(GL_LIGHT0, GL_POSITION, lightPos[0]);
	glEnable(GL_LIGHT0);
	
	// Enable light 1
	glLightfv(GL_LIGHT1, GL_DIFFUSE, whiteLight);
	glLightfv(GL_LIGHT1, GL_POSITION, lightPos[1]);
	glEnable(GL_LIGHT1);
	
    // Load identity matrix.
	glLoadIdentity();
	
	// Local transformations
	glTranslatef(TransX, TransY, TransZ);
	glRotatef(AngX, 1, 0, 0);
	glRotatef(AngY, 0, 1, 0);
        glRotatef(AngZ, 0, 0, 1);
  }
}

void GlCanvas::save_as_ppm(const char *filename){
  FILE *file = fopen(filename, "wb");
  unsigned char *image;

  image = new unsigned char[ Width * Height *  3];

  /* OpenGL's default 4 byte pack alignment would leave extra bytes at the
     end of each image row so that each full row contained a number of bytes
     divisible by 4.  Ie, an RGB row with 3 pixels and 8-bit componets would
     be laid out like "RGBRGBRGBxxx" where the last three "xxx" bytes exist
     just to pad the row out to 12 bytes (12 is divisible by 4). To make sure
     the rows are packed as tight as possible (no row padding), set the pack
     alignment to 1. */
  glPixelStorei(GL_PACK_ALIGNMENT, 1);

  glReadPixels(0, 0, Width, Height, GL_RGB, GL_UNSIGNED_BYTE, image);

  // write PGM header
  fprintf( file, "P6\n#Imagen de OpenGL\n%d %d\n255\n", Width, Height );

  /* TODO: Se necesita corregir que no salga volteada verticalmente la imagen */
  fwrite( image, sizeof(unsigned char), Width * Height * 3, file );

  delete image;
  fclose( file );
}

void GlCanvas::dibuja() {
  RecalcView();
  if (make_current()) {

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    if (bdibuja) glExt->dibuja();
  }
  swap_buffers();
}

