#include "GestorRiesgos.h"
#include "SimuladorCalor.h"
#include "SimuladorLluvia.h"
#include "SimuladorSismo.h"
#include "ConsolaVisual.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>

GestorRiesgos::GestorRiesgos(const string& rutaDatos, const string& rutaReporte)
    : rutaArchivoDatos(rutaDatos), rutaArchivoReporte(rutaReporte), siguienteId(1) {
    string raiz = obtenerRutaRaizProyecto();
    asegurarDirectorio(raiz + "data");
    asegurarDirectorio(raiz + "reportes");
    cargarDesdeArchivo();
}

GestorRiesgos::~GestorRiesgos() {
    for (size_t i = 0; i < registros.size(); ++i) {
        delete registros[i];
    }
    registros.clear();
}

void GestorRiesgos::generarDatosInicialesPrueba() {
    registros.push_back(new SimuladorCalor(1, "Tacna Centro", 0, 26.5, 15, 10, 6));
    registros.push_back(new SimuladorLluvia(2, "Alto de la Alianza", 2, 1, 82, 85, 15));
    registros.push_back(new SimuladorSismo(3, "Gregorio Albarracin", 2, 1, 7.2, 35.0, 30.0, 3, 5.4));
    siguienteId = 4;
    guardarEnArchivo();
}

bool GestorRiesgos::cargarDesdeArchivo() {
    for (size_t i = 0; i < registros.size(); ++i) {
        delete registros[i];
    }
    registros.clear();
    siguienteId = 1;

    ifstream archivo(rutaArchivoDatos.c_str());
    if (!archivo.is_open()) {
        generarDatosInicialesPrueba();
        return false;
    }

    string linea;
    int maxId = 0;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        vector<string> tokens = dividirCadena(linea, '|');
        if (tokens.empty()) continue;

        SimuladorDesastre* obj = NULL;
        if (tokens[0] == "CALOR") {
            obj = SimuladorCalor::deserializar(tokens);
        } else if (tokens[0] == "LLUVIA") {
            obj = SimuladorLluvia::deserializar(tokens);
        } else if (tokens[0] == "SISMO") {
            obj = SimuladorSismo::deserializar(tokens);
        }

        if (obj != NULL) {
            registros.push_back(obj);
            if (obj->getId() > maxId) maxId = obj->getId();
        }
    }
    archivo.close();
    siguienteId = maxId + 1;
    return true;
}

bool GestorRiesgos::guardarEnArchivo() const {
    asegurarDirectorio(obtenerRutaRaizProyecto() + "data");
    ofstream archivo(rutaArchivoDatos.c_str());
    if (!archivo.is_open()) {
        return false;
    }
    for (size_t i = 0; i < registros.size(); ++i) {
        archivo << registros[i]->serializarArchivo() << "\n";
    }
    archivo.close();
    return true;
}

int GestorRiesgos::buscarIndicePorId(int id) const {
    for (size_t i = 0; i < registros.size(); ++i) {
        if (registros[i]->getId() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool GestorRiesgos::existeId(int id) const {
    return buscarIndicePorId(id) != -1;
}

bool GestorRiesgos::registrarSimulacion(SimuladorDesastre* nuevo) {
    if (nuevo == NULL) return false;

    for (size_t i = 0; i < registros.size(); ++i) {
        if (*registros[i] == *nuevo) {
            ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
            cout << "\n  [!] Ya existe un registro para '" << nuevo->getLocalidad()
                 << "' con el fenómeno " << nuevo->getTipoFenomeno()
                 << " (ID #" << registros[i]->getId() << ").\n";
            ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);

            if (leerConfirmacionSN("  ¿Desea sobrescribir el registro existente? (s/n): ")) {
                nuevo->setId(registros[i]->getId());
                delete registros[i];
                registros[i] = nuevo;
                guardarEnArchivo();
                return true;
            } else {
                delete nuevo;
                return false;
            }
        }
    }

    nuevo->setId(siguienteId++);
    registros.push_back(nuevo);
    guardarEnArchivo();
    return true;
}

void GestorRiesgos::listarSimulaciones() const {
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "=====================================================================================\n";
    cout << "  REGISTROS GUARDADOS DE EVALUACIÓN DE RIESGOS AMBIENTALES (Total: " << registros.size() << ")\n";
    cout << "=====================================================================================\n";

    if (registros.empty()) {
        ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
        cout << "  No hay evaluaciones registradas actualmente.\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
        return;
    }

    for (size_t i = 0; i < registros.size(); ++i) {
        int r = registros[i]->getNivelRiesgo();
        if (r == 3) ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
        else if (r == 2) ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
        else if (r == 1) ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
        else ConsolaVisual::fijarColor(ConsolaVisual::VERDE);

        cout << "  " << *registros[i] << "\n";
    }
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    cout << "-------------------------------------------------------------------------------------\n";
}

void GestorRiesgos::buscarSimulaciones() const {
    if (registros.empty()) {
        ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
        cout << "  No existen registros para buscar.\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
        esperarEnter("\nPresione ENTER para volver al menú principal...");
        return;
    }

    while (true) {
        ConsolaVisual::limpiarPantalla();
        ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
        cout << "=====================================================================\n";
        cout << "  BÚSQUEDA DE EVALUACIONES REGISTRADAS\n";
        cout << "=====================================================================\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
        cout << "  1. Buscar por ID exacto\n";
        cout << "  2. Buscar por nombre de localidad / sector\n";
        cout << "  3. Filtrar por tipo de fenómeno (CALOR, LLUVIA, SISMO)\n";
        cout << "  0. Volver al menú principal\n\n";

        int op = leerEntero("Seleccione opción (0-3): ", 0, 3);
        if (op == 0) return;

        int encontrados = 0;
        if (op == 1) {
            int idBuscado = leerEntero("Ingrese ID a buscar: ", 1, 9999);
            int idx = buscarIndicePorId(idBuscado);
            if (idx != -1) {
                ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
                cout << "\n  Resultado encontrado:\n  " << *registros[idx] << "\n";
                cout << "  Diagnóstico: " << registros[idx]->getDiagnostico() << "\n";
                encontrados = 1;
            }
        } else if (op == 2) {
            string texto = aMinusculas(leerTextoNoVacio("Ingrese texto de localidad a buscar: "));
            cout << "\n";
            for (size_t i = 0; i < registros.size(); ++i) {
                if (aMinusculas(registros[i]->getLocalidad()).find(texto) != string::npos) {
                    cout << "  " << *registros[i] << "\n";
                    encontrados++;
                }
            }
        } else {
            int tipo = leerEntero("Fenómeno (1=CALOR, 2=LLUVIA, 3=SISMO, 0=Cancelar): ", 0, 3);
            if (tipo == 0) continue;
            string filtro = (tipo == 1) ? "CALOR" : (tipo == 2 ? "LLUVIA" : "SISMO");
            cout << "\n";
            for (size_t i = 0; i < registros.size(); ++i) {
                if (registros[i]->getTipoFenomeno() == filtro) {
                    cout << "  " << *registros[i] << "\n";
                    encontrados++;
                }
            }
        }

        if (encontrados == 0) {
            ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
            cout << "\n  [!] No se encontraron registros que coincidan con el criterio.\n";
            ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
            if (!leerConfirmacionSN("  ¿Desea volver a intentarlo? (s = reintentar / n = volver al menú): ")) {
                return;
            }
        } else {
            ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
            cout << "\n  Total encontrados: " << encontrados << "\n";
            ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
            if (!leerConfirmacionSN("  ¿Desea realizar otra búsqueda? (s = sí / n = volver al menú): ")) {
                return;
            }
        }
    }
}

void GestorRiesgos::reproducirAnimacionPorId(int id) const {
    int idx = buscarIndicePorId(id);
    if (idx == -1) return;

    registros[idx]->calcularEscenario();
    registros[idx]->simularEnMatriz();
    registros[idx]->mostrarRecomendaciones();
}

bool GestorRiesgos::modificarSimulacion(int id) {
    int idx = buscarIndicePorId(id);
    if (idx == -1) return false;

    registros[idx]->editarParametros();
    guardarEnArchivo();

    ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
    cout << "\n  [OK] Registro actualizado y guardado en '" << rutaArchivoDatos << "'.\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);

    if (leerConfirmacionSN("  ¿Desea ejecutar la animación en matriz con los nuevos valores? (s/n): ")) {
        registros[idx]->simularEnMatriz();
        registros[idx]->mostrarRecomendaciones();
    }
    return true;
}

bool GestorRiesgos::eliminarSimulacion(int id) {
    int idx = buscarIndicePorId(id);
    if (idx == -1) return false;

    cout << "  Registro seleccionado: " << *registros[idx] << "\n";
    if (leerConfirmacionSN("  ¿Confirma eliminar permanentemente este registro? (s/n): ")) {
        delete registros[idx];
        registros.erase(registros.begin() + idx);
        guardarEnArchivo();
        ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
        cout << "  [OK] Registro eliminado y archivo actualizado.\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
        return true;
    }
    cout << "  Operación cancelada.\n";
    return false;
}

void GestorRiesgos::ordenarPorRiesgo() {
    for (size_t i = 0; i < registros.size(); ++i) {
        for (size_t j = 0; j + 1 < registros.size() - i; ++j) {
            if (*registros[j] < *registros[j + 1]) {
                swap(registros[j], registros[j + 1]);
            }
        }
    }
    guardarEnArchivo();
}

void GestorRiesgos::ordenarPorLocalidad() {
    for (size_t i = 0; i < registros.size(); ++i) {
        for (size_t j = 0; j + 1 < registros.size() - i; ++j) {
            if (aMinusculas(registros[j]->getLocalidad()) > aMinusculas(registros[j + 1]->getLocalidad())) {
                swap(registros[j], registros[j + 1]);
            }
        }
    }
    guardarEnArchivo();
}

bool GestorRiesgos::generarReporteTxt() const {
    asegurarDirectorio(obtenerRutaRaizProyecto() + "reportes");
    ofstream rep(rutaArchivoReporte.c_str());
    if (!rep.is_open()) {
        return false;
    }

    int totalCalor = 0, totalLluvia = 0, totalSismo = 0, criticos = 0;
    for (size_t i = 0; i < registros.size(); ++i) {
        if (registros[i]->getTipoFenomeno() == "CALOR") totalCalor++;
        else if (registros[i]->getTipoFenomeno() == "LLUVIA") totalLluvia++;
        else if (registros[i]->getTipoFenomeno() == "SISMO") totalSismo++;

        if (registros[i]->getNivelRiesgo() >= 3) criticos++;
    }

    rep << "=====================================================================================\n";
    rep << "          REPORTE CONSOLIDADO - SISTEMA DE GESTIÓN DE RIESGOS DE DESASTRES          \n";
    rep << "=====================================================================================\n\n";
    rep << "RESUMEN ESTADÍSTICO:\n";
    rep << "  - Total de evaluaciones registradas : " << registros.size() << "\n";
    rep << "  - Evaluaciones de Calor / UV        : " << totalCalor << "\n";
    rep << "  - Evaluaciones de Lluvia / Huaico   : " << totalLluvia << "\n";
    rep << "  - Evaluaciones Sísmicas             : " << totalSismo << "\n";
    rep << "  - Alertas de Nivel CRÍTICO          : " << criticos << "\n\n";
    rep << "DETALLE DE ZONAS EVALUADAS:\n";
    rep << "-------------------------------------------------------------------------------------\n";

    for (size_t i = 0; i < registros.size(); ++i) {
        rep << *registros[i] << "\n";
        rep << "   -> Diagnóstico: " << registros[i]->getDiagnostico() << "\n\n";
    }

    rep << "=====================================================================================\n";
    rep << "Archivo generado automáticamente por el Sistema de Gestión de Riesgos de Desastres.\n";
    rep.close();
    return true;
}

size_t GestorRiesgos::getCantidadRegistros() const {
    return registros.size();
}

string GestorRiesgos::getRutaArchivoDatos() const {
    return rutaArchivoDatos;
}

string GestorRiesgos::getRutaArchivoReporte() const {
    return rutaArchivoReporte;
}
