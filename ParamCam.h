#ifndef PARAMCAM_H
# define PARAMCAM_H

# include <gtk--/label.h>
# include <gtk--/adjustment.h>
# include <gtk--/spinbutton.h>
# include <gtk--/table.h>

# include <geovis/geometer.h>
# include <geovis/smart.h>

class ParamCam : public Gtk::Table {

   smart<Gtk::Adjustment> brightnessAdj, contrastAdj, gammaAdj, gainAdj, expAdj;
   Gtk::Label gammaLabel, gainLabel, expLabel, brightnessLabel, contrastLabel;
   smart<Gtk::SpinButton> gammaSpin, gainSpin, expSpin, brightnessSpin, contrastSpin;

   smart<Gtk::Adjustment> threshadj,   ndispadj,   wsizeadj,   offxadj;
   Gtk::Label threshlabel, ndisplabel, wsizelabel, offxlabel;
   smart<Gtk::SpinButton> threshspin,  ndispspin,  wsizespin,  offxspin;
   
   void ApplyValues();
   void UpdateBrightness();
   void UpdateContrast();
   void UpdateGamma();
   void UpdateGain();
   void UpdateExposure();

 public:
   
   ParamCam();
   ~ParamCam();

};

#endif

