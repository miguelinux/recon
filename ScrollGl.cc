#include "ScrollGl.h"

ScrollGl::ScrollGl() {
  constructor();
}

ScrollGl::ScrollGl(GlCanvas *myGl){
  myGlCanvas=myGl;
  constructor();
}

ScrollGl::~ScrollGl(){
  XRot = 0; XTrans = 0; delete XRotAdj; delete XTransAdj;

  YRot = 0; YTrans = 0; delete YRotAdj; delete YTransAdj;

  ZRot = 0; ZTrans = 0; delete ZRotAdj; delete ZTransAdj;
}

void ScrollGl::constructor(){

  XRotAdj = new Gtk::Adjustment(180, 0, 360);
  XRot = new Gtk::VScale(*XRotAdj);
 
  YRotAdj = new Gtk::Adjustment(0, 0, 360);
  YRot = new Gtk::VScale(*YRotAdj); 

  ZRotAdj = new Gtk::Adjustment(0, 0, 360);
  ZRot = new Gtk::VScale(*ZRotAdj);
 
  // *************************
  
  XTransAdj = new Gtk::Adjustment(0, -10000, 10000);
  XTrans = new Gtk::VScale(*XTransAdj);
  
  YTransAdj = new Gtk::Adjustment(-520, -10000, 10000);
  YTrans = new Gtk::VScale(*YTransAdj);
  
  ZTransAdj = new Gtk::Adjustment(-2250, -30000, 30000);
  ZTrans = new Gtk::VScale(*ZTransAdj);
  
  // *****************************************************************
  
  XRotAdj->value_changed.connect( SigC::slot(this, &ScrollGl::updateXRot) );
  YRotAdj->value_changed.connect( SigC::slot(this, &ScrollGl::updateYRot) );
  ZRotAdj->value_changed.connect( SigC::slot(this, &ScrollGl::updateZRot) );
  
  XTransAdj->value_changed.connect( SigC::slot(this, &ScrollGl::updateXTrans) );
  YTransAdj->value_changed.connect( SigC::slot(this, &ScrollGl::updateYTrans) );
  ZTransAdj->value_changed.connect( SigC::slot(this, &ScrollGl::updateZTrans) );
  
  // Connect the OpenGL object back to the scrollbars 
  myGlCanvas->actAngX.connect(SigC::slot(XRotAdj,&Gtk::Adjustment::set_value));
  myGlCanvas->actAngY.connect(SigC::slot(YRotAdj,&Gtk::Adjustment::set_value));
  myGlCanvas->actAngZ.connect(SigC::slot(ZRotAdj,&Gtk::Adjustment::set_value));

  myGlCanvas->actTranX.connect(SigC::slot(XTransAdj,&Gtk::Adjustment::set_value));
  myGlCanvas->actTranY.connect(SigC::slot(YTransAdj,&Gtk::Adjustment::set_value));
  myGlCanvas->actTranZ.connect(SigC::slot(ZTransAdj,&Gtk::Adjustment::set_value));

  // *****************************************************************

  pack_start( *XTrans );
  pack_start( *YTrans );
  pack_start( *ZTrans );
  pack_start( *XRot );
  pack_start( *YRot );
  pack_start( *ZRot );      

  show();
}

void ScrollGl::updateXRot() {
  myGlCanvas->SetXAngle( XRotAdj->get_value() );
  myGlCanvas->dibuja();
}

void ScrollGl::updateYRot() {
  myGlCanvas->SetYAngle( YRotAdj->get_value() );
  myGlCanvas->dibuja();
}

void ScrollGl::updateZRot() {
  myGlCanvas->SetZAngle( ZRotAdj->get_value() );
  myGlCanvas->dibuja();
}

void ScrollGl::updateXTrans() {
  myGlCanvas->SetXTrans( XTransAdj->get_value() );
  myGlCanvas->dibuja();
}
 
void ScrollGl::updateYTrans() {
  myGlCanvas->SetYTrans( YTransAdj->get_value() );
  myGlCanvas->dibuja();
}

void ScrollGl::updateZTrans() {
  myGlCanvas->SetZTrans( ZTransAdj->get_value() );
  myGlCanvas->dibuja();
}

void ScrollGl::reset3D() {
  myGlCanvas->SetDefaultPosition();
  //glCanXZ->setPosition(180,270,0,0,0,-10000);
  //glCanYZ->setPosition(180,0,0,0,0,-10000);

  // Modify all the sliders and stuff
  /*
  XRotAdj->set_value(180); 
  YRotAdj->set_value(0);
  ZRotAdj->set_value(0);
  
  XTransAdj->set_value(0);
  YTransAdj->set_value(0);
  ZTransAdj->set_value(-10000);
  */
}

void ScrollGl::setGl(GlCanvas *myGl){
  myGlCanvas=myGl;
}

