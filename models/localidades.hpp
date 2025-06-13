#include <iostream>
#include <string>

using namespace std;

struct Centroide {
    double lat;
    double lon;
};

struct Departamento {
    string id;
    string nombre;
};

struct Localidad {
    string categoria;
    Centroide centroide;
    Departamento departamento;
    string fuente;
    string id;
    Departamento localidad_sensal;
    Departamento municipio;
    string nombre;
    Departamento provincia;
};