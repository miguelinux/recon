#include "ParamCam.h"

extern Geometer *geometer; // External instance of the geometer

ParamCam::ParamCam() : Gtk::Table(9,2,true) {

  brightnessAdj = new Gtk::Adjustment(100, 0, 100);
  brightnessLabel.set_text("Brgt");
  brightnessSpin = new Gtk::SpinButton( *brightnessAdj, 1, 0 );
  
  contrastAdj = new Gtk::Adjustment(100, 0, 100);
  contrastLabel.set_text("Cntr");
  contrastSpin = new Gtk::SpinButton( *contrastAdj, 1, 0 );
  
  gammaAdj = new Gtk::Adjustment(0.5, -5, 5, 0.1);
  gammaLabel.set_text("Gamma");
  gammaSpin = new Gtk::SpinButton(*gammaAdj, 0.5, 2);
  
  gainAdj = new Gtk::Adjustment(0, -1, 100);
  gainLabel.set_text("Gain");
  gainSpin = new Gtk::SpinButton(*gainAdj, 1, 0);
  
  expAdj = new Gtk::Adjustment(100, -1, 100);
  expLabel.set_text("Exp");
  expSpin = new Gtk::SpinButton(*expAdj, 1, 0);
  
  // Parameters for camera calibration
  threshadj = new Gtk::Adjustment(10, 1, 20);
  threshlabel.set_text("Thresh");
  threshspin = new Gtk::SpinButton(*threshadj, 1, 0);

  ndispadj = new Gtk::Adjustment(16, 1, 120);
  ndisplabel.set_text("NDisp");
  ndispspin = new Gtk::SpinButton(*ndispadj, 1, 0);
  
  wsizeadj = new Gtk::Adjustment(11, 1, 120);
  wsizelabel.set_text("WSize");
  wsizespin = new Gtk::SpinButton(*wsizeadj, 1, 0);
  
  offxadj = new Gtk::Adjustment(0, -100, 100);
  offxlabel.set_text("XOffs");
  offxspin = new Gtk::SpinButton(*offxadj, 1, 0);

/*********************************************************/

  set_row_spacings(5);
  set_col_spacings(10);
     
  attach( brightnessLabel, 0,1, 0,1, GTK_SHRINK, GTK_SHRINK, 0, 0 );
  attach( *brightnessSpin, 1,2, 0,1, GTK_SHRINK, GTK_SHRINK, 0, 0 );
    	
  attach( contrastLabel, 0,1, 1,2, GTK_SHRINK, GTK_SHRINK, 0, 0 );
  attach( *contrastSpin, 1,2, 1,2, GTK_SHRINK, GTK_SHRINK, 0, 0 );
    	
  attach( gammaLabel, 0,1, 2,3, GTK_SHRINK, GTK_SHRINK, 0, 0 );
  attach( *gammaSpin, 1,2, 2,3, GTK_SHRINK, GTK_SHRINK, 0, 0 );
    	
  attach( gainLabel, 0,1, 3,4, GTK_SHRINK, GTK_SHRINK, 0, 0 );
  attach( *gainSpin, 1,2, 3,4, GTK_SHRINK, GTK_SHRINK, 0, 0 );
    	
  attach( expLabel, 0,1, 4,5, GTK_SHRINK, GTK_SHRINK, 0, 0 );
  attach( *expSpin, 1,2, 4,5, GTK_SHRINK, GTK_SHRINK, 0, 0 );
    	
  // Disparity params
  attach( threshlabel, 0,1, 5,6, GTK_SHRINK, GTK_SHRINK, 0, 0 );
  attach( *threshspin, 1,2, 5,6, GTK_SHRINK, GTK_SHRINK, 0, 0 );
    	
  attach( ndisplabel, 0,1, 6,7, GTK_SHRINK, GTK_SHRINK, 0, 0 );
  attach( *ndispspin, 1,2, 6,7, GTK_SHRINK, GTK_SHRINK, 0, 0 );
    	
  attach( wsizelabel, 0,1, 7,8, GTK_SHRINK, GTK_SHRINK, 0, 0 );
  attach( *wsizespin, 1,2, 7,8, GTK_SHRINK, GTK_SHRINK, 0, 0 );
    	
  attach( offxlabel, 0,1, 8,9, GTK_SHRINK, GTK_SHRINK, 0, 0 );
  attach( *offxspin, 1,2, 8,9, GTK_SHRINK, GTK_SHRINK, 0, 0 );

/*********************************************************/

  brightnessAdj->value_changed.connect( slot(this, &ParamCam::UpdateBrightness) );
  contrastAdj->value_changed.connect( slot(this, &ParamCam::UpdateContrast) );
  expAdj->value_changed.connect( slot(this, &ParamCam::UpdateExposure) );
  gammaAdj->value_changed.connect( slot(this, &ParamCam::UpdateGamma) );
  gainAdj->value_changed.connect( slot(this, &ParamCam::UpdateGain) );
  
  // Disparity Parameters
  threshadj->value_changed.connect( slot(this, &ParamCam::ApplyValues) );
  ndispadj->value_changed.connect( slot(this, &ParamCam::ApplyValues) );
  wsizeadj->value_changed.connect( slot(this, &ParamCam::ApplyValues) );
  offxadj->value_changed.connect( slot(this, &ParamCam::ApplyValues) );

}

ParamCam::~ParamCam(){
	
   brightnessAdj=0; contrastAdj=0; gammaAdj=0; gainAdj=0; expAdj=0;
   gammaSpin=0; gainSpin=0; expSpin=0; brightnessSpin=0; contrastSpin=0;

   threshadj=0; ndispadj=0; wsizeadj=0; offxadj=0;
   threshspin=0; ndispspin=0; wsizespin=0; offxspin=0;
   
}

void ParamCam::ApplyValues() {
  if (geometer == 0) {
    std::cerr << "Open connection to the robot first" << std::endl;
    return;
  }
  
  if (!geometer->isStereoConnected()) {
    std::cout << "Open camera first" << std::endl;
    return;
  }
  
  std::cerr << "***** Setting new 3D params *****" << std::endl;
  std::cerr << "Threshold: " << threshspin->get_value_as_int() << std::endl;
  std::cerr << "NDisp: " << ndispspin->get_value_as_int() << std::endl;
  std::cerr << "WSize: " << wsizespin->get_value_as_int() << std::endl;
  std::cerr << "Offs X: " << offxspin->get_value_as_int() << std::endl;
  
  geometer->stereocam->SetThreshold( threshspin->get_value_as_int() );
  geometer->stereocam->SetNDisp( ndispspin->get_value_as_int() );
  geometer->stereocam->SetWSize( wsizespin->get_value_as_int() );
  geometer->stereocam->SetXOffset( offxspin->get_value_as_int() );
}
  
void ParamCam::UpdateBrightness() {
  if (geometer == 0) {
    std::cerr << "Open connection to the robot first" << std::endl;
    return;
  }
  
  if (!geometer->isStereoConnected()) {
    //string msg("Cannot change brightness, open the camera first");
    //text.set_text(msg);
    return;
  };
  geometer->stereocam->videoObject->brightness = (int )brightnessAdj->get_value();
  geometer->stereocam->UpdateDigParams();
}

void ParamCam::UpdateContrast() {
  if (geometer == 0) {
    std::cerr << "Open connection to the robot first" << std::endl;
    return;
  }
  
  if (!geometer->isStereoConnected()) {
    //string msg("Cannot change contrast, open the camera first");
    //text.set_text(msg);
    return;
  };
  geometer->stereocam->videoObject->contrast = (int )contrastAdj->get_value();
  geometer->stereocam->UpdateDigParams();
}

void ParamCam::UpdateGamma() {
  if (geometer == 0) {
    std::cerr << "Open connection to the robot first" << std::endl;
    return;
  }
  
  if (!geometer->isStereoConnected()) {
    //string msg("Cannot change contrast, open the camera first");
    //text.set_text(msg);
    return;
  };
  geometer->stereocam->videoObject->GetIP()->gamma = gammaAdj->get_value();
  geometer->stereocam->UpdateDigParams();
}

void ParamCam::UpdateGain() {
  if (geometer == 0) {
    std::cerr << "Open connection to the robot first" << std::endl;
    return;
  }
  
  if (!geometer->isStereoConnected()) {
    //string msg("Cannot change contrast, open the camera first");
    //text.set_text(msg);
    return;
  };
  geometer->stereocam->videoObject->gain = (int )gainAdj->get_value();  
  geometer->stereocam->videoObject->SetDigitization();
}

void ParamCam::UpdateExposure() {
  if (geometer == 0) {
    std::cerr << "Open connection to the robot first" << std::endl;
    return;
  }
  
  if (!geometer->isStereoConnected()) {
    //string msg("Cannot change contrast, open the camera first");
    //text.set_text(msg);
    return;
  };
  geometer->stereocam->videoObject->exposure = (int )expAdj->get_value();
  geometer->stereocam->UpdateDigParams();
}

