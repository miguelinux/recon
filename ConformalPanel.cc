#include "ConformalPanel.h"

extern GlExtern *glExt;

ConformalPanel::ConformalPanel() {
	
  opciones=0;

  capturando.set_label("Capturando");
  capturando.set_label_align(0.5,0.5);
  numPuntos.set("No.de puntos\ncapturados : 0");
  eSolida.add_label("Dibujar Solido");
  verLineas.add_label("Ver Lineas");
  verPuntos.add_label("Ver Puntos");
  verEsferas.add_label("Ver Esferas");
  verCirculos.add_label("Ver Circulos");
  verPlanos.add_label("Ver Planos");

  verLineas.clicked.connect( SigC::bind<gint>(SigC::slot(this, &ConformalPanel::verConformal),G410_LINEA));
  verPuntos.clicked.connect( SigC::bind<gint>(SigC::slot(this, &ConformalPanel::verConformal),G410_PUNTO));
  verEsferas.clicked.connect( SigC::bind<gint>(SigC::slot(this, &ConformalPanel::verConformal),G410_ESFERA));
  verCirculos.clicked.connect( SigC::bind<gint>(SigC::slot(this, &ConformalPanel::verConformal),G410_CIRCULO));
  verPlanos.clicked.connect( SigC::bind<gint>(SigC::slot(this, &ConformalPanel::verConformal),G410_PLANO));

  capturando.add(entidad);
  pack_start(capturando);
  pack_start(numPuntos);
  pack_start(eSolida);
  pack_start(separador);
  pack_start(verPuntos);
  pack_start(verLineas);
  pack_start(verCirculos);
  pack_start(verEsferas);
  pack_start(verPlanos);

  show();
};

ConformalPanel::~ConformalPanel(){
};

void ConformalPanel::puntosCapturados(int nPunt){
  gchar strVal[31];
  sprintf(strVal,"No.de puntos\ncapturados : %d",nPunt);
  numPuntos.set(strVal);
}

void ConformalPanel::entidadCapturada(std::string strEnt){
  entidad.set(strEnt);
}

void ConformalPanel::verConformal(int opVal){
  int value;
  value = ~opciones & opVal;
  opciones = ~(~opciones | opVal);
  opciones |= value;
  glExt->eOpciones(opciones);
}

