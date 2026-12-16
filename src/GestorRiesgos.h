#ifndef GESTOR_RIESGOS_H
#define GESTOR_RIESGOS_H

#include "SimuladorDesastre.h"
#include <vector>
#include <string>

using namespace std;

class GestorRiesgos {
private:
    vector<SimuladorDesastre*> registros;
    string rutaArchivoDatos;
    string rutaArchivoReporte;
    int siguienteId;

    void generarDatosInicialesPrueba();
    int buscarIndicePorId(int id) const;

public:
    GestorRiesgos(const string& rutaDatos = "../data/simulaciones.txt",
                  const string& rutaReporte = "../reportes/reporte_riesgos.txt");
    ~GestorRiesgos();

    bool cargarDesdeArchivo();
    bool guardarEnArchivo() const;
    bool generarReporteTxt() const;

    bool existeId(int id) const;
    bool registrarSimulacion(SimuladorDesastre* nuevo);
    void listarSimulaciones() const;
    void buscarSimulaciones() const;
    void reproducirAnimacionPorId(int id) const;
    bool modificarSimulacion(int id);
    bool eliminarSimulacion(int id);
    void ordenarPorRiesgo();
    void ordenarPorLocalidad();

    size_t getCantidadRegistros() const;
    string getRutaArchivoDatos() const;
    string getRutaArchivoReporte() const;
};

#endif
