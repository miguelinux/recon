#include "Mapa3D.h"

Mapa3D::Mapa3D(){
  nSets=0;
  nLa=0;
  nLb=0;
  matches = 0;
  errX=0.0;
  errY=0.0;
  errTh=0.0;
  logArchivo.open("m3d.log", std::ios::trunc | std::ios::out );
}

Mapa3D::Mapa3D(BodyEye *mBe){
  myBodyeye=mBe;
  nSets=0;
  nLa=0;
  nLb=0;
  matches = 0;
  errX=0.0;
  errY=0.0;
  errTh=0.0;
  logArchivo.open("m3d.log", std::ios::trunc | std::ios::out );
}

Mapa3D::~Mapa3D(){
  logArchivo.close();
}

void Mapa3D::setBE(BodyEye *mBe){
  myBodyeye=mBe;
}

std::vector<Corner> Mapa3D::loadLaserReadings(const char *FileName){
  std::vector<Corner> lectura;
  Corner corn;
  FILE *file = fopen(FileName, "r");
  while(!feof(file)){
    fscanf( file, "%f %f\n", &(corn.x), &(corn.y) );
    lectura.push_back(corn);
  }
  fclose(file);
  return (lectura);
}

std::vector<LaserLines::Line> Mapa3D::getLaserLines(std::vector<Corner> corners,
						double THRESHOLD, int MinPoints,
						bool DoFit){
  std::vector<LaserLines::Line> lines;
  if ( !corners.empty() ) {
    lines = LaserLines::extractLines( corners, THRESHOLD, 15, 300 );
      
    std::vector<LaserLines::Line>::iterator it = lines.begin(); 
    while (it != lines.end()) {
      if (it->nPoints <= MinPoints)
        lines.erase(it);
      else
        it++;
    }
      
    if (DoFit) 
      LaserLines::CorrectCorners( lines );      
  }
  return lines;
}


void Mapa3D::saveLaserLines3D(const char *FileName, std::vector<Line3D> vL3D){
  std::ofstream archivo (FileName, std::ios::trunc | std::ios::out | std::ios::binary);
  //int cont=1;
  if (archivo.is_open()) {
    std::cerr << "Saving Laser Lines ...";
    //archivo << "DefVarsN3();\n:N3_IPNS;\n//:N3_SOLID;\n:N3_SHOW_IMAG;\n:Red;\nE=e^e0;\nIe=E*;\n\n";
    archivo << "vL3D\n";
    for ( std::vector<Line3D>::iterator it = vL3D.begin(); it != vL3D.end(); it++ ) { 
      archivo.write ((char*)&(*it), sizeof (Line3D));
    /*
    //  archivo << it->p1 << " " << it->p2 << std::endl;
        archivo << "a" << cont << "=VecN3" << it->p1 << ";\n";
        archivo << "b" << cont << "=VecN3" << it->p2 << ";\n";
        archivo << "L" << cont << "= a" << cont << " ^ b" << cont << " ^ e ;";
        archivo << " ?l" << cont << "= *L" << cont << " ;\n";
        archivo << "// *************************************  //\n";
	cont++;
    */
    }
    archivo.close();
    std::cerr << " ... File: " << FileName << " created, " << std::endl;
  }
}

void Mapa3D::cargaMG(const char *FileName) {
  std::ifstream archivo (FileName,  std::ios::in | std::ios::binary);
  std::vector<Line3D> vL3D;
  char buffer[20];
  Line3D l3D;

  if (archivo.is_open()) { 
    std::cerr << "Opening . . ";
    archivo.getline (buffer,20);
    if ( std::string(buffer) != "vL3D" ) {
       cError("Error de formato de archivo " << FileName);
       archivo.close();
       return;
    }
    while (!archivo.eof()) {
      if ( archivo.read ((char*)&l3D, sizeof (Line3D)) ) {
	vL3D.push_back( l3D );
      }
    }
  }
  else {
    cError("Error al abrir el archivo " << FileName);
  }
  std::cerr << ". finish.";
  mapaG.clear();
  mapaG = aConformal( vL3D );
  nLa = 0;
  parametros(mapaG, true);
  nSets++;
  vL3D.clear();
  archivo.close();
}

void Mapa3D::parametros(std::vector<Conformal::linea> lines, bool esGlobal){
  for(std::vector<Conformal::linea>::iterator lit=lines.begin();lit!=lines.end();lit++) {
    c1 = pl3dapl2d(lit->p1);
    c2 = pl3dapl2d(lit->p2);
    if (nSets && !esGlobal){ Lb[ nLb++ ] = Match::GetLineParameters(c1,c2);
   std::cerr << "b";  }  // nSet > 0
    else { La[ nLa++ ] = Match::GetLineParameters(c1,c2);
	    std::cerr << "a"; } // nSet = 0
  }
  std::cerr << "\n"; 
}

std::vector<Conformal::linea> Mapa3D::aConformal(std::vector<LaserLines::Line> lines){
  Conformal::linea lc;
  std::vector<Conformal::linea> vLc;
  for(std::vector<LaserLines::Line>::iterator llit=lines.begin();llit!=lines.end();llit++) {
    
    p1=pl2dapl3d(llit->p1.x, llit->p1.y);
    p2=pl2dapl3d(llit->p2.x, llit->p2.y);

    lc = cnfml.extractLin(p1,p2);
    vLc.push_back(lc);
  }
  return (vLc);
}

std::vector<Conformal::linea> Mapa3D::aConformal(std::vector<Line3D> vLin3D) {
  Conformal::linea lc;
  std::vector<Conformal::linea> vLc;
  for(std::vector<Line3D>::iterator llit=vLin3D.begin();llit!=vLin3D.end();llit++) {
    lc = cnfml.extractLin(llit->p1, llit->p2);
    vLc.push_back(lc);
  }
  return (vLc);
}

std::vector<Conformal::linea> Mapa3D::transLaG(std::vector<Conformal::linea> lctmp){
  std::vector<Conformal::linea> vLin;
  clifford res;
  Conformal::linea lin;
  for(std::vector<Conformal::linea>::iterator lit=lctmp.begin();lit!=lctmp.end();lit++) {
    res = desprecia( myBodyeye->gotoLaser( lit->pp ) );
    lin=cnfml.extractLin(PPcomp(res,0), PPcomp(res,1));
    vLin.push_back( lin );
  }
  return(vLin);
}

void Mapa3D::fuseMatchLines(int *matches) {
  short cont, *addL;
  clifford s1, s2, cp1, cp2;
  // la = liena con segmento mas grande
  // lb = linea con segmento mas pequeño
  Conformal::linea la, lb, lc;
  addL = new short[nLb];
  for(cont=0; cont < nLb; cont++) {
    addL[cont]=-1;
  }
  for(cont=0; cont < nLa; cont++) {
    if (matches[cont] > -1) {
      addL[ matches[cont] ] = cont;
      if (La[cont].Size > Lb[ matches[cont] ].Size) {
	la = mapaG[cont];
	lb = mapaL[ matches[cont] ];
      }
      else {
	la = mapaL[ matches[cont] ];
	lb = mapaG[cont];
      }

      // Par de puntos entre linea igual a esfera
      //s1=desprecia(la.pp/la.l, 0.0005);
      //s2=desprecia(lb.pp/lb.l, 0.0005);

      s1=rCl(la.pp/la.l);
      s2=rCl(lb.pp/lb.l);

      // Vemos si hay intersección en las esferas
      // si no las hay, las lineas no corresponden
      cp1=s1^s2;
      cp2=cp1*cp1;
      if (cp2.v[0] > 0.0) { // si es mayor a 0, no se intersectan
	// Rectificamos si es que una esfera esta dentro de la otra y si es el
	// caso, la distancia nos da en numeros positivos, pero si esta en
	// negativo el centro de una esfera esta fuera de la otra.
        s2.setC(s2.v[1],s2.v[2],s2.v[3]);
        cp1=dot(s1,s2);
	if (cp1.v[0] < 0) {
	  cError("Se eliminara la correspondencia (" << cont  << ", " << matches[cont] << ")");
          addL[ matches[cont] ] = -1;
	  continue;
	}
      }
      // Ponemos los puntos extremos del segmento mas largo
      cp1=dot(lineProp(la.l), lineProp(lb.l)); // Dirección de las lineas
      // si es Positivo (1) tienen el mismo sentido 
      if (cp1.v[0] > 0) {
        this->p1 = la.p1;
        this->p2 = la.p2;
      }
      else { // si es negativo (-1) tienen sentido opuesto y
	     //hay que voltear los extremos
        this->p1 = la.p2;
        this->p2 = la.p1;
        cError("Dir (" << cont << ", " << matches[cont] << ", " << cp1);
      }

      cp1.setC(lb.p1.x, lb.p1.y, lb.p1.z);
      cp2 = dot(s1,cp1);

      if (cp2.v[0] <= 0.0) {
        this->p1 = lb.p1;
      }

      cp1.setC(lb.p2.x, lb.p2.y, lb.p2.z);
      cp2 = dot(s1,cp1);

      if (cp2.v[0] <= 0.0) {
        this->p2 = lb.p2;
      }

      lc = cnfml.extractLin(this->p1,this->p2);

      mapaG[cont] = lc;
    }
  }
  for(cont=0; cont < nLb; cont++) {
    if (addL[cont] == -1) { // Agregamos las lineas nuevas
      mapaG.push_back( mapaL[cont] );
    }
  }
  delete [] addL;
}

void Mapa3D::verifik(int *matches)  {
  int tmp;
  unsigned short cont1,cont2;
  std::vector<short> vDel;
  std::vector<Conformal::linea>::iterator itMG;
  for ( cont1=0; cont1 < nLa; cont1++) {
    tmp = matches[cont1];
    if ( tmp == -1 ) continue;
    for ( cont2=cont1+1; cont2 < nLa; cont2++) {
      if ( tmp == matches[cont2] ) {
	vDel.push_back( cont2 );
	cError("Se borrara linea global : " << cont2);
      }
    }
  }
  //
  // TODO VER QUE LA LINEA MAS GRANDE QUEDE COMO EN FUSELINEAS
  //
  if ( !vDel.empty() ) {
    itMG = mapaG.begin();
    cont1=0;
    cont2=0;
    while ( (itMG != mapaG.end()) && (cont1 < vDel.size()) ) {
      if ( vDel[cont1] == cont2) {
        mapaG.erase(itMG);
	cont1++;
	cont2++;
      }
      else {
        itMG++;
	cont2++;
      }
    }
  }
}

void Mapa3D::procesa(std::vector<LaserLines::Line> lines, char corr){
  short cont;
  std::vector<short> vMatches;
  logArchivo << "\nNúmero de conjunto : " << nSets << "\n\n";
  if (nSets) {
    linesL.clear(); mapaL.clear(); nLb=0;
    linesL=lines;
    mapaL=aConformal(lines);
    mapaL=transLaG(mapaL);
    parametros(mapaL);

    // Perform the matching
    Match::errorRho = ERR_RHO;
    Match::errorTheta = ERR_THETA*UNGRADO;

    matches = new int[nLa];
    nMatches = Match::MatchLinesWMatrixIdx(La, nLa, Lb, nLb, 5.0, matches);
    std::cerr << "Numero de correspondencias = " << nMatches << "\nO";
    for(cont=0;cont<nLa;cont++) {
      std::cerr << " ("<< cont << ", " << matches[cont] << ")";
    }
    std::cerr << "\n";
    nMatches = Match::MatchLinesWMatrixIdx2(La, nLa, Lb, nLb, matches, 50.0f);
    std::cerr << "Numero de correspondencias = " << nMatches << std::endl;

    // U -> ultimo match
    std::cerr << "U";
    for(cont=0;cont<nLa;cont++) {
      std::cerr << " ("<< cont << ", " << matches[cont] << ")";
    }
    //cError("\nSalio del for de impresion");

    vMatches.clear();
    vMatches = matchPP();
    std::cerr << "\nNumero de correspondencias = " << nMatches << std::endl;
    std::cerr << "N";
    for(cont=0;cont<nLa;cont++) {
      std::cerr << " ("<< cont << ", " << vMatches[cont] << ")";
      logArchivo << " ("<< cont << ", " << vMatches[cont] << ")\n";
      logArchivo << La[cont] << Lb[ vMatches[cont] ] << std::endl;
      matches[cont]=vMatches[cont];
    }
    logArchivo << std::endl;
    std::cerr << "\n Ang\n";

    Match::LineParams l1,l2;
    Conformal::linea clG, clL; //,cl2;
    //clifford ver[8], res, ant, des;
    clifford t1,pmcl; // Punto mas cercano a la linea
    //double dRho, dTheta, rProm, tProm;
    double dTheta, tProm;
    //char numV;
    double dX,dY, xProm, yProm;
    Corner cor;
    //double x1=0,y1=0, xProm,yProm;
    //xProm = 0.0;
    //yProm = 0.0;
    //rProm = 0.0;
    tProm = 0.0;
    xProm = 0.0; //dX = 0.0;
    yProm = 0.0; //dY = 0.0;
    cor.x = 0.0;
    cor.y = 0.0;
    for(cont=0;cont<nLa;cont++) {
      if (matches[cont] > -1) {
	l1 = La[cont];
	l2 = Lb[ matches[cont] ];
	//dRho = fabs(l1.rho - l2.rho);
	dTheta = Match::diffTheta(l1.rTheta, l2.rTheta, 4.0f);

	//std::cerr << " (" << l1.Size << ", " << l2.Size << ") ";
	
	//std::cerr << " (" << dTheta << " = " << dRho << ")";
	
        //std::cerr << " ("<< cont << ", " << vMatches[cont] <<
	//            ", " << dTheta << ")\n";

	//xProm += fabs(l1.px - l2.px);
	//yProm += fabs(l1.py - l2.py);

	//rProm += dRho;
	tProm += dTheta;

	// si ya esta correguido el error
	//  cError("(" << l1.c1 << ", " << l1.c2 << ")");
	/*
	  cError( l1 << l2  // << "\t\t["
		);
	 */
        if (corr) {
	//ant = normD(mapaG[cont].l, 0.0078125);
	//des = normD(mapaL[ matches[cont] ].l, 0.0078125);
	//ant.dump("la"); des.dump("ld");
	//numV=getVersor(ant, des, ver, MASK_MOTOR);
	//cError("Motores " << (short)numV);// << "\nMotor: " << ver[0]);
	//if (numV) {
	  //res=motorProp(ver[0],2);
	  //res.dump("T");
	  //res=motorProp(ver[0],3);
	  //res.dump("t0");
	//}
	//numV=getVersor(ant, des, ver, MASK_TRANSLATOR);
	//cError("Rotores " << (short)numV);// << "\nMotor: " << ver[0]);
	
	  dX = l1.px - l2.px;
	  dY = l1.py - l2.py;

	  clG = mapaG[ cont ];
	  clL = mapaL[ matches[cont] ];
	  t1.setC(-l2.py, -310, l2.px );
	  c1.x = l2.px;
	  c1.y = l2.py;
	  //cError( c1 << ", " << t1);
	  t1 = dot(t1, clG.l);
	  pmcl = rCl(t1 / dot( t1, einf), G410_PUNTO);
	  c2 = pl3dapl2d(pmcl.toP3D());
	  //cError( c2 << ", " << pmcl);

	  c1.x = c2.x - c1.x;
	  c1.y = c2.y - c1.y;

	  /*
	  cError("G(" << l1.px << ", " << l1.py << ")  L("
 		 << l2.px << ", " << l2.py << ")\n ["
 		 << l1.px-l2.px << ", " << l1.py-l2.py << "]   {"
 		 //<< l1.Size << ", " << l2.Size << "}  "
		 //<< (c1.x-c2.x) << ", " << (c1.y-c2.y) << "}"
		 << c1 //<< c2
		 );
		 */

	  if (fabs(dX)  > fabs(xProm)) xProm = dX;
	  if (fabs(dY)  > fabs(yProm)) yProm = dY;

	  if (fabs(c1.x)  > fabs(cor.x)) cor.x = c1.x;
	  if (fabs(c1.y)  > fabs(cor.y)) cor.y = c1.y;

	/*
	  dX = l1.c1.x - l2.c1.x;
	  dY = l1.c1.y - l2.c1.y;
	  std::cerr << "Dx1= " << dX << "\t Dy1= " << dY << std::endl;
	  dX = l1.c2.x - l2.c2.x;
	  dY = l1.c2.y - l2.c2.y;
	  std::cerr << "Dx2= " << dX << "\t Dy2= " << dY << std::endl << std::endl;
	  */
	}
      }
    }
    //cError("Salio del for de corrección");
    errTh = 0.0;
    errX  = 0.0;
    errY  = 0.0;
    if ( nMatches) {
      if (corr) {
        //if(fabs(xProm) < 50.0)
	//errX  = xProm; //nMatches;
	errX  = cor.x; //nMatches;
        //if(fabs(yProm) < 50.0)
	//errY  = yProm; //nMatches;
	errY  = cor.y; //nMatches;
      }
      errTh = tProm/nMatches*UNRADIAN;
      std::cerr << "\n(x,y,th) (" << errX << ", " << errY << ", " << errTh << 
	      "), Número de Lineas " << mapaG.size() << std::endl;
      std::cerr << "(x,y,th) (" << cor.x << ", " << cor.y << "\n";
    }
    if (corr == 2) {
      fuseMatchLines(matches);
      verifik(matches);
      nLa = 0;
      parametros(mapaG, true);
    }
    //for(cont=0;cont<nLa;cont++) {
      //cError("hcp.rho = " << La[cont].rho << "; hcp.theta = " << La[cont].rTheta << "; hcp.lin = " << cont << "; sHMikeike.insert(hcp);");
      //cError(La[cont].rho << ", " << La[cont].rTheta );
    /*
      hcp.rho = La[cont].rho;
      hcp.theta = La[cont].rTheta;
      hcp.lin = cont;
      sHG.insert(hcp);
    */
    //}
    /*
    std::set<houghCoor, houghCoor>::iterator itS;
    itS = sHG.begin();
    while(itS != sHG.end()){
      cError(itS->rho << ", " << itS->theta << ", " << itS->lin );
      itS++;
    }
    */

    //xProm=(rProm/nMatches)*cos(tProm/nMatches);
    //yProm=(rProm/nMatches)*sin(tProm/nMatches);

    //cError("X : " << xProm << " Y : " << yProm );

    delete [] matches;
cError("*********************************************************************");
  }
  else {
    linesG=lines;
    mapaG=aConformal(lines);
    mapaG=transLaG(mapaG);
    parametros(mapaG);
  }
  nSets++;
}

std::vector<Line3D> Mapa3D::getL3D(std::vector<LaserLines::Line> lines){
  std::vector<Conformal::linea> linesC;
  std::vector<Line3D> lines3D;
  Line3D l3D;
  linesC=aConformal(lines);
  linesC=transLaG(linesC);
  for(std::vector<Conformal::linea>::iterator lit=linesC.begin();lit!=linesC.end();lit++) {
    l3D.p1=lit->p1;
    l3D.p2=lit->p2;
    lines3D.push_back(l3D);
  }
  return (lines3D);
}

std::vector<Line3D> Mapa3D::getLL3D(){
  std::vector<Line3D> lines3D;
  Line3D l3D;
  for(std::vector<Conformal::linea>::iterator lit=mapaL.begin();lit!=mapaL.end();lit++) {
    l3D.p1=lit->p1;
    l3D.p2=lit->p2;
    lines3D.push_back(l3D);
  }
  return (lines3D);
}

std::vector<Line3D> Mapa3D::getGL3D(){
  std::vector<Line3D> lines3D;
  Line3D l3D;
  for(std::vector<Conformal::linea>::iterator lit=mapaG.begin();lit!=mapaG.end();lit++) {
    l3D.p1=lit->p1;
    l3D.p2=lit->p2;
    lines3D.push_back(l3D);
  }
  return (lines3D);
}

void Mapa3D::clear(){
  nSets=0;	  nLa=0;	  nLb=0;
  mapaG.clear();  mapaL.clear();
  linesG.clear(); linesL.clear(); 
}

std::vector<short> Mapa3D::matchPP() {

  unsigned short iG, iL;
  std::vector<short> vMatch, vVerif;
  clifford s1,s2, t1,t2;
  Conformal::linea lG, lL;
  Matrix<short> M( mapaG.size(), mapaL.size() );
  //Matrix<float> Mf( mapaG.size(), mapaL.size() );

  for (iG = 0; iG < mapaG.size(); iG++) {
    lG=mapaG[iG];
    s1=rCl(lG.pp/lG.l);
    for (iL = 0; iL < mapaL.size(); iL++) {
      lL=mapaL[iL];
      s2=rCl(lL.pp/lL.l);
      
      t1=s1^s2;
      t2=t1*t1;
      if (t2.v[0] > 0.0) { // si es mayor a 0, no se intersectan
	// Rectificamos si es que una esfera esta dentro de la otra y si es el
	// caso, la distancia nos da en numeros positivos, pero si esta en
	// negativo el centro de una esfera esta fuera de la otra.
        s2.setC(s2.v[1],s2.v[2],s2.v[3]);
        t1=dot(s1,s2);
	if (!(t1.v[0] < 0.0)) { // si es negativo esta fuera
	  //t1.v[0] = Match::diffTheta(lineProp(lG.l , 3).get(0),
	//			     lineProp(lL.l , 3).get(0), 4.0f);
	  //t1.v[0] = distLinPun(lG.l, s2);
	//std::cerr << " (" << iG << ", " << iL << ", " << t1.v[0] << ")";
	  //if ( fabs(t1.v[0]) < ERR_X_Y_DIS) {
	    t1.v[0] = Match::diffTheta(La[iG].rTheta, Lb[iL].rTheta, ERR_THETA);
	    if ( fabs(t1.v[0]) < ERR_THETA * UNGRADO ) {
	      M[iG][iL]= 0x12; 
	    }
	    else {
	      M[iG][iL]= 0x04;
	    }
	  //}
	}
      }
      else {
	//t1.v[0] = Match::diffTheta(lineProp(lG.l , 3).get(0),
	//			   lineProp(lL.l , 3).get(0), 4.0f);
	//t1.v[0] = distLinPun(lG.l, s2);
	//std::cerr << " (" << iG << ", " << iL << ", " << t1.v[0] << ")";
	//if ( fabs(t1.v[0]) < ERR_X_Y_DIS) {
	  t1.v[0] = Match::diffTheta(La[iG].rTheta, Lb[iL].rTheta, ERR_THETA);
	  if ( fabs(t1.v[0]) < ERR_THETA * UNGRADO ) {
	    M[iG][iL]= 0x11;
	  }
	  else {
	    M[iG][iL]= 0x03;
	  }
	//}
      }
    }
  }

  nMatches=0;
  /**/
  //cError(" ");
  for (iG = 0; iG < mapaG.size(); iG++) {
    vVerif.clear();
    for (iL = 0; iL < mapaL.size(); iL++) {
      if ( M[iG][iL] & 0x10 ) {
	vVerif.push_back(iL);
	M[iG][iL] |= 0x20;
      }
    }
    if (vVerif.empty()) {
      vMatch.push_back( -1 );
    }
    else {
      if (vVerif.size() == 1) {
	vMatch.push_back( vVerif[0] );
	nMatches++;
      }
      else {
        lG = mapaG[iG];
        //s1 = rCl(lG.pp/lG.l);
        t1.v[0] = ERR_X_Y_DIS;
        for (iL = 0; iL < vVerif.size(); iL++) {
	  lL = mapaL[ vVerif[iL] ];
	  s2 = rCl(lL.pp/lL.l, G410_PUNTO);
	  t1.v[1] = distLinPun(lG.l, s2);
	  if( t1.v[1] < t1.v[0]) {
	    t1.v[0] = t1.v[1]; 
	    t1.v[2] = iL;
	  }
	}
	// vemos si la magnitud de la  diferencia de momentos 
	// es menor a una cota para decir que esa es la linea
	// correcta
        lL = mapaL[ vVerif[ (int) t1.v[2] ] ];
        s2=dot(lineProp(lG.l), lineProp(lL.l)); // Dirección de las lineas
	s2.v[1]=SIGNO(s2.v[0]);
	s1=lineProp(lG.l,1) - (s2.v[1]*lineProp(lL.l,1));
	if (s1.magnitude() < ERR_MAG ) {
	  vMatch.push_back( vVerif[ (int) t1.v[2] ] );
	  cError("Paso (" << iG << ", " << vVerif[ (int) t1.v[2] ] <<
			  ", " << s1.magnitude() );
	  nMatches++;
        }
	else {
	  vMatch.push_back( -1 );
	}
      }
    }
  }
  /**/
  /*
  for (iG = 0; iG < mapaG.size(); iG++) {
    t1.v[0]=1; // ve si no se agrego un valor
    for (iL = 0; iL < mapaL.size(); iL++) {
      if ( M[iG][iL] & 0x10 ) {
	vMatch.push_back(iL);
        t1.v[0]=0;
	nMatches++;
      }
    }
    if ( t1.v[0] ) {
      vMatch.push_back( -1 );
    }
  }
  */
  // Verificamos que no halla repetidos y si los hay que sean
  // de una misma linea que este segmentada
  for (iG = 0; iG < vMatch.size(); iG++) {
    if (vMatch[iG] == -1 ) continue;
    for (iL = iG+1; iL < vMatch.size(); iL++) {
      //if ((vMatch[iG] == -1 ) || (vMatch[iL] == -1 )) continue;
      if (vMatch[iG] == -1 ) continue;
      if (vMatch[iG] == vMatch[iL]) {
        lG = mapaG[iG];
	// Primer Punto
	lL = mapaL[ vMatch[iG] ];
	s2 = rCl(lL.pp/lL.l, G410_PUNTO);
	t1.v[0] = distLinPun(lG.l, s2);
	//std::cerr << "Distancia 1: " << iG << " = " << t1.v[0];
	if( t1.v[0] > ERR_X_Y_DIS) {
	  cError("D 1: " << iG << " = " << t1.v[0] << " Borrado");
	  vMatch[iG]=-1;
	  nMatches--;
	  //std::cerr << " Borrado";
	}
	//std::cerr << std::endl;
	// Sengundo Punto
	lL = mapaL[ vMatch[iL] ];
	s2 = rCl(lL.pp/lL.l, G410_PUNTO);
	t1.v[0] = distLinPun(lG.l, s2);
	//std::cerr << "Distancia 2: " << iL << " = " << t1.v[0];
	if( t1.v[0] > ERR_X_Y_DIS) {
	  cError("D 2: " << iL << " = " << t1.v[0] << " Borrado");
	  vMatch[iL]=-1;
	  nMatches--;
	  //std::cerr << " Borrado";
	}
	//std::cerr << std::endl;
      }
    }
  }
  //cError("\n" << M);

  // Verificamos el vector vMathch viendo los momentos de las lineas
  
  for (iG = 0; iG < vMatch.size(); iG++) {
    if (vMatch[iG] != -1) {
      lG = mapaG[iG];
      lL = mapaL[vMatch[iG]];
      s2=dot(lineProp(lG.l), lineProp(lL.l)); // Dirección de las lineas
      s2.v[1]=SIGNO(s2.v[0]); // vemos si el signo es negativo o positivo
      s1=lineProp(lG.l,1) - (s2.v[1]*lineProp(lL.l,1)); // los mom. tienen que 
      if (s1.magnitude() > ERR_MAG) {			//tener el mismo signo
	cError("vM (" << iG << ", " << vMatch[iG] << ", "
			<< s1.magnitude() << " : " << s1 << ") Borrado");
	vMatch[iG] = -1;
	nMatches--;
      }
    }
  }
  
  /* // se vee la matriz de relación con los momentos
  Mf.setMinusOne();
  for (iG = 0; iG < mapaG.size(); iG++) {
    lG=mapaG[iG];
    for (iL = 0; iL < mapaL.size(); iL++) {
      lL=mapaL[iL];
      s2=dot(lineProp(lG.l), lineProp(lL.l)); // Dirección de las lineas
      s2.v[1]=SIGNO(s2.v[0]); // vemos si el signo es negativo o positivo
      s1=lineProp(lG.l,1) - (s2.v[1]*lineProp(lL.l,1)); // los mom. tienen que 
      t1.v[0]=s1.magnitude(); 				// tener el mismo signo
	if( t1.v[0] < ERR_X_Y_DIS) {
          Mf[iG][iL]=t1.v[0];
	}
    }
  }
  cError("\n" << Mf);
  */
  return (vMatch);
}

void Mapa3D::calcError(float *eX, float *eY, float *eTh) {
  *eX  += errX;
  *eY  += -errY;
  *eTh += -errTh;
}

Point3D Mapa3D::pl2dapl3d(float px, float py){
  Point3D salida;

  salida.z = px;	//= px + 100; 
  salida.x = -py;	//= -(py + 50);
  salida.y = 0;		//= ALTURA_DEL_LASER;  

  return (salida);
}

Corner Mapa3D::pl3dapl2d(Point3D p3D){
  Corner salida;

  salida.x =  p3D.z;
  salida.y = -p3D.x;

  return (salida);
}

