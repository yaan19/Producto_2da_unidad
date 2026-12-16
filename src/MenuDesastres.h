#ifndef MENU_DESASTRES_H
#define MENU_DESASTRES_H

#include "GestorRiesgos.h"

// Clase de interfaz de usuario asociada a GestorRiesgos
class MenuDesastres {
private:
    GestorRiesgos& gestor; // Asociación con el gestor de persistencia y simulaciones

    void mostrarPantallaInicio() const;
    void flujoNuevaSimulacion();

public:
    MenuDesastres(GestorRiesgos& g);
    void iniciar();
};

#endif
