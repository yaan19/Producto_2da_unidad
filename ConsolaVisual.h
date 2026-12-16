#ifndef CONSOLA_VISUAL_H
#define CONSOLA_VISUAL_H

#include <string>
#include <vector>

using namespace std;

class ConsolaVisual {
public:
    enum Color {
        GRIS_CLARO = 7,
        GRIS_OSCURO = 8,
        AZUL = 9,
        VERDE = 10,
        CIAN = 11,
        ROJO = 12,
        AMARILLO = 14,
        BLANCO = 15,
        MARRON = 6
    };

    static void configurarIdiomaConsola();
    static void limpiarPantalla();
    static void moverCursorInicio();
    static void ocultarCursor(bool ocultar);
    static void fijarColor(int color);
    static void pausarMs(int ms);
};

// Funciones utilitarias de entrada, formato y rutas
string formatearHora(int hora24);
int leerEntero(const string& mensaje, int minVal, int maxVal);
double leerDecimal(const string& mensaje, double minVal, double maxVal);
string leerTextoNoVacio(const string& mensaje);
bool leerConfirmacionSN(const string& mensaje);
void esperarEnter(const string& mensaje = "\nPresione ENTER para continuar...");
bool existeDirectorio(const string& ruta);
void asegurarDirectorio(const string& ruta);
string obtenerRutaRaizProyecto();
string aMinusculas(const string& texto);
vector<string> dividirCadena(const string& linea, char delimitador);
int textoAEntero(const string& s, int defecto = 0);
double textoADecimal(const string& s, double defecto = 0.0);

#endif
