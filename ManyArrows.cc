#include "ManyArrows.h"

extern Geometer *geometer; // External instance of the geometer

/* Create an Arrow widget with the specified parameters
 * and pack it into a button */
ArrowButton::ArrowButton(GtkArrowType arrow_type,GtkShadowType shadow_type)
  : Gtk::Button()
{
  Gtk::Arrow* arrow = manage (new Gtk::Arrow (arrow_type, shadow_type));
  add (*arrow);
}
  
ArrowButton::~ArrowButton() {};

/********************************************************************/

ManyArrows::ManyArrows() : motionTable(9,3) {

  ArrowButton *button;
  Gtk::Table   *table;
  Gtk::Frame *frame;
  Gtk::Button *DPPTUCenterBut, *motionCenBut;
  Gtk::ToggleButton *DPPTUConnectBut;

  /* Create a Frame */
  frame = manage( new Gtk::Frame() );
  frame->set_label( "Pan-Tilt" );
  frame->set_label_align( 0.5, 0.5);
 // frame->set_shadow_type(GTK_SHADOW_ETCHED_OUT);

  /* Create a box to hold the arrows/buttons */
  table=manage (new Gtk::Table (6,3,true));
  //table->set_border_width (2);

  /* Pack and show all our widgets */
  DPPTUConnectBut = manage (new Gtk::ToggleButton("Connect"));
  table->attach (*DPPTUConnectBut , 0, 3, 0, 1);
  DPPTUConnectBut->clicked.connect( slot(this, &ManyArrows::dpptu_connect_toggle) );

  button = manage (new ArrowButton (GTK_ARROW_UP, GTK_SHADOW_ETCHED_IN));
  table->attach (*button, 1, 2, 1, 2);
  button->clicked.connect( slot(this, &ManyArrows::dpptu_up) );

  button = manage (new ArrowButton (GTK_ARROW_LEFT, GTK_SHADOW_ETCHED_IN));
  table->attach (*button, 0, 1, 2, 3);
  button->clicked.connect( slot(this, &ManyArrows::dpptu_left) );

  DPPTUCenterBut= manage (new Gtk::Button());
  table->attach (*DPPTUCenterBut, 1, 2, 2, 3);
  DPPTUCenterBut->clicked.connect( slot(this, &ManyArrows::dpptu_center) );

  button = manage (new ArrowButton (GTK_ARROW_RIGHT, GTK_SHADOW_ETCHED_IN));
  table->attach (*button, 2, 3, 2, 3);
  button->clicked.connect( slot(this, &ManyArrows::dpptu_right) );

  button = manage (new ArrowButton (GTK_ARROW_DOWN, GTK_SHADOW_ETCHED_IN));
  table->attach (*button, 1, 2, 3, 4);
  button->clicked.connect( slot(this, &ManyArrows::dpptu_down) );

  lblPan.set("Pan = 0.0");
  table->attach (lblPan, 0, 3, 4, 5);

  lblTilt.set("Tilt = 0.0");
  table->attach (lblTilt, 0, 3, 5, 6);

  //table->set_row_spacings(5);
  //table->set_col_spacings(5);
 
  /******************************************************************/

  /* Pack and show all our widgets */

  button = manage (new ArrowButton (GTK_ARROW_UP, GTK_SHADOW_ETCHED_IN));
  motionTable.attach (*button, 1, 2, 0, 1);
  button->clicked.connect( slot(this, &ManyArrows::motion_forward) );

  button = manage (new ArrowButton (GTK_ARROW_LEFT, GTK_SHADOW_ETCHED_IN));
  motionTable.attach (*button, 0, 1, 1, 2);
  button->clicked.connect( slot(this, &ManyArrows::motion_left) );

  motionCenBut= manage (new Gtk::Button());
  motionTable.attach (*motionCenBut, 1, 2, 1, 2);
  motionCenBut->clicked.connect( slot(this, &ManyArrows::motion_center) );

  button = manage (new ArrowButton (GTK_ARROW_RIGHT, GTK_SHADOW_ETCHED_IN));
  motionTable.attach (*button, 2, 3, 1, 2);
  button->clicked.connect( slot(this, &ManyArrows::motion_right) );

  button = manage (new ArrowButton (GTK_ARROW_DOWN, GTK_SHADOW_ETCHED_IN));
  motionTable.attach (*button, 1, 2, 2, 3);
  button->clicked.connect( slot(this, &ManyArrows::motion_backward) );

  motionTable.attach (motionContinuous, 0, 3, 3, 4);
  motionContinuous.add_label("Continuo");

  motionTable.attach (motionFollow, 0, 3, 4, 5);
  motionFollow.add_label("Seguir OpenGL");

  //motionTable.set_row_spacings(5);
  //motionTable.set_col_spacings(5);

  /******************************************************************/

  frame->add(*table);

  pack_start(*frame,false,false);

  frame->show();

  show ();

}

ManyArrows::~ManyArrows(){
	
}

// ************************************ DPPTU ************************************ //
void ManyArrows::dpptu_connect_toggle() {
  if (geometer == 0) { std::cerr << "Open connection to the robot first" << std::endl; return; }
  if (geometer->isDPPTUConnected()) {
    geometer->disconnect_dpptu();
  } else if (!geometer->connect_dpptu()) {
    std::cerr << "Could not connect to the DPPTU" << std::endl;
  }
}

void ManyArrows::dpptu_right() {
  if (geometer == 0) { std::cerr << "Open connection to the robot first" << std::endl; return; }
  geometer->glGeometer.panRel(100*DPPTU_DEG_CONSTANT);
  geometer->bodyeye.pan(geometer->glGeometer.getPan());
  if (!geometer->isDPPTUConnected()) {
    std::cerr << "Connect DPPTU first" << std::endl;
    return;
  }
  geometer->dpptu->panRel(-100);
  //pan2=3.14159285*(geometer->dpptu->getPanInDegrees())/180;
  //geometer->glGeometer.panRel(geometer->dpptu->getPanInDegrees());
  //sprintf(strVal,"Pan = %d, %f",geometer->dpptu->getPan(),geometer->dpptu->getPanInDegrees());
  //lblPan.set(strVal);
}

void ManyArrows::dpptu_left() {
  if (geometer == 0) { std::cerr << "Open connection to the robot first" << std::endl; return; }
  geometer->glGeometer.panRel(-100*DPPTU_DEG_CONSTANT);
  geometer->bodyeye.pan(geometer->glGeometer.getPan());
  if (!geometer->isDPPTUConnected()) {
    std::cerr << "Connect DPPTU first" << std::endl;
    return;
  }
  geometer->dpptu->panRel(100);
  //pan2=3.14159285*(geometer->dpptu->getPanInDegrees())/180;
  //geometer->glGeometer.panRel(geometer->dpptu->getPanInDegrees());
  //sprintf(strVal,"Pan = %d, %f",geometer->dpptu->getPan(),geometer->dpptu->getPanInDegrees());
  //lblPan.set(strVal);
}

void ManyArrows::dpptu_up() {
  if (geometer == 0) { std::cerr << "Open connection to the robot first" << std::endl; return; }
  geometer->glGeometer.tiltRel(-100*DPPTU_DEG_CONSTANT);
  geometer->bodyeye.tilt(geometer->glGeometer.getTilt());
  if (!geometer->isDPPTUConnected()) {
    std::cerr << "Connect DPPTU first" << std::endl;
    return;
  }
  geometer->dpptu->tiltRel(100);
  //tilt2=3.14159285*(geometer->dpptu->getTiltInDegrees())/180;
  //geometer->glGeometer.tiltRel(geometer->dpptu->getTiltInDegrees());
  //sprintf(strVal,"Tilt = %d, %f",geometer->dpptu->getTilt(),geometer->dpptu->getTiltInDegrees());
  //lblTilt.set(strVal);
}

void ManyArrows::dpptu_down() {
  if (geometer == 0) { std::cerr << "Open connection to the robot first" << std::endl; return; }
  geometer->glGeometer.tiltRel(100*DPPTU_DEG_CONSTANT);
  geometer->bodyeye.tilt(geometer->glGeometer.getTilt());
  if (!geometer->isDPPTUConnected()) {
    std::cerr << "Connect DPPTU first" << std::endl;
    return;
  }
  geometer->dpptu->tiltRel(-100);
  //tilt2=3.14159285*(geometer->dpptu->getTiltInDegrees())/180;
  //geometer->glGeometer.tiltRel(geometer->dpptu->getTiltInDegrees());
  //sprintf(strVal,"Tilt = %d, %f",geometer->dpptu->getTilt(),geometer->dpptu->getTiltInDegrees());
  //lblTilt.set(strVal);
}

void ManyArrows::dpptu_center() {
  if (geometer == 0) { std::cerr << "Open connection to the robot first" << std::endl; return; }
  geometer->glGeometer.panTilt(0,0);
  if (!geometer->isDPPTUConnected()) {
    std::cerr << "Connect DPPTU first" << std::endl;
    return;
  }
  geometer->dpptu->tilt(0);
  geometer->dpptu->pan(0);
  tilt2=0;
  pan2=0;
}

// ************************************ MOTION ************************************ //

void ManyArrows::motion_center() {
	if (geometer == 0 || !geometer->isRobotConnected()) {
	  std::cerr << "ERROR! Open connection to the robot first" << std::endl;
	  return;
	}
	akey.keyval=GDK_Escape;
	geometer->keyPressed(&akey);
}

void ManyArrows::motion_forward() {
	if (geometer == 0 || !geometer->isRobotConnected()) {
	  std::cerr << "ERROR! Open connection to the robot first" << std::endl;
	  return;
	}
	akey.keyval=GDK_Up;
	geometer->keyPressed(&akey, motionContinuous.get_active());

}

void ManyArrows::motion_backward() {
	if (geometer == 0 || !geometer->isRobotConnected()) {
	  std::cerr << "ERROR! Open connection to the robot first" << std::endl;
	  return;
	}	
	akey.keyval=GDK_Down;
	geometer->keyPressed(&akey, motionContinuous.get_active());
}

void ManyArrows::motion_right() {
	if (geometer == 0 || !geometer->isRobotConnected()) {
	  std::cerr << "ERROR! Open connection to the robot first" << std::endl;
	  return;
	}	
	akey.keyval=GDK_Right;
	geometer->keyPressed(&akey);
}

void ManyArrows::motion_left() {
	if (geometer == 0 || !geometer->isRobotConnected()) {
	  std::cerr << "ERROR! Open connection to the robot first" << std::endl;
	  return;
	}	
	akey.keyval=GDK_Left;
	geometer->keyPressed(&akey);
}

