#include "Ventanap.h"

// Instancias externas de las variables globales
extern Geometer *geometer;
extern GlExtern *glExt;

Ventanap::Ventanap() : Gtk::Window(GTK_WINDOW_TOPLEVEL), tablaVarios(3,3) {

  // Lista de los Menus

  Gtk::Menu_Helpers::MenuList &listaArchivo = menuArchivo.items();
  Gtk::Menu_Helpers::MenuList &listaGeometer = menuGeometer.items();
  Gtk::Menu_Helpers::MenuList &listaCamaras = subMenuCamaras.items();
  Gtk::Menu_Helpers::MenuList &listaGlGeometer = subMenuGlGeometer.items();
  Gtk::Menu_Helpers::MenuList &listaLaser = subMenuLaser.items();
  Gtk::Menu_Helpers::MenuList &listaFiltros = menuFiltros.items();
  Gtk::Menu_Helpers::MenuList &listaConformal = menuConformal.items();

  // Menu Archivo
  listaArchivo.push_back(Gtk::Menu_Helpers::MenuElem("Abrir _Imagen de Camara","<control>A",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_fileSelectOpen),FS_IMAGENES) ));
  // Guarda las imagenes de la camara 
  listaArchivo.push_back(Gtk::Menu_Helpers::MenuElem("_Guardar Imagen de Camara","<control>S",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_fileSelectOpen),FS_GUARDAR_I) ));
  listaArchivo.push_back(Gtk::Menu_Helpers::MenuElem("Guardar Imagen de O_penGL",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_fileSelectOpen),FS_GUARDAR_GL) ));
  listaArchivo.push_back(Gtk::Menu_Helpers::MenuElem("Guardar _Puntos",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_fileSelectOpen),FS_GUARDAR_PT) ));
  listaArchivo.push_back(Gtk::Menu_Helpers::MenuElem("_Cargar Puntos",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_fileSelectOpen),FS_CARGAR_PT) ));
  listaArchivo.push_back(Gtk::Menu_Helpers::MenuElem("_Salir","<control>Q",
	SigC::slot(this, &Ventanap::on_menuSalir_activate)));

  // Menu Geometer
  listaGeometer.push_back(Gtk::Menu_Helpers::MenuElem("_Camaras",subMenuCamaras));
  listaGeometer.push_back(Gtk::Menu_Helpers::MenuElem("_Laser",subMenuLaser));

  // SubMenu Geometer->Laser
  listaLaser.push_back(Gtk::Menu_Helpers::CheckMenuElem("_Conectar","<control>L",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_submenuLaser_activate), LASER_CON)));
  listaLaser.push_back(Gtk::Menu_Helpers::MenuElem("_Guardar Lectura del Laser",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_fileSelectOpen),FS_GUARDAR_L) ));
  listaLaser.push_back(Gtk::Menu_Helpers::MenuElem("Ca_rgar Lectura del Laser",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_fileSelectOpen),FS_CARGAR_L) ));
  listaLaser.push_back(Gtk::Menu_Helpers::MenuElem("Guardar LaserCan_vas",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_fileSelectOpen),FS_GUARDAR_LC) ));
  listaLaser.push_back(Gtk::Menu_Helpers::CheckMenuElem("_Lineas 2D",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_submenuLaser_activate), LASER_L2D)));
  listaLaser.push_back(Gtk::Menu_Helpers::CheckMenuElem("_Puntos 3D",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_submenuLaser_activate), GLEXT_P3D)));
  listaLaser.push_back(Gtk::Menu_Helpers::CheckMenuElem("L_ineas 3D",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_submenuLaser_activate), GLEXT_L3D)));
  listaLaser.push_back(Gtk::Menu_Helpers::CheckMenuElem("Lineas 3D L_oop",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_submenuLaser_activate), GLEXT_L3DLOOP)));
  listaLaser.push_back(Gtk::Menu_Helpers::CheckMenuElem("P_ared 3D",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_submenuLaser_activate), GLEXT_W3D)));
  listaLaser.push_back(Gtk::Menu_Helpers::CheckMenuElem("Lineas _Mapa 3D",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_submenuLaser_activate), GLEXT_M3D)));
  listaLaser.push_back(Gtk::Menu_Helpers::MenuElem("G_uardar  Mapa",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_fileSelectOpen),FS_GUARDAR_M) ));
  listaLaser.push_back(Gtk::Menu_Helpers::MenuElem("Cargar Mapa",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_fileSelectOpen),FS_CARGAR_M) ));

  listaGeometer.push_back(Gtk::Menu_Helpers::MenuElem("_Movimientos",
	SigC::bind<gint>(SigC::slot(ntbkCam, &Gtk::Notebook::set_page),1)));
  listaGeometer.push_back(Gtk::Menu_Helpers::MenuElem("Pan-_Tilt",
	SigC::bind<gint>(SigC::slot(ntbkCam, &Gtk::Notebook::set_page),2)));

  // SubMenu Geometer->Camaras
  listaCamaras.push_back(Gtk::Menu_Helpers::MenuElem("Cargar _Parametros","<control>P",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_fileSelectOpen),FS_PARAMETROS) ));
  listaCamaras.push_back(Gtk::Menu_Helpers::MenuElem("_Ver Parametros",
	SigC::bind<gint>(SigC::slot(ntbkCam, &Gtk::Notebook::set_page),0) ));
  listaCamaras.push_back(Gtk::Menu_Helpers::MenuElem("A_brir Camaras","<control>B",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_Imagenes_Camaras),IM_ABRIR)));
  listaCamaras.push_back(Gtk::Menu_Helpers::CheckMenuElem("Pa_usa","<control>U",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_Imagenes_Camaras),IM_PAUSA)));
  listaCamaras.push_back(Gtk::Menu_Helpers::CheckMenuElem("_Warp",
	SigC::bind<char>(SigC::slot(this, &Ventanap::funcionMultiple),VIDEO_WARP)));
  listaCamaras.push_back(Gtk::Menu_Helpers::CheckMenuElem("_Color",
	SigC::bind<char>(SigC::slot(this, &Ventanap::funcionMultiple),VIDEO_COLOR)));
  listaCamaras.push_back(Gtk::Menu_Helpers::SeparatorElem());
  listaCamaras.push_back(Gtk::Menu_Helpers::MenuElem("_1 Modo 2xBin",
	SigC::bind<char>(SigC::slot(this, &Ventanap::funcionMultiple),VIDEO_2XBIN)));
  listaCamaras.push_back(Gtk::Menu_Helpers::MenuElem("_2 Modo 2xDec",
	SigC::bind<char>(SigC::slot(this, &Ventanap::funcionMultiple),VIDEO_2XDEC)));
  listaCamaras.push_back(Gtk::Menu_Helpers::MenuElem("_3 Modo 4xDec+Bin",
	SigC::bind<char>(SigC::slot(this, &Ventanap::funcionMultiple),VIDEO_4XDECBIN)));
  listaCamaras.push_back(Gtk::Menu_Helpers::MenuElem("_4 Modo 4xDec",
	SigC::bind<char>(SigC::slot(this, &Ventanap::funcionMultiple),VIDEO_4XDEC)));

  listaGeometer.push_back(Gtk::Menu_Helpers::SeparatorElem());
  listaGeometer.push_back(Gtk::Menu_Helpers::MenuElem("_glGeometer",subMenuGlGeometer));

  // SubMenu Geometer->glGeometer
  listaGlGeometer.push_back(Gtk::Menu_Helpers::MenuElem("_Reset 3D",
	SigC::bind<char>(SigC::slot(this, &Ventanap::funcionMultiple),RESET_3D)));
  listaGlGeometer.push_back(Gtk::Menu_Helpers::CheckMenuElem("_Ver Lineas",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_submenuGlGeo_activate),GLGEOMETER_VERLINEAS) ));
  listaGlGeometer.push_back(Gtk::Menu_Helpers::CheckMenuElem("_Laser On/Off",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_submenuGlGeo_activate),GLGEOMETER_LASERON) ));
  listaGlGeometer.push_back(Gtk::Menu_Helpers::CheckMenuElem("_Sonar On/Off",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_submenuGlGeo_activate),GLGEOMETER_SONARON) ));
  listaGlGeometer.push_back(Gtk::Menu_Helpers::SeparatorElem());
  listaGlGeometer.push_back(Gtk::Menu_Helpers::CheckMenuElem("_Texturas",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_submenuLaser_activate), GLEXT_TEXTURA)));
  listaGlGeometer.push_back(Gtk::Menu_Helpers::CheckMenuElem("_Piso",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_submenuLaser_activate), GLEXT_PLANO)));
  listaGlGeometer.push_back(Gtk::Menu_Helpers::CheckMenuElem("_Cielo",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_submenuLaser_activate), GLEXT_CIELO)));


  // Menu Filtros
  listaFiltros.push_back(Gtk::Menu_Helpers::CheckMenuElem("_Harris",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_Imagenes_Camaras),
		(IM_FILTRO | IM_HARRIS | IM_ACTUALIZA))));
  listaFiltros.push_back(Gtk::Menu_Helpers::CheckMenuElem("_Canny",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_Imagenes_Camaras),
		(IM_FILTRO | IM_CANNY  | IM_ACTUALIZA))));

  // Menu Conformal
  listaConformal.push_back(Gtk::Menu_Helpers::MenuElem("_Linea",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_menuConformal_activate),G410_LINEA) ));
  listaConformal.push_back(Gtk::Menu_Helpers::MenuElem("_Circulo",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_menuConformal_activate),G410_CIRCULO) ));
  listaConformal.push_back(Gtk::Menu_Helpers::MenuElem("_Esfera",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_menuConformal_activate),G410_ESFERA) ));
  listaConformal.push_back(Gtk::Menu_Helpers::MenuElem("_Plano",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_menuConformal_activate),G410_PLANO) ));
  listaConformal.push_back(Gtk::Menu_Helpers::MenuElem("_Opciones",
	SigC::bind<gint>(SigC::slot(ntbkCam, &Gtk::Notebook::set_page),3) ));
  listaConformal.push_back(Gtk::Menu_Helpers::MenuElem("_Nada",
	SigC::bind<gint>(SigC::slot(this, &Ventanap::on_menuConformal_activate),0) ));


  // se inicializan los colores para los canvas
  gdk_rgb_init();

  i_idle_callback = 1;

  darClick = 0;
  totalLCorners = totalRCorners = 0;

  glGeoOp = 0;
  laserOp = 0;
  confOp  = 0;
  fSelOp  = 0;
  imOp	  = 0;

  almacena = false;

  g_X = g_Z = g_Th = 0;
  g_x = g_z = g_th = 0;
  m_x = m_z = m_th = 0;
  e_x = e_z = e_th = 0;

  mapa.setBE( &(geometer->bodyeye) );

  configure_gui_objects();
  configure_gui_nesting();
  configure_gui_events();

  archivo.open("temporal.txt");
  
  show_all();

  ntbkCam.set_page(0);

}

Ventanap::~Ventanap(){
	
  canvasL = 0;
  canvasR = 0;

  lImg = 0; 
  rImg = 0;

  delete glCanvas;
  delete scrollGl;

  laserCanvas = 0;

}

//gint Ventanap::key_press_event_impl(GdkEventKey* p0) {
gint Ventanap::keyPress(GdkEventKey* p0) {
  if( geometer->keyPressed(p0) ) {
    ntbkCam.set_page(1);
  }
  return 0;
}

gint Ventanap::delete_event_impl(GdkEventAny *event){

  if (geometer->isStereoConnected()) geometer->disconnect_stereo();

  if (archivo.is_open()) {
    archivo.close();
  }

  i_idle_callback = 0;

  c_idle_callback.disconnect();

  Gtk::Main::quit();

  return(0);
}

gint Ventanap::idle_callback(){

  g_X  = -(geometer->robot.getY());
  g_Z  =   geometer->robot.getX();
  g_Th = -(geometer->robot.getTh());

  if (ntbkCam.get_current_page_num()==1) {
    if ((g_X != m_x) || (g_Z != m_z) || (g_Th != m_th)) {
      /**  update X,Y,Th,Vel data **/
      gchar strVal[32];
      sprintf(strVal,"Vel = %3.1f",geometer->robot.getVel());
      txtTransVel.set(strVal);      
      sprintf(strVal,"Xz= %5.3f\nXe= %5.3f",  g_Z, (g_Z + e_z) );
      txtOdomX.set(strVal);      
      sprintf(strVal,"Yx= %5.3f\nYe= %5.3f",  -g_X, -(g_X + e_x));
      txtOdomY.set(strVal);      
      sprintf(strVal,"Tho= %5.3f\nThe= %5.3f", -g_Th,-(g_Th + e_th));
      txtOdomTh.set(strVal);
    }
  }

  idle_Camara();

  idle_Laser();

  idle_OpenGL();

  return(i_idle_callback);
}

void Ventanap::idle_Camara() {

  if (geometer->isStereoConnected()) {
    if (!geometer->paused) { 
      geometer->stereocam->GetImages();
      //if (imOp & IM_FILTRO) {
	lImg->copy_from( geometer->stereocam->leftdib );
	rImg->copy_from( geometer->stereocam->rightdib );  
/*
      }
      else {
	lImg->copy_from( geometer->stereocam->leftdib );
	rImg->copy_from( geometer->stereocam->rightdib );  
      }
     */
      imOp |= IM_ACTUALIZA;
    }
  }

  if (imOp & IM_FILTRO) {
    if (imOp & IM_HARRIS)
	filtroHarris();

    if (imOp & IM_CANNY)
	filtroCanny();

    if (geometer->paused) 
	on_Imagenes_Camaras(IM_FILTRO);
  }

  /*if (imOp & IM_SWAP) {
    lImg->copy_from( lImBuf );
    rImg->copy_from( rImBuf );
    on_Imagenes_Camaras(IM_SWAP);
    imOp |= IM_ACTUALIZA;
  }*/

  if (imOp & IM_ACTUALIZA) {
    canvasL->Redraw();
    canvasR->Redraw();
    on_Imagenes_Camaras(IM_ACTUALIZA);
  }

}

void Ventanap::idle_Laser() {
  if (geometer) {
    if ( geometer->isLaserConnected() )	{
      ArPose poseTaken;
      vector<ArPose> readings;
      vector<ArPose> readingsGlobal;
      std::vector<LaserLines::Line> lines;

      laserCanvas->blank();
      laserCanvas->drawRobot(ArPose(0,0,0));

      if ( laserOp & (LASER_L2D | GLEXT_L3D | GLEXT_W3D | GLEXT_M3D ) ) {
	lines = geometer->getLaserLines( geometer->LaserLineThreshold );
	if (laserOp & LASER_L2D) {
	  laserCanvas->display_laser_lines( lines, ColorRGB(0,0,255) );
	}
	if ( laserOp & (GLEXT_L3D | GLEXT_W3D)) {
	  // Add the lines to the Line3DVector    
	  LaserLines::Line L;
	  Line3D L3D;
	  geometer->Line3DVector.clear();
	  for (register unsigned int i = 0; i < lines.size(); i++) {
	    L = lines[i];
	    
	    L3D.p1 = glExt->pl2dapl3d( L.p1.x, L.p1.y );
	    L3D.p2 = glExt->pl2dapl3d( L.p2.x, L.p2.y );

	    geometer->Line3DVector.push_back( L3D );
	  }
	  for(std::vector<Line3D>::iterator itl3d = vL3D.begin(); itl3d != vL3D.end(); itl3d++){
	    geometer->Line3DVector.push_back( *itl3d );
	  }
	}
	if ( laserOp &  GLEXT_M3D) {
	  actXYZT();
	  //glExt->glAddMap3D( mapa.getL3D( lines ) );
	  //glExt->glAddMap3D( mapa.getGL3D() );
	}
	if (geometer->IsCloseToObstacle()) 
	  std::cerr << "WARNING!!! CLOSE TO OBSTACLE!!!" << std::endl;
      } 
      if ( (laserOp & ( GLEXT_P3D | GLEXT_L3DLOOP)) | (~laserOp & LASER_L2D)) {
	if ( geometer->getLaserReadings( poseTaken, readings, readingsGlobal ) ) {
	  if (~laserOp & LASER_L2D) {
	    laserCanvas->display_laser_points( readings, ColorRGB(0,200,0) );
	    laserCanvas->display_laser_points( readingsGlobal, ColorRGB(200,0,0) );
	  }
	  if (laserOp & ( GLEXT_P3D | GLEXT_L3DLOOP)) {
	    //if (almacena) { arPose2punto2D(readingsGlobal); almacena=false; }
	    //arPose2punto2D(readings); // comentado para que no haga tantos calculos
	    glExt->glAddArPosePoints(readings, readingsGlobal, vP2D);
	  }
	}
      }
      laserCanvas->Redraw();	
    }
  }
}

void Ventanap::idle_OpenGL(){

  if ((g_X != m_x) || (g_Z != m_z) || (g_Th != m_th)) {

    geometer->glGeometer.moveTo( g_X + e_x, 0, g_Z + e_z, g_Th + e_th );

    // Se sigue al robot con el OpenGl o no
    if(manyArrows.motionFollow.get_active()){
      //glCanvas->setPosition(185,-g_Th,0, -g_X,-800,-3500 + g_Z);
      glCanvas->setPosition(185,0,0, -g_X,-800,-3500 + g_Z);
    }
    else {
      // No se actualiza el OpenGL (en el idle) si tiene texturas
      if(~laserOp & GLEXT_TEXTURA) glCanvas->dibuja();
    }

    
    m_x  = g_X;
    m_z  = g_Z;
    m_th = g_Th;
  }

}

void Ventanap::configure_gui_objects(){

  set_title("Reconstrucción");
  set_modal(false);
  set_position(GTK_WIN_POS_NONE);

  /**************************************************************/
  // Barra de Menu
  menubarWin.items().push_front(Gtk::Menu_Helpers::MenuElem("_Capturar","<Mod1>C",menuConformal));
  menubarWin.items().push_front(Gtk::Menu_Helpers::MenuElem("_Filtros","<Mod1>F",menuFiltros));
  menubarWin.items().push_front(Gtk::Menu_Helpers::MenuElem("_Geometer","<Mod1>G",menuGeometer));
  menubarWin.items().push_front(Gtk::Menu_Helpers::MenuElem("_Archivo","<Mod1>A",menuArchivo));

  /**************************************************************/
  fileSelect.get_ok_button()->set_flags(GTK_CAN_FOCUS);
  fileSelect.get_ok_button()->set_relief(GTK_RELIEF_NORMAL);
  fileSelect.get_cancel_button()->set_flags(GTK_CAN_FOCUS);
  fileSelect.get_cancel_button()->set_relief(GTK_RELIEF_NORMAL);
  fileSelect.set_border_width(10);
  fileSelect.set_title("Seleccione Archivo");
  fileSelect.set_modal(false);
  /**************************************************************/
  ntbkCam.set_show_tabs (false);
  ntbkCam.set_show_border (false);
  //ntbkGl.set_show_tabs (false);
  //ntbkGl.set_show_border (false);
  ntbkGl.set_tab_pos (GTK_POS_BOTTOM);
  /**************************************************************/
  lImg = new TDib(320,240);
  rImg = new TDib(320,240);
  
  canvasL = new Canvas( &(*lImg) );
  canvasR = new Canvas( &(*rImg) );
  
  glCanvas = new GlCanvas(450,450);
  glCanvas->set_usize(450, 450);

  scrollGl = new ScrollGl(glCanvas);

  laserCanvas = new LaserCanvas(300,300);
  
  std::cerr << "Done creating images" << std::endl;

  /**************************************************************/
  txtTransVel.set("Vel = 0.0 ");      
  txtOdomX.set("X = 0.0 ");      
  txtOdomY.set("Y = 0.0 ");      
  txtOdomTh.set("Th =  0.0");      

  frTxt.set_label( "Movimientos" );
  frTxt.set_label_align( 0.5, 0.5);

  /**************************************************************/
  btn1.add_label("1 Proceso Laser");
  btn2.add_label("2 Toma Local-Global");
  btn3.add_label("3 Set BodyEye");
  btn4.add_label("4 calError");

  tbtn1.add_label("20 Color ");
  /**************************************************************/

  glExt = new class GlExtern();

}

void Ventanap::configure_gui_nesting(){

  vboxWin.pack_start(menubarWin, false, false);
  vboxWin.pack_start(hboxImg);
    hboxImg.pack_start(*canvasL,false,false);
    hboxImg.pack_start(vsepImg,false,false);
    hboxImg.pack_start(*canvasR,false,false);
    hboxImg.pack_start(ntbkCam);
      ntbkCam.pages().push_back( Gtk::Notebook_Helpers::TabElem(paramCam,"Param"));
      ntbkCam.pages().push_back( Gtk::Notebook_Helpers::TabElem(frTxt,"Mov"));
        frTxt.add(manyArrows.motionTable);
	  manyArrows.motionTable.attach (txtTransVel, 0, 3, 5, 6, GTK_SHRINK, GTK_SHRINK);
	  manyArrows.motionTable.attach (txtOdomX, 0, 3, 6, 7, GTK_SHRINK, GTK_SHRINK);
	  manyArrows.motionTable.attach (txtOdomY, 0, 3, 7, 8, GTK_SHRINK, GTK_SHRINK);
	  manyArrows.motionTable.attach (txtOdomTh, 0, 3, 8, 9, GTK_SHRINK, GTK_SHRINK);
      ntbkCam.pages().push_back( Gtk::Notebook_Helpers::TabElem(manyArrows,"Pan-Tilt"));
      ntbkCam.pages().push_back( Gtk::Notebook_Helpers::TabElem(confPan,"Conformal"));
  vboxWin.pack_start(hboxGl);
    hboxGl.pack_start(*glCanvas);
    hboxGl.pack_start(vboxGl);
      vboxGl.pack_start(*laserCanvas,false,false);
      vboxGl.pack_start(ntbkGl);
        ntbkGl.pages().push_back( Gtk::Notebook_Helpers::TabElem(*scrollGl,"glScroll"));
        ntbkGl.pages().push_back( Gtk::Notebook_Helpers::TabElem(tablaVarios,"Botones"));
	  tablaVarios.attach (btn1, 0, 1, 0, 1, GTK_SHRINK, GTK_SHRINK);
	  tablaVarios.attach (btn2, 0, 1, 1, 2, GTK_SHRINK, GTK_SHRINK);
	  tablaVarios.attach (btn3, 0, 1, 2, 3, GTK_SHRINK, GTK_SHRINK);

	  tablaVarios.attach (tbtn1, 1, 2, 0, 1, GTK_SHRINK, GTK_SHRINK);
	  tablaVarios.attach (btn4, 1, 2, 1, 2, GTK_SHRINK, GTK_SHRINK);

	  tablaVarios.attach (txtX,  2, 3, 0, 1, GTK_SHRINK, GTK_SHRINK);
	  tablaVarios.attach (txtY,  2, 3, 1, 2, GTK_SHRINK, GTK_SHRINK);
	  tablaVarios.attach (txtTh, 2, 3, 2, 3, GTK_SHRINK, GTK_SHRINK);
  
  add(vboxWin);

  std::cerr << "Done nesting images" << std::endl;
}

void Ventanap::configure_gui_events(){

  c_idle_callback = Gtk::Main::idle.connect(SigC::slot(this,&Ventanap::idle_callback));

  canvasL->button_press_event.connect( SigC::slot(this, &Ventanap::canvasL_clicked) );
  canvasR->button_press_event.connect( SigC::slot(this, &Ventanap::canvasR_clicked) );

  fileSelect.get_ok_button()->clicked.connect(SigC::slot(this, &Ventanap::on_fs_ok_activate));
  fileSelect.get_cancel_button()->clicked.connect(SigC::slot(this, &Ventanap::on_fs_cancel_activate));

  key_press_event.connect(SigC::slot(this, &Ventanap::keyPress));
  //glCanvas->key_press_event.connect(SigC::slot(this, &Ventanap::keyPress));
  
  btn1.clicked.connect(SigC::bind<char>(SigC::slot(this, &Ventanap::funcionMultiple), 1));
  btn2.clicked.connect(SigC::bind<char>(SigC::slot(this, &Ventanap::funcionMultiple), 2));
  btn3.clicked.connect(SigC::bind<char>(SigC::slot(this, &Ventanap::funcionMultiple), 3));
  btn4.clicked.connect(SigC::bind<char>(SigC::slot(this, &Ventanap::funcionMultiple), 4));

  tbtn1.clicked.connect(SigC::bind<char>(SigC::slot(this, &Ventanap::funcionMultiple), 20));

}

void Ventanap::on_menuSalir_activate(){
  delete_event_impl(0);
}

void Ventanap::on_fileSelectOpen(int fsOp){
  fSelOp=fsOp;
  switch(fSelOp){
    case FS_PARAMETROS :
		fileSelect.set_title("Seleccione Archivo de Parametros");
		fileSelect.complete("*.ini");
	    break;
    case FS_IMAGENES :
		fileSelect.set_title("Seleccione Archivo de Imagen");
		fileSelect.complete("*");
	    break;
    case FS_GUARDAR_I :
    case FS_GUARDAR_GL :
		fileSelect.set_title("Guardar Archivo de Imagen como ...");
	    break;
    case FS_GUARDAR_L :
		fileSelect.set_title("Guardar Lectura del Laser como ...");
	    break;
    case FS_CARGAR_L :
		fileSelect.set_title("Seleccionar Archivo de Lectura del Laser ");
	    break;
    case FS_GUARDAR_LC :
		fileSelect.set_title("Guardar Canvas de Laser como ...");
	    break;
    case FS_GUARDAR_PT :
		fileSelect.set_title("Guardar Puntos como ...");
	    break;
    case FS_CARGAR_PT :
		fileSelect.set_title("Selecionar Archivos de Puntos");
	    break;
    case FS_GUARDAR_M :
		fileSelect.set_title("Guardar Mapa como ...");
	    break;
    case FS_CARGAR_M :
		fileSelect.set_title("Seleccionar Archivo de Mapa ");
	    break;
  }
  fileSelect.show_all();
}

void Ventanap::on_Imagenes_Camaras(int valOp){
  int value;
  value = ~imOp & valOp;
  imOp = ~(~imOp | valOp);
  imOp |= value;

  if (geometer == 0) {
    std::cerr << "ERROR! Open connection to the robot first" << std::endl;
    return;
  }
 
  switch(valOp){
    case IM_ABRIR :
		  if (!geometer->isStereoConnected()) {
		    if (!geometer->connect_stereo()) {
		      std::cerr << "ERROR! Could not open camera" << std::endl;
		    }
		    geometer->paused = false;
		  } else {
		    geometer->disconnect_stereo();
		  }
	    break;
    case IM_PAUSA :
		  geometer->paused = !geometer->paused;
	    break;
  }
}

void Ventanap::on_submenuGlGeo_activate(int valOp){
  int value;
  value = ~glGeoOp & valOp;
  glGeoOp = ~(~glGeoOp | valOp);
  glGeoOp |= value;
  geometer->glGeometer.opciones(glGeoOp);
}

//****************** LASER *******************************
void Ventanap::on_submenuLaser_activate(int valOp){
  if (valOp == LASER_CON){
    if ( geometer->isRobotConnected() )	{
      if ( geometer->isLaserConnected() ) {		  
        geometer->sick.stopRunning();
        geometer->disconnect_laser();		
        std::cerr << "Disconnected Laser" << std::endl;		  
      } 
      else {
        if ( geometer->connect_laser() ) {
          std::cerr << "Laser Connected" << std::endl;
	  geometer->bodyeye.usaSim( geometer->usaSim() );
	}
        else
          std::cerr << "ERROR! Could not connect to laser" << std::endl;
      }
    } 
    else {		
      std::cerr << "Open connection to the robot first " << std::endl;
    }	  
  }
  else {
    int value;
    value = ~laserOp & valOp;
    laserOp = ~(~laserOp | valOp);
    laserOp |= value;
    glExt->opciones(laserOp);
  }
}

void Ventanap::filtroHarris(){
  Corner c;
  int i;

  Filter::FindCorners( lImg );

  totalLCorners = Filter::getNumCorners();
  for (i = 0; i < totalLCorners; i++) {
    Filter::getCorner( i, c );   
    lCorners[i]=c;
    lImg->line( (int )c.x - 1, (int )c.y - 1, (int )c.x + 1, (int )c.y + 1, ColorRGB(255,0,0) );
    lImg->line( (int )c.x + 1, (int )c.y - 1, (int )c.x - 1, (int )c.y + 1, ColorRGB(255,0,0) );  
  }

  Filter::FindCorners( rImg );  

  totalRCorners = Filter::getNumCorners();
  for (i = 0; i < totalRCorners; i++) {
    Filter::getCorner( i, c );   
    rCorners[i]=c;
    rImg->line( (int )c.x - 1, (int )c.y - 1, (int )c.x + 1, (int )c.y + 1, ColorRGB(255,0,0) );
    rImg->line( (int )c.x + 1, (int )c.y - 1, (int )c.x - 1, (int )c.y + 1, ColorRGB(255,0,0) );  
  }	  
  darClick = 1;
}

void Ventanap::filtroCanny(){

  smart<TDib> canny = Filter::Canny(lImg, true);
  // Display the L image...
  lImg->copy_from( canny );  

  canny = Filter::Canny(rImg, true);
  // Display the R image...
  rImg->copy_from( canny );  

  canny = 0;
}

void Ventanap::on_menuConformal_activate(int valOp){
  confOp=valOp;
  ntbkCam.set_page(3);
  confPan.puntosCapturados(0);
  switch(confOp){
    case 0: confPan.entidadCapturada("-----");
			break;
    case G410_ESFERA: confPan.entidadCapturada("Esfera");
			break;
    case G410_CIRCULO: confPan.entidadCapturada("Circulo");
			break;
    case G410_PLANO: confPan.entidadCapturada("Plano");
			break;
    case G410_LINEA: confPan.entidadCapturada("Linea");
			break;
  }
}

void Ventanap::on_fs_ok_activate(){
  fileSelect.hide();
  const char *c = fileSelect.get_filename().c_str();
  char buffer[256];  
  unsigned int i = 0,DL=0;
  smart<TDib> lImBuf, rImBuf;
  FILE *file;
  Point3D Point3;
  switch(fSelOp){
    case FS_PARAMETROS :
		  // Set new parameters
		  // Convert "const char" to "char"
		  while (c[i]) buffer[i] = c[i++]; buffer[i] = '\0';
		  if (geometer->isStereoConnected()) {
		    geometer->load_stereo_param_file( buffer );
		    cError("Geometer");
		  }
		  else {
		    geometer->reprojector.LoadFile( buffer );
		    cError("Reproyector");
		  }
	    break;
    case FS_IMAGENES :
		  if (!geometer->paused){
		    //std::cerr << "" << std::endl;
		    cError("Capturando imagenes actualmente ...");
		    return;
		  }
		  // Convert "const char" to "char"
		  while (c[i]) { 
		    if ((c[i] != 'L') && (c[i] != 'R')) {
		      buffer[i] = c[i++]; 
		    }
		    else {
		      DL=i;
		      buffer[i] = c[i++]; 
		      if (buffer[i-1] == 'L') DL+=1000;
		    }
		  }
		  buffer[i] = '\0';
		  if(DL>1000){
		    lImBuf = new TDib( buffer );
		    buffer[DL-1000]='R';
		    rImBuf = new TDib( buffer );
		  }
		  else {
		    rImBuf = new TDib( buffer );
		    buffer[DL]='L';
		    lImBuf = new TDib( buffer );
		  }
		  lImg->copy_from( lImBuf );
		  rImg->copy_from( rImBuf );
		  lImBuf=0;
		  rImBuf=0;
		  imOp |= IM_ACTUALIZA;
	    break;
    case FS_GUARDAR_I :
		  lImg->save_as_ppm(fileSelect.get_filename()+"-L.ppm");
		  rImg->save_as_ppm(fileSelect.get_filename()+"-R.ppm");
	    break;
    case FS_GUARDAR_L :
		  geometer->saveLaserReadings(fileSelect.get_filename().c_str());
	    break;
    case FS_CARGAR_L :
		  if ( !( laserOp &  GLEXT_M3D) ) {
		     on_submenuLaser_activate(GLEXT_M3D);
		  }
		  mapa.procesa(   mapa.getLaserLines(
				       mapa.loadLaserReadings(
					fileSelect.get_filename().c_str()
					), geometer->LaserLineThreshold 
				       ) );
		  glExt->glAddMap3D( mapa.getL3D(
				      mapa.getLaserLines(
				       mapa.loadLaserReadings(
					fileSelect.get_filename().c_str()
					), geometer->LaserLineThreshold 
				       ) ), true ) ;
		  /*mapa.saveLaserLines3D( std::string(fileSelect.get_filename() + ".clu").c_str(),
				     mapa.getL3D(
				      mapa.getLaserLines(
				       mapa.loadLaserReadings(
					fileSelect.get_filename().c_str()
					), geometer->LaserLineThreshold 
				       ) ) ) ;
				       */
	    break;
    case FS_GUARDAR_GL :
		  glCanvas->save_as_ppm(fileSelect.get_filename().c_str());
	    break;
    case FS_GUARDAR_LC :
		  laserCanvas->dib->save_as_ppm(fileSelect.get_filename().c_str());
	    break;
    case FS_GUARDAR_PT :
		  file = fopen( fileSelect.get_filename().c_str() , "wb");
		  for(i=0;i<vPoints.size();i++){
		    Point3 = vPoints[i];
		    fwrite( &Point3, sizeof(Point3D), 1, file );
		  }
		  fclose( file );
	    break;
    case FS_CARGAR_PT :
		  file = fopen( fileSelect.get_filename().c_str() , "rb");
		  while(!feof(file)){
		    fread( &Point3, sizeof(Point3D), 1, file );
		    vPoints.push_back(Point3);
		    glExt->glAddPoint3D( Point3 );
		  }
		  fclose( file );
	    break;
    case FS_GUARDAR_M :
		  mapa.saveLaserLines3D( fileSelect.get_filename().c_str(), mapa.getGL3D() );
	    break;
    case FS_CARGAR_M :
		  mapa.cargaMG( fileSelect.get_filename().c_str() );
		  glExt->glAddMap3D( mapa.getGL3D() );
	    break;
  }
}

void Ventanap::on_fs_cancel_activate(){
  fileSelect.hide();
}

gint Ventanap::canvasL_clicked(GdkEventButton *event){
  if (darClick==1){
    double dist = 100000000, temp, dx,dy;
    int selIdx = -1, i;
    Corner c;
    for (i = 0; i < totalLCorners; i++) {
      c = lCorners[i];
      dx = c.x - event->x;
      dy = c.y - event->y;
      temp = dx*dx + dy*dy;
      if (temp < dist) {
        dist = temp;
        selIdx = i;
      }
    }
    if(selIdx < 0){
      std::cerr << "No corner selected!!!" << std::endl;
    }
    else {
      lCorner=lCorners[selIdx];
      lImg->FillRect((int )lCorner.x-1,(int )lCorner.y-1, (int )lCorner.x+1,(int )lCorner.y+1, ColorRGB(0,255,255));
      std::cerr << "Corner: (" << lCorner.x << ", " << lCorner.y << ") " << std::endl;
      darClick=2;
    }
    // Acualizar las imagenes
    imOp |= IM_ACTUALIZA;
  }
  return (1);
}

gint Ventanap::canvasR_clicked(GdkEventButton *event){
  if (darClick==2){
    double dist = 100000000, temp, dx,dy;
    int selIdx = -1, i;
    Corner c;

    for (i = 0; i < totalRCorners; i++) {
      c = rCorners[i];
      dx = c.x - event->x;
      dy = c.y - event->y;
      temp = dx*dx + dy*dy;
      if (temp < dist) {
        dist = temp;
        selIdx = i;
      }
    }
    if(selIdx < 0){
      std::cerr << "No corner selected!!!" << std::endl;
    }
    else {
      rCorner=rCorners[selIdx];
      rImg->FillRect((int )rCorner.x-1,(int )rCorner.y-1, (int )rCorner.x+1,(int )rCorner.y+1, ColorRGB(0,255,255));
      std::cerr << "Corner: (" << rCorner.x << ", " << rCorner.y << ") " << std::endl;

      clifford P = geometer->reprojector.Triangulate(lCorner, rCorner);
      std::cerr << "P (in Cam's Sys) = " << desprecia(P) << std::endl;

      queHago(P);

      darClick=1;
    }
    // Acualizar las imagenes
    imOp |= IM_ACTUALIZA;
  }
  return (1);
}

void Ventanap::arPose2punto2D(std::vector<ArPose> points){
  clifford elPunto;
  Point3D elPun3D;

  actXYZT();

  vP2D.clear();
  for (std::vector<ArPose>::iterator it = points.begin(); it != points.end(); it++) {
    elPun3D = glExt->pl2dapl3d( it->getX(), it->getY() );
    elPunto = geometer->bodyeye.gotoLaser( clifford(elPun3D.x, elPun3D.y, elPun3D.z) );
    vP2D.push_back( elPunto.toP3D() );
  }
}

void Ventanap::queHago(clifford punRep){

  actXYZT();

  clifford elPunto = geometer->bodyeye.gotoEyeL( clifford(punRep.v[1], punRep.v[2] , punRep.v[3]) );
  //clifford elPunto(punRep.v[1], punRep.v[2] , punRep.v[3]);

  //glExt->glAddPointCli( AtoC(P) );
  //elPunto = AtoC( punRep );
  //glExt->glConf.desprecia(&elPunto);
  glExt->glAddPoint3D( Point3D(elPunto.v[1], elPunto.v[2] , elPunto.v[3]) );

  Point3D pNuevo(punRep.v[1], punRep.v[2] , punRep.v[3]);
  vPoints.push_back( pNuevo );
  if(vPoints.size() >1){
    std::cerr << "Distancia = " << pNuevo.dist( vPoints[ vPoints.size() -2 ] ) << std::endl;
    if (archivo.is_open()) {
      archivo << "Distancia = " << pNuevo.dist( vPoints[ vPoints.size() -2 ] ) << std::endl;
    }
  }

  switch(confOp & 0xFF000){
    case G410_ESFERA:
			if (confOp < (G410_ESFERA + 3) ){
			  puntosCli[ confOp & 0xFF ] = elPunto;
			  confOp++;
			}
			else {
			  elPunto = puntosCli[0] ^ puntosCli[1] ^ puntosCli[2] ^ elPunto;
			  glExt->glConf.addEsfera(elPunto, confPan.eSolida.get_active() );
			  confOp=G410_ESFERA;
			}
			confPan.puntosCapturados(confOp & 0xFF);
			break;
    case G410_CIRCULO: 
			if (confOp < (G410_CIRCULO + 2) ){
			  puntosCli[ confOp & 0xFF ] = elPunto;
			  confOp++;
			}
			else {
			  elPunto = puntosCli[0] ^ puntosCli[1] ^  elPunto;
			  glExt->glConf.addCirculo(elPunto, 15, confPan.eSolida.get_active() );
			  confOp=G410_CIRCULO;
			}
			confPan.puntosCapturados(confOp & 0xFF);
			break;
    case G410_PLANO: 
			if (confOp < (G410_PLANO + 2) ){
			  puntosCli[ confOp & 0xFF ] = elPunto;
			  confOp++;
			}
			else {
			  elPunto = puntosCli[0] ^ puntosCli[1] ^  elPunto;
			  glExt->glConf.addPlano(elPunto, confPan.eSolida.get_active() );
			  confOp=G410_PLANO;
			}
			confPan.puntosCapturados(confOp & 0xFF);
			break;
    case G410_LINEA: 
			if (confOp < (G410_LINEA + 1) ){
			  puntosCli[ confOp & 0xFF ] = elPunto;
			  confOp++;
			}
			else {
			  glExt->glConf.addLinea(puntosCli[0], elPunto);
			  confOp=G410_LINEA;
			}
			confPan.puntosCapturados(confOp & 0xFF);
			break;
  }
}

void Ventanap::actXYZT(bool actualiza){
  // se actualiza los rotores si y solo si hay movimiento previo
  if ((g_X != g_x) || (g_Z != g_z) || (g_Th != g_th) || actualiza) {
    geometer->glGeometer.moveTo( g_X + e_x, 0, g_Z + e_z, g_Th + e_th );
    geometer->bodyeye.moveTo(  g_X + e_x, 0, g_Z + e_z, g_Th + e_th);
    g_x  = g_X;
    g_z  = g_Z;
    g_th = g_Th;
    if (ntbkCam.get_current_page_num()==1) {
      /**  update X,Y,Th,Vel data **/
      gchar strVal[32];
      sprintf(strVal,"Vel = %3.1f",geometer->robot.getVel());
      txtTransVel.set(strVal);      
      sprintf(strVal,"Xz= %5.3f\nXe= %5.3f",  g_Z, (g_Z + e_z) );
      txtOdomX.set(strVal);      
      sprintf(strVal,"Yx= %5.3f\nYe= %5.3f",  -g_X, -(g_X + e_x));
      txtOdomY.set(strVal);      
      sprintf(strVal,"Tho= %5.3f\nThe= %5.3f", -g_Th,-(g_Th + e_th));
      txtOdomTh.set(strVal);
    }
  }
}

void Ventanap::reset3D(){
  glCanvas->SetDefaultPosition();
//  glCanvas->setPosition(185,0,0,0,-800,-3500);
//  geometer->stereocam->ToggleWarp();
  vL3D.clear();
  for(std::vector<Line3D>::iterator itl3d = geometer->Line3DVector.begin(); itl3d != geometer->Line3DVector.end(); itl3d++){
    vL3D.push_back( *itl3d );
  }
}

void Ventanap::funcionMultiple(char cOpcion){
  float tmp_x, tmp_z, tmp_th;
  std::vector<LaserLines::Line> lines;
  LaserLines::Point T1(1,0),T2(1,1);
  LaserLines::Line L,L2(T1,T2);
  Corner k;
  switch(cOpcion){
    case  1 :
	    actXYZT(true);
	 /* lines=geometer->getLaserLines( geometer->LaserLineThreshold ) ;
	  LaserLines::setupLines(lines);

	  for (register unsigned int i = 0; i < lines.size(); i++) {
	    L = lines[i];
	    cError(L);
	  }
	  */
	    vLLines.clear();
	    vLLines = geometer->getLaserLines( geometer->LaserLineThreshold );
	    //mapa.procesa( geometer->getLaserLines( geometer->LaserLineThreshold ));
	    mapa.procesa( vLLines );
	    mapa.calcError(&e_z, &e_x, &e_th);
	    actXYZT(true);

	    //glExt->glAddLMap3D( mapa.getLL3D() );
	    //glExt->glAddGMap3D( mapa.getGL3D() );

	    cError("BOTON 1");
	    cError("y: " << e_x << " x: " << e_z << " th: " << e_th);

	    break;
    case  2 :


	    //mapa.procesa( geometer->getLaserLines( geometer->LaserLineThreshold ), 1 );
	    mapa.procesa( vLLines, 1 );
	    mapa.calcError(&e_z, &e_x, &e_th);
	    actXYZT(true);

	    //mapa.procesa( geometer->getLaserLines( geometer->LaserLineThreshold ), 2 );
	    /*T1.y=3; T2.y=2;
	    L=LaserLines::Line(T1,T2);
	    cError(L); cError(L2);
	    LaserLines::setupLine(L); LaserLines::setupLine(L2);
	    cError(L); cError(L2);
	    */
	    cError("BOTON 2");
	    cError("y: " << e_x << " x: " << e_z << " th: " << e_th);
	    break;
    case  3 :
	    geometer->bodyeye.usaSim( geometer->usaSim() );
	    tmp_x = std::atof( txtX.get_text().c_str() );
	    tmp_z = std::atof( txtY.get_text().c_str() );
	    tmp_th= std::atof( txtTh.get_text().c_str() );
	    e_z  +=  tmp_x;
	    e_x  += -tmp_z;
	    e_th += -tmp_th;
	    //cError("x: " << tmp_x << " y: " << tmp_z << " th: " << tmp_th);
            //geometer->glGeometer.moveTo( -tmp_z, 0, tmp_x, -tmp_th );
	    //geometer->bodyeye.moveTo(  -tmp_z, 0, tmp_x, -tmp_th );
	    actXYZT(true);
	    break;
    case  4 :
	    //mapa.clear();
	    //mapa.calcError(&e_z, &e_x, &e_th);
	    //actXYZT(true);
	    mapa.procesa( vLLines, 2 );
	    cError("y: " << e_x << " x: " << e_z << " th: " << e_th);
	    glExt->glAddMap3D( mapa.getGL3D() );
	    cError("BOTON 3");

	    break;
    case 20 :
	    vLLines.clear();
	    vLLines = geometer->getLaserLines( geometer->LaserLineThreshold );
	    mapa.procesa( vLLines );
	    mapa.calcError(&e_z, &e_x, &e_th);
	    actXYZT(true);
	    cError("BOTON 1");
	    cError("y: " << e_x << " x: " << e_z << " th: " << e_th);
	    mapa.procesa( vLLines, 1 );
	    mapa.calcError(&e_z, &e_x, &e_th);
	    actXYZT(true);
	    cError("BOTON 2");
	    cError("y: " << e_x << " x: " << e_z << " th: " << e_th);
	    mapa.procesa( vLLines, 2 );
	    cError("y: " << e_x << " x: " << e_z << " th: " << e_th);
	    glExt->glAddMap3D( mapa.getGL3D() );
	    cError("BOTON 3");
	    /*
	    e_x = std::atof( txtX.get_text().c_str() );
	    e_z = std::atof( txtY.get_text().c_str() );
	    e_th= std::atof( txtTh.get_text().c_str() );
	    cError("y: " << e_x << " x: " << e_z << " th: " << e_th);
	    actXYZT(true);
	    */
	    break;
    case RESET_3D :
	    glCanvas->SetDefaultPosition();
	    break;
    case VIDEO_2XBIN:	 // Modos de Video
    case VIDEO_2XDEC:
    case VIDEO_4XDECBIN:
    case VIDEO_4XDEC:
	    geometer->stereocam->sample(cOpcion);
	    break;
    case VIDEO_WARP :
	    geometer->stereocam->ToggleWarp();
	    break;
    case VIDEO_COLOR:
	    geometer->stereocam->ToggleColor();
	    break;
  }
}


