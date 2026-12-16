#include "ConsolaVisual.h"
#include "GestorRiesgos.h"
#include "MenuDesastres.h"
#include <cstdlib>
#include <ctime>

int main() {
    ConsolaVisual::configurarIdiomaConsola();
    srand(static_cast<unsigned int>(time(NULL)));

    string raiz = obtenerRutaRaizProyecto();

    // Composición: GestorRiesgos carga automáticamente "data/simulaciones.txt" en la raíz del repo
    GestorRiesgos gestor(raiz + "data/simulaciones.txt", raiz + "reportes/reporte_riesgos.txt");

    // Asociación: MenuDesastres opera sobre el gestor
    MenuDesastres menu(gestor);
    menu.iniciar();

    return 0;
}
