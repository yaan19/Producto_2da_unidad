#ifndef SIMULADOR_CALOR_H
#define SIMULADOR_CALOR_H

#include "SimuladorDesastre.h"

struct PerfilZonaTermica {
    string nombre;
    string descripcion;
    double uvMaximoRegion;
    double amplitudTermica;
    double bonoBochorno;
};

class SimuladorCalor : public SimuladorDesastre {
private:
    PerfilZonaTermica zonas[3];
    int tipoZona;
    double tempInicial;
    int nubosidadInicial;
    int horaInicio;
    int horasProyeccion;

    double tempMaximaDia;
    double tempMinimaDia;
    double sensacionMaximaDia;
    double uvMaximoDia;
    bool huboDespejeMatinal;

    double calcularFactorSolarHora(int hora) const;
    double calcularCurvaTermica24h(int hora) const;
    void calcularEstadoHora(int offset, double& tempHora, double& sensacionHora, double& uvHora, int& nubHora) const;

public:
    SimuladorCalor();
    SimuladorCalor(int id, const string& loc, int zona, double tempIni, int nubIni, int horaIni, int horasProy);

    void pedirDatosUsuario();
    void editarParametros();
    void recalcularSilencioso();
    void calcularEscenario();
    void simularEnMatriz();
    void mostrarRecomendaciones() const;
    string serializarArchivo() const;
    string obtenerResumenDetalle() const;

    static SimuladorCalor* deserializar(const vector<string>& tokens);
};

#endif
