#include "ConfigProg.h"

ConfigProg::ConfigProg(){
  usaSim=true;
  cielo="cielo.ppm";
  piso="piso.ppm";
  setFile("prog.conf");
}

ConfigProg::ConfigProg(std::string nombre){
  usaSim=true;
  cielo="cielo.ppm";
  piso="piso.ppm";
  setFile(nombre);
}

ConfigProg::~ConfigProg(){
}

void ConfigProg::abrir(){
  char buffer[100];
  ifs.open(archivo.c_str());
  if (! ifs.is_open()){
    ofs.open(archivo.c_str());
    if (ofs.is_open()) {
      ofs << "# Archivo de configuración\n";
      ofs << "#\n";
      ofs << "# Esta usando simulador el Programa\n";
      ofs << "usaSim=1\n\n";
      ofs << "# Nombre del archivo de textura del Cielo\n";
      ofs << "cielo=cielo.ppm\n\n";
      ofs << "# Nombre del archivo de textura del Piso\n";
      ofs << "piso=piso.ppm\n\n";
      ofs.close();
    }
    return;
  }
   
  while (! ifs.eof() ) {
    ifs.getline (buffer,100);
    if (buffer[0]=='#' || buffer[0]==';' || buffer[0]=='\0') continue;
    parse(std::string(buffer));
  }
  ofs.close();
}

void ConfigProg::setFile(std::string nombre){
  archivo=nombre;
  abrir();
}

bool ConfigProg::usaSimulador(){
    return (usaSim);
}

std::string ConfigProg::getCielo(){
    return (cielo);
}

std::string ConfigProg::getPiso(){
    return (piso);
}

void ConfigProg::parse(std::string linea){
  std::string comando;
  std::string valor;
  char com_val=1;
  for(unsigned int j=0;j<linea.size();j++){
    if(linea[j]==' ') continue;
    if(linea[j]=='='){ com_val=0; continue; }
    if(com_val) comando+=linea[j];
      else valor+=linea[j];
  }
  asigna(comando,valor);
}

void ConfigProg::asigna(std::string com, std::string val){
  if (com == "usaSim") usaSim=(val=="1")?true:false;
  if (com == "cielo") cielo=val;
  if (com == "piso")  piso=val;
}


