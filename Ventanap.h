#ifndef _VENTANAP_HH
#  define _VENTANAP_HH

#  include <gtk--/box.h>
#  include <gtk--/main.h>
#  include <gtk--/text.h>
#  include <gtk--/menu.h>
#  include <gtk--/window.h>
#  include <gtk--/menubar.h>
#  include <gtk--/notebook.h>
#  include <gtk--/scrollbar.h>
#  include <gtk--/separator.h>
#  include <gtk--/accelgroup.h>
#  include <gtk--/checkmenuitem.h>
#  include <gtk--/fileselection.h>

#  include <geovis/geometer.h>
#  include <geovis/smart.h>
#  include <geovis/canvas.h>
#  include <geovis/LaserCanvas.h>
#  include <geovis/filters.h>

#  include "GlCanvas.h"
#  include "ParamCam.h"
#  include "ScrollGl.h"
#  include "ManyArrows.h"
#  include "ConformalPanel.h"
#  include "Mapa3D.h"

#  include "ConfigProg.h"

#  include <ArCommands.h>
#  include <ArSyncTask.h>

#  undef  MAX_CORNERS
#  define MAX_CORNERS 700

//************** LASER *************//
#  define LASER_CON	0x0001
#  define LASER_L2D	0x0002
//************** FILE SELECT *************//
#  define FS_PARAMETROS	0x0001
#  define FS_IMAGENES	0x0002
#  define FS_GUARDAR_I	0x0004
#  define FS_GUARDAR_L	0x0008
#  define FS_CARGAR_L	0x0010
#  define FS_GUARDAR_GL	0x0020
#  define FS_GUARDAR_LC	0x0040
#  define FS_GUARDAR_PT	0x0080
#  define FS_CARGAR_PT	0x0100
#  define FS_GUARDAR_M	0x0200
#  define FS_CARGAR_M	0x0400
//************** IMAGENES *************//
#  define IM_ABRIR	0x0001
#  define IM_PAUSA	0x0002
#  define IM_ACTUALIZA	0x0004
#  define IM_SWAP	0x0008
#  define IM_FILTRO	0x0010
#  define IM_HARRIS	0x0020
#  define IM_CANNY	0x0040
//************** 3D *************//
#  define RESET_3D	50

class Ventanap : public Gtk::Window { 

private:
	Gtk::VBox vboxWin;
	  Gtk::MenuBar menubarWin;
	    Gtk::Menu menuArchivo;
	    Gtk::Menu menuGeometer;
	      Gtk::Menu subMenuCamaras;
	      Gtk::Menu subMenuGlGeometer;
	      Gtk::Menu subMenuLaser;
	    Gtk::Menu menuFiltros;
	    Gtk::Menu menuConformal;

	  Gtk::HBox hboxImg;
	    smart<Canvas> canvasL, canvasR;
            smart<TDib> lImg, rImg;
	    Gtk::VSeparator  vsepImg;

	    Gtk::Notebook ntbkCam;
	     ParamCam paramCam;
	     Gtk::HBox hbGl;
	     Gtk::Frame frTxt;
	       Gtk::Label txtTransVel, txtOdomX, txtOdomY, txtOdomTh;
	     ManyArrows manyArrows;
	     ConformalPanel confPan;

	  Gtk::HBox hboxGl;
	    GlCanvas *glCanvas;
	    Gtk::VBox vboxGl;
	      smart<LaserCanvas> laserCanvas;
	      Gtk::Notebook ntbkGl;
	      ScrollGl *scrollGl;
	      Gtk::Table tablaVarios;
	        Gtk::Button btn1,btn2,btn3,btn4;
	        Gtk::ToggleButton tbtn1;
		Gtk::Entry txtX, txtY,txtTh;

	Gtk::FileSelection fileSelect;
	
	//virtual gint key_press_event_impl(GdkEventKey* p0);
	gint keyPress(GdkEventKey* p0);
	gint delete_event_impl(GdkEventAny *event);
	gint idle_callback();

	void idle_Laser();
	void idle_Camara();
	void idle_OpenGL();

	int i_idle_callback;
	SigC::Connection c_idle_callback;

	int darClick;
	int totalLCorners, totalRCorners;
	Corner lCorner, rCorner;
	Corner lCorners[MAX_CORNERS], rCorners[MAX_CORNERS];

	int glGeoOp, laserOp, confOp, fSelOp, imOp;

	// Coordenadas tomadas de la posición del robot
	float g_X,  g_Z, g_Th; // Obtenidas del robot
	float g_x,  g_z, g_th; // Temporal para BodyEye
	float m_x,  m_z, m_th; // Temporal para los movimientos
	float e_x,  e_z, e_th; // Error

	vector<Point3D> vP2D;
	std::vector<Line3D> vL3D;
	bool almacena;

	// Mapa en 3D
        Mapa3D mapa;
	
	clifford puntosCli[5];

	std::vector<Point3D> vPoints;

	std::ofstream archivo;

	std::vector<LaserLines::Line> vLLines;

public:
	Ventanap();
	~Ventanap();

	void configure_gui_objects();
	void configure_gui_nesting();
	void configure_gui_events();

	void on_menuSalir_activate();
	void  on_fileSelectOpen(int fsOp);
	void  on_Imagenes_Camaras(int valOp);
	void on_submenuGlGeo_activate(int valOp);
	void on_submenuLaser_activate(int valOp);

	void filtroHarris();
	void filtroCanny();

	void on_menuConformal_activate(int valOp);

	void on_fs_ok_activate();
	void on_fs_cancel_activate();

	void arPose2punto2D(std::vector<ArPose> points);

	gint canvasL_clicked(GdkEventButton *event);
	gint canvasR_clicked(GdkEventButton *event);

	// Funcion que sabe que hacer con el punto retroproyectado
	void queHago(clifford punRep);

	// Funcion que actualiza los parametros de posición con el BodyEye
	void actXYZT(bool actualiza = false);

	// Debuelve los valores iniciales del OpenGL
	void reset3D();

	// Funcion que tiene varios usos
	void funcionMultiple(char cOpcion);

};
#endif

