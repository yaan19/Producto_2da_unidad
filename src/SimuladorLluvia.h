#ifndef SIMULADOR_LLUVIA_H
#define SIMULADOR_LLUVIA_H

#include "SimuladorDesastre.h"
#include <string>
#include <vector>

struct DatosSueloHidrico {
    std::string nombre;
    std::string descripcion;
    double absorcionPorHora;
};

struct PerfilRelieve {
    std::string nombre;
    std::string descripcion;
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
    std::string textoIntensidadLluvia;
    std::string diagnostico;

    std::vector<int> alturaTerreno;
    std::vector<int> aguaAcumulada;
    int colCasa;
    bool casaInundada;
    bool alertaEscorrentiaLadera;

    void construirPerfilTopografico();

public:
    SimuladorLluvia();
    void pedirDatosUsuario() override;
    void calcularEscenario() override;
    void simularEnMatriz() override;
    void mostrarRecomendaciones() override;
};

#endif
