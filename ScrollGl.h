#ifndef SCROLLGL_H
# define SCROLLGL_H

# include <gtk--/box.h>
# include <gtk--/scale.h>
# include <gtk--/adjustment.h>

# include <geovis/smart.h>

# include "GlCanvas.h"

class ScrollGl : public Gtk::HBox {

   smart<Gtk::VScale> XRot, XTrans;
   Gtk::Adjustment *XRotAdj, *XTransAdj;

   smart<Gtk::VScale> YRot, YTrans;
   Gtk::Adjustment *YRotAdj, *YTransAdj;

   smart<Gtk::VScale> ZRot, ZTrans;
   Gtk::Adjustment *ZRotAdj, *ZTransAdj;
   
   GlCanvas *myGlCanvas;

   void updateXRot(); void updateXTrans();
   void updateYRot(); void updateYTrans();
   void updateZRot(); void updateZTrans();

   void constructor();

 public:
   
   ScrollGl();
   ScrollGl(GlCanvas *myGl);
   ~ScrollGl();

   void reset3D();
   void setGl(GlCanvas *myGl);
};

#endif

