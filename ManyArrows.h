#ifndef MANYARROWS_H
# define MANYARROWS_H

#include <gtk--/box.h>
#include <gtk--/arrow.h>
#include <gtk--/table.h>
#include <gtk--/frame.h>
#include <gtk--/label.h>
#include <gtk--/button.h>
#include <gtk--/checkbutton.h>
#include <gtk--/togglebutton.h>

# include <geovis/geometer.h>

class ArrowButton : public Gtk::Button
{
public:
   ArrowButton(GtkArrowType,GtkShadowType);
   ~ArrowButton();
};

/*************************************************/

class ManyArrows : public Gtk::VBox {
	
 GdkEventKey akey;

 public:
   
  double tilt2;
  double pan2;

  ManyArrows();
  ~ManyArrows();

  void dpptu_connect_toggle();
  void dpptu_right();
  void dpptu_left();
  void dpptu_up();
  void dpptu_down();
  void dpptu_center();

  Gtk::Label lblPan, lblTilt;
  gchar strVal[16];

  Gtk::Table motionTable;
    Gtk::CheckButton motionContinuous;
    Gtk::CheckButton motionFollow;

  void motion_center();
  void motion_forward();
  void motion_backward();
  void motion_right();
  void motion_left();

};

#endif

