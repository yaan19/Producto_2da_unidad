#ifndef SIMULADOR_LLUVIA_H
#define SIMULADOR_LLUVIA_H

#include "SimuladorDesastre.h"

struct DatosSueloHidrico {
    string nombre;
    string descripcion;
    double absorcionPorHora;
};

struct PerfilRelieve {
    string nombre;
    string descripcion;
};

class SimuladorLluvia : public SimuladorDesastre {
private:
    DatosSueloHidrico suelos[4];
    PerfilRelieve relieves[4];

    int tipoSuelo;
    int tipoRelieve;
    int humedad;
    int nubosidad;
    int horaInicio;

    int probLluvia;
    int nivelLluvia;
    double indiceInundacion;
    string textoIntensidadLluvia;

    vector<int> alturaTerreno;
    vector<int> aguaAcumulada;
    int colCasa;
    bool casaInundada;
    bool alertaEscorrentiaLadera;

    void inicializarTablas();
    void construirPerfilTopografico();

public:
    SimuladorLluvia();
    SimuladorLluvia(int id, const string& loc, int suelo, int relieve, int hum, int nub, int horaIni);

    void pedirDatosUsuario();
    void editarParametros();
    void recalcularSilencioso();
    void calcularEscenario();
    void simularEnMatriz();
    void mostrarRecomendaciones() const;
    string serializarArchivo() const;
    string obtenerResumenDetalle() const;

    static SimuladorLluvia* deserializar(const vector<string>& tokens);
};

#endif
