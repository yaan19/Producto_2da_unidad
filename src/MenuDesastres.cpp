#include "MenuDesastres.h"
#include "SimuladorCalor.h"
#include "SimuladorLluvia.h"
#include "SimuladorSismo.h"
#include "ConsolaVisual.h"
#include <iostream>

MenuDesastres::MenuDesastres(GestorRiesgos& g) : gestor(g) {}

void MenuDesastres::mostrarPantallaInicio() const {
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "=========================================================================\n";
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "               SISTEMA DE GESTIÓN DE RIESGOS DE DESASTRES                \n";
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "=========================================================================\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "  Registros almacenados en archivo: " << gestor.getCantidadRegistros()
         << " (" << gestor.getRutaArchivoDatos() << ")\n\n";

    ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
    cout << "    [1] Registrar nueva evaluación y simular en matriz\n";
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "    [2] Consultar / Listar todas las evaluaciones guardadas\n";
    cout << "    [3] Buscar evaluaciones (por ID, localidad o fenómeno)\n";
    ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
    cout << "    [4] Reproducir animación en matriz de un registro guardado\n";
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "    [5] Modificar parámetros de un registro existente\n";
    ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
    cout << "    [6] Eliminar un registro\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    cout << "    [7] Ordenar registros (por Nivel de Riesgo o por Localidad)\n";
    cout << "    [8] Generar reporte consolidado en archivo (.txt)\n";
    cout << "    [0] Guardar y salir del programa\n";
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "-------------------------------------------------------------------------\n";
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
}

void MenuDesastres::flujoNuevaSimulacion() {
    ConsolaVisual::limpiarPantalla();
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "=========================================================================\n";
    cout << "  SELECCIONE EL FENÓMENO AMBIENTAL A EVALUAR Y SIMULAR\n";
    cout << "=========================================================================\n\n";

    ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
    cout << "    [1] CALOR EXTREMO Y RADIACIÓN SOLAR\n";
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "    [2] LLUVIAS EXTREMAS E INUNDACIONES\n";
    ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
    cout << "    [3] MOVIMIENTOS TELÚRICOS / TERREMOTOS\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    cout << "    [0] Volver al menú principal\n\n";

    int tipo = leerEntero("  Seleccione tipo de fenómeno (0-3): ", 0, 3);
    if (tipo == 0) return;

    ConsolaVisual::limpiarPantalla();
    SimuladorDesastre* simulador = NULL;

    if (tipo == 1) simulador = new SimuladorCalor();
    else if (tipo == 2) simulador = new SimuladorLluvia();
    else if (tipo == 3) simulador = new SimuladorSismo();

    if (simulador != NULL) {
        simulador->pedirDatosUsuario();
        simulador->calcularEscenario();
        simulador->simularEnMatriz();
        simulador->mostrarRecomendaciones();

        if (gestor.registrarSimulacion(simulador)) {
            ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
            cout << "\n  [OK] Evaluación guardada permanentemente en '"
                 << gestor.getRutaArchivoDatos() << "'.\n";
            ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
        }
        esperarEnter("\nPresione ENTER para volver al menú principal...");
    }
}

void MenuDesastres::iniciar() {
    int opcion = -1;

    while (opcion != 0) {
        ConsolaVisual::limpiarPantalla();
        mostrarPantallaInicio();
        opcion = leerEntero("  Ingrese su opción (0-8): ", 0, 8);

        if (opcion == 0) {
            gestor.guardarEnArchivo();
            break;
        }

        ConsolaVisual::limpiarPantalla();
        switch (opcion) {
            case 1:
                flujoNuevaSimulacion();
                break;

            case 2:
                gestor.listarSimulaciones();
                esperarEnter("\nPresione ENTER para volver al menú principal...");
                break;

            case 3:
                gestor.buscarSimulaciones();
                break;

            case 4: {
                gestor.listarSimulaciones();
                if (gestor.getCantidadRegistros() == 0) {
                    esperarEnter("\nPresione ENTER para volver al menú principal...");
                    break;
                }
                while (true) {
                    int id = leerEntero("\nIngrese el ID del registro a simular en matriz (0 para volver al menú): ", 0, 9999);
                    if (id == 0) break;

                    if (gestor.existeId(id)) {
                        gestor.reproducirAnimacionPorId(id);
                        esperarEnter("\nPresione ENTER para volver al menú principal...");
                        break;
                    } else {
                        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
                        cout << "  [!] No existe ningún registro con ID #" << id << ".\n";
                        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
                        if (!leerConfirmacionSN("  ¿Desea volver a intentarlo? (s = reintentar / n = volver al menú): ")) {
                            break;
                        }
                    }
                }
                break;
            }

            case 5: {
                gestor.listarSimulaciones();
                if (gestor.getCantidadRegistros() == 0) {
                    esperarEnter("\nPresione ENTER para volver al menú principal...");
                    break;
                }
                while (true) {
                    int id = leerEntero("\nIngrese el ID del registro a modificar (0 para volver al menú): ", 0, 9999);
                    if (id == 0) break;

                    if (gestor.existeId(id)) {
                        gestor.modificarSimulacion(id);
                        esperarEnter("\nPresione ENTER para volver al menú principal...");
                        break;
                    } else {
                        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
                        cout << "  [!] No existe ningún registro con ID #" << id << ".\n";
                        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
                        if (!leerConfirmacionSN("  ¿Desea volver a intentarlo? (s = reintentar / n = volver al menú): ")) {
                            break;
                        }
                    }
                }
                break;
            }

            case 6: {
                gestor.listarSimulaciones();
                if (gestor.getCantidadRegistros() == 0) {
                    esperarEnter("\nPresione ENTER para volver al menú principal...");
                    break;
                }
                while (true) {
                    int id = leerEntero("\nIngrese el ID del registro a eliminar (0 para volver al menú): ", 0, 9999);
                    if (id == 0) break;

                    if (gestor.existeId(id)) {
                        gestor.eliminarSimulacion(id);
                        esperarEnter("\nPresione ENTER para volver al menú principal...");
                        break;
                    } else {
                        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
                        cout << "  [!] No existe ningún registro con ID #" << id << ".\n";
                        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
                        if (!leerConfirmacionSN("  ¿Desea volver a intentarlo? (s = reintentar / n = volver al menú): ")) {
                            break;
                        }
                    }
                }
                break;
            }

            case 7: {
                cout << "Ordenar registros guardados por:\n";
                cout << "  1. Nivel de Riesgo / Severidad (Crítico a Bajo)\n";
                cout << "  2. Nombre de Localidad (Alfabético A-Z)\n";
                cout << "  0. Volver al menú principal\n";
                int crit = leerEntero("Seleccione criterio (0-2): ", 0, 2);
                if (crit == 0) break;

                if (crit == 1) gestor.ordenarPorRiesgo();
                else gestor.ordenarPorLocalidad();
                cout << "\n";
                gestor.listarSimulaciones();
                esperarEnter("\nPresione ENTER para volver al menú principal...");
                break;
            }

            case 8: {
                if (gestor.generarReporteTxt()) {
                    ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
                    cout << "=====================================================================\n";
                    cout << "  [OK] REPORTE GENERADO EXITOSAMENTE\n";
                    cout << "  Ruta: " << gestor.getRutaArchivoReporte() << "\n";
                    cout << "=====================================================================\n";
                    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
                } else {
                    ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
                    cout << "  [!] Error al generar el archivo de reporte.\n";
                    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
                }
                esperarEnter("\nPresione ENTER para volver al menú principal...");
                break;
            }
        }
    }

    ConsolaVisual::limpiarPantalla();
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "=========================================================================\n";
    cout << "   Datos guardados. Gracias por usar el Sistema de Gestión de Riesgos.   \n";
    cout << "=========================================================================\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
}
