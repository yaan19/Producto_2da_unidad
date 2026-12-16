#ifndef SIMULADOR_SISMO_H
#define SIMULADOR_SISMO_H

#include "SimuladorDesastre.h"

struct DatosSueloSismico {
    string nombre;
    string descripcion;
    double amplificacion;
};

struct DatosEdificacion {
    string nombre;
    string descripcion;
    int resistencia;
};

class SimuladorSismo : public SimuladorDesastre {
private:
    DatosSueloSismico suelos[3];
    DatosEdificacion construcciones[3];

    int tipoSuelo;
    int tipoConstruccion;
    double magnitudSimulada;
    double distanciaKm;
    double profundidadKm;

    int historialReciente;
    double magnitudPrevia;
    int porcentajeFatigaPrevia;

    double intensidadSuperficie;
    int intensidadMercalli;

    vector<vector<int> > saludEdificios;
    vector<vector<int> > resistenciaInicial;

    void inicializarTablas();
    void generarCiudadBase();

public:
    SimuladorSismo();
    SimuladorSismo(int id, const string& loc, int suelo, int construccion,
                   double mag, double dist, double prof, int hist, double magPrev);

    void pedirDatosUsuario();
    void editarParametros();
    void recalcularSilencioso();
    void calcularEscenario();
    void simularEnMatriz();
    void mostrarRecomendaciones() const;
    string serializarArchivo() const;
    string obtenerResumenDetalle() const;

    static SimuladorSismo* deserializar(const vector<string>& tokens);
};

#endif
