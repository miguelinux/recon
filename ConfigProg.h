#ifndef CONFIGPROG_H
#  define CONFIGPROG_H

#  include <iostream>
#  include <fstream>
#  include <string>

class ConfigProg {
    std::ifstream ifs;  // Archivo si existe
    std::ofstream ofs;  // Archivo si no existe

    // Variables de la configuración
    bool usaSim;	// usa simulador el programa
    std::string cielo;  // nombre de archivo de textura del cielo
    std::string piso;   // nombre de archivo de textura del piso
    
    std::string archivo;  // Nombre del archivo a abrir

    // Abre el archivo y lo lee
    void abrir();	  
    // divide la linea en comando y valor
    void parse(std::string linea); 
    // asigna el valor al comando
    void asigna(std::string com, std::string val); 

  public:

    ConfigProg();
    ConfigProg(std::string nombre);
    ~ConfigProg();
   
    // Asigna el archivo de configuración
    void setFile(std::string nombre);

    // Debuelve si usa Simulador
    bool usaSimulador();
    // Debuelve el nombre del archivo del cielo
    std::string getCielo();
    // Debuelve el nombre del archivo del piso
    std::string getPiso();

};

#endif

