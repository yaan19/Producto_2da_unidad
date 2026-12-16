#include "SimuladorDesastre.h"
#include "ConsolaVisual.h"
#include <iomanip>
#include <sstream>

SimuladorDesastre::SimuladorDesastre(int f, int c, const string& tipo)
    : idSimulacion(0), localidad("Sin especificar"), tipoFenomeno(tipo),
      nivelRiesgo(0), indicePrincipal(0.0), diagnostico("Pendiente"),
      filas(f), columnas(c) {
    matriz.assign(filas, vector<char>(columnas, ' '));
}

int SimuladorDesastre::getId() const { return idSimulacion; }
void SimuladorDesastre::setId(int id) { idSimulacion = id; }

string SimuladorDesastre::getLocalidad() const { return localidad; }
void SimuladorDesastre::setLocalidad(const string& loc) { localidad = loc; }

string SimuladorDesastre::getTipoFenomeno() const { return tipoFenomeno; }
int SimuladorDesastre::getNivelRiesgo() const { return nivelRiesgo; }

string SimuladorDesastre::getNivelRiesgoTexto() const {
    switch (nivelRiesgo) {
        case 0: return "BAJO";
        case 1: return "MODERADO";
        case 2: return "ALTO";
        default: return "CRITICO";
    }
}

double SimuladorDesastre::getIndicePrincipal() const { return indicePrincipal; }
string SimuladorDesastre::getDiagnostico() const { return diagnostico; }

// Evita duplicados por ID o por misma localidad + mismo fenómeno
bool SimuladorDesastre::operator==(const SimuladorDesastre& otro) const {
    if (idSimulacion != 0 && otro.idSimulacion != 0 && idSimulacion == otro.idSimulacion) {
        return true;
    }
    return (aMinusculas(localidad) == aMinusculas(otro.localidad)) &&
           (tipoFenomeno == otro.tipoFenomeno);
}

// Permite ordenar por nivel de riesgo e índice de severidad
bool SimuladorDesastre::operator<(const SimuladorDesastre& otro) const {
    if (nivelRiesgo != otro.nivelRiesgo) {
        return nivelRiesgo < otro.nivelRiesgo;
    }
    return indicePrincipal < otro.indicePrincipal;
}

// Imprime ficha resumida en consola y reportes .txt con ID limpio (1, 2, 3, 4...)
ostream& operator<<(ostream& os, const SimuladorDesastre& sim) {
    ostringstream ssId;
    ssId << "[ID #" << sim.idSimulacion << "]";

    os << left << setfill(' ')
       << setw(9) << ssId.str() << " "
       << setw(20) << sim.localidad.substr(0, 20) << " | "
       << setw(6) << sim.tipoFenomeno << " | "
       << "Riesgo: " << setw(8) << sim.getNivelRiesgoTexto() << " | "
       << sim.obtenerResumenDetalle()
       << right;
    return os;
}
