#ifndef CONFORMALPANEL_H
# define CONFORMALPANEL_H

# include <gtk--/box.h>
# include <gtk--/frame.h>
# include <gtk--/label.h>
# include <gtk--/separator.h>
# include <gtk--/checkbutton.h>

# include <stdio.h>
# include <string>

# include "GlExtern.h"

class ConformalPanel : public Gtk::VBox {
    Gtk::Frame		capturando;
      Gtk::Label	entidad;
    Gtk::Label		numPuntos;
    Gtk::HSeparator	separador;
    Gtk::CheckButton	verLineas;
    Gtk::CheckButton	verPuntos;
    Gtk::CheckButton	verEsferas;
    Gtk::CheckButton	verCirculos;
    Gtk::CheckButton	verPlanos;

    int opciones;

  public:
    ConformalPanel();
    ~ConformalPanel();

    Gtk::CheckButton	eSolida;

    void puntosCapturados(int nPunt);
    void entidadCapturada(std::string strEnt);
    void verConformal(int opVal);
};

#endif

