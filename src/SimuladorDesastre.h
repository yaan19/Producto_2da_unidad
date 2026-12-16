#ifndef SIMULADOR_DESASTRE_H
#define SIMULADOR_DESASTRE_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Clase base abstracta para el modelado y evaluación de desastres naturales
class SimuladorDesastre {
protected:
    int idSimulacion;
    string localidad;
    string tipoFenomeno;
    int nivelRiesgo;        // 0: Bajo, 1: Moderado, 2: Alto, 3: Crítico
    double indicePrincipal; // Magnitud/Índice clave para ordenamiento y reporte
    string diagnostico;

    int filas;
    int columnas;
    vector<vector<char> > matriz;

public:
    SimuladorDesastre(int f = 12, int c = 30, const string& tipo = "GENERAL");
    virtual ~SimuladorDesastre() {}

    // Encapsulamiento: Getters y Setters
    int getId() const;
    void setId(int id);

    string getLocalidad() const;
    void setLocalidad(const string& loc);

    string getTipoFenomeno() const;
    int getNivelRiesgo() const;
    string getNivelRiesgoTexto() const;
    double getIndicePrincipal() const;
    string getDiagnostico() const;

    // Métodos virtuales puros (Polimorfismo)
    virtual void pedirDatosUsuario() = 0;
    virtual void editarParametros() = 0;
    virtual void recalcularSilencioso() = 0;
    virtual void calcularEscenario() = 0;
    virtual void simularEnMatriz() = 0;
    virtual void mostrarRecomendaciones() const = 0;
    virtual string serializarArchivo() const = 0;
    virtual string obtenerResumenDetalle() const = 0;

    // Sobrecarga de operadores con finalidad funcional
    bool operator==(const SimuladorDesastre& otro) const;
    bool operator<(const SimuladorDesastre& otro) const;
    friend ostream& operator<<(ostream& os, const SimuladorDesastre& sim);
};

#endif
