#include "Ventanap.h"

// Variables globales
Geometer *geometer = 0;
GlExtern *glExt = 0;

ConfigProg *confProg;

int main(int argc, char **argv) {  

   confProg = new class ConfigProg("recon.conf");

   geometer = new class Geometer(confProg->usaSimulador());

   geometer->connect_robot();

   Gtk::Main principal(&argc, &argv);

   Ventanap *ventanaPrincipal = new class Ventanap();

   principal.run();

   delete ventanaPrincipal;

   if (glExt) delete glExt;

   delete confProg;
   delete geometer;

   return 0;
}

