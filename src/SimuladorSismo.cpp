#include "SimuladorSismo.h"
#include "ConsolaVisual.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <algorithm>

void SimuladorSismo::inicializarTablas() {
    suelos[0].nombre = "Suelo Rocoso / Firme (Alta rigidez)";
    suelos[0].descripcion = "Cerro o roca sólida; transmite el sismo sin amplificarlo (menor sacudida).";
    suelos[0].amplificacion = 1.0;

    suelos[1].nombre = "Suelo Intermedio / Grava Compacta";
    suelos[1].descripcion = "Tierra firme y compacta común en ciudades; vibración moderada/normal.";
    suelos[1].amplificacion = 1.35;

    suelos[2].nombre = "Suelo Blando / Arenoso o Relleno";
    suelos[2].descripcion = "Arena suelta, humedad o relleno; amplifica las ondas como gelatina (mayor daño).";
    suelos[2].amplificacion = 1.85;

    construcciones[0].nombre = "Concreto Armado con Norma Sismorresistente";
    construcciones[0].descripcion = "Edificación moderna con columnas, vigas y planos técnicos; soporta sismos fuertes.";
    construcciones[0].resistencia = 100;

    construcciones[1].nombre = "Ladrillo / Albañilería sin refuerzo estructural";
    construcciones[1].descripcion = "Autoconstrucción o muros sin columnas adecuadas; puede agrietarse en sismos medios.";
    construcciones[1].resistencia = 60;

    construcciones[2].nombre = "Adobe / Quincha o Construcción Antigua";
    construcciones[2].descripcion = "Paredes de barro, madera o material antiguo; muy frágil ante movimientos bruscos.";
    construcciones[2].resistencia = 32;
}

SimuladorSismo::SimuladorSismo()
    : SimuladorDesastre(10, 32, "SISMO"), tipoSuelo(1), tipoConstruccion(0),
      magnitudSimulada(6.5), distanciaKm(40.0), profundidadKm(35.0),
      historialReciente(1), magnitudPrevia(0.0), porcentajeFatigaPrevia(0),
      intensidadSuperficie(0.0), intensidadMercalli(1) {
    inicializarTablas();
    saludEdificios.assign(filas, vector<int>(columnas, -1));
    resistenciaInicial.assign(filas, vector<int>(columnas, -1));
}

SimuladorSismo::SimuladorSismo(int id, const string& loc, int suelo, int construccion,
                               double mag, double dist, double prof, int hist, double magPrev)
    : SimuladorDesastre(10, 32, "SISMO") {
    inicializarTablas();
    saludEdificios.assign(filas, vector<int>(columnas, -1));
    resistenciaInicial.assign(filas, vector<int>(columnas, -1));

    idSimulacion = id;
    localidad = loc;
    tipoSuelo = max(0, min(2, suelo));
    tipoConstruccion = max(0, min(2, construccion));
    magnitudSimulada = mag;
    distanciaKm = dist;
    profundidadKm = prof;
    historialReciente = hist;
    magnitudPrevia = magPrev;
    recalcularSilencioso();
}

void SimuladorSismo::pedirDatosUsuario() {
    ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
    cout << "=================================================================\n";
    cout << "     CONFIGURACIÓN: MOVIMIENTOS TELÚRICOS / ANÁLISIS SÍSMICO     \n";
    cout << "=================================================================\n\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);

    localidad = leerTextoNoVacio("0) Nombre del distrito o localidad evaluada (ej. Gregorio Albarracín): ");

    cout << "\n1) Tipo de suelo donde se asienta su localidad:\n";
    for (int i = 0; i < 3; ++i) {
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "   " << (i + 1) << ". " << suelos[i].nombre << "\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
        cout << "      -> " << suelos[i].descripcion << "\n";
    }
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    tipoSuelo = leerEntero("   Seleccione suelo (1-3): ", 1, 3) - 1;

    cout << "\n2) Tipo de edificación predominante:\n";
    for (int i = 0; i < 3; ++i) {
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "   " << (i + 1) << ". " << construcciones[i].nombre << "\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
        cout << "      -> " << construcciones[i].descripcion << "\n";
    }
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    tipoConstruccion = leerEntero("   Seleccione construcción (1-3): ", 1, 3) - 1;

    cout << "\n3) Magnitud del sismo a simular en escala Mw (3.0 a 9.0):\n";
    magnitudSimulada = leerDecimal("   Ingrese magnitud Mw a simular: ", 3.0, 9.0);

    cout << "\n4) Distancia al epicentro o falla geológica en km (5 a 400):\n";
    distanciaKm = leerDecimal("   Ingrese distancia en km: ", 5.0, 400.0);

    cout << "\n5) Profundidad focal del sismo en km (10 a 300):\n";
    profundidadKm = leerDecimal("   Ingrese profundidad en km: ", 10.0, 300.0);

    cout << "\n6) Contexto de los últimos 3 a 6 meses (modificador de fatiga previa):\n";
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "   1. Sin movimientos perceptibles (0% fatiga previa)\n";
    cout << "   2. Temblores leves aislados (< 5.0 Mw)\n";
    cout << "   3. Un sismo moderado/fuerte o enjambre reciente (>= 5.0 Mw)\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    historialReciente = leerEntero("   Seleccione opción (1-3): ", 1, 3);

    if (historialReciente == 1) {
        magnitudPrevia = 0.0;
    } else if (historialReciente == 2) {
        magnitudPrevia = leerDecimal("   Ingrese Mw aproximado del último temblor leve (2.0 a 4.9): ", 2.0, 4.9);
    } else {
        magnitudPrevia = leerDecimal("   Ingrese Mw aproximado del último sismo fuerte (5.0 a 8.5): ", 5.0, 8.5);
    }
}

void SimuladorSismo::editarParametros() {
    ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
    cout << "\n--- EDITANDO EVALUACIÓN SÍSMICA [ID #" << idSimulacion << " - " << localidad << "] ---\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    cout << "Valores actuales -> Suelo: " << suelos[tipoSuelo].nombre
         << " | Magnitud: " << magnitudSimulada << " Mw | Dist: " << distanciaKm
         << " km | Prof: " << profundidadKm << " km\n\n";

    localidad = leerTextoNoVacio("Nueva localidad o distrito: ");
    tipoSuelo = leerEntero("Nuevo suelo (1=Rocoso, 2=Intermedio, 3=Blando): ", 1, 3) - 1;
    tipoConstruccion = leerEntero("Nueva edificación (1=Concreto, 2=Ladrillo s/refuerzo, 3=Adobe): ", 1, 3) - 1;
    magnitudSimulada = leerDecimal("Nueva magnitud Mw (3.0 a 9.0): ", 3.0, 9.0);
    distanciaKm = leerDecimal("Nueva distancia al epicentro km (5 a 400): ", 5.0, 400.0);
    profundidadKm = leerDecimal("Nueva profundidad focal km (10 a 300): ", 10.0, 300.0);
    historialReciente = leerEntero("Nuevo contexto 3-6m (1=Sin sismos, 2=Leves, 3=Fuerte): ", 1, 3);
    if (historialReciente == 1) magnitudPrevia = 0.0;
    else if (historialReciente == 2) magnitudPrevia = leerDecimal("Mw previo (2.0 a 4.9): ", 2.0, 4.9);
    else magnitudPrevia = leerDecimal("Mw previo (5.0 a 8.5): ", 5.0, 8.5);

    recalcularSilencioso();
}

void SimuladorSismo::generarCiudadBase() {
    int baseRes = construcciones[tipoConstruccion].resistencia;
    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            if (i % 2 == 1 && j % 3 == 1) {
                int variacion = (rand() % 31) - 15;
                int resNominal = max(15, baseRes + (baseRes * variacion) / 100);
                resistenciaInicial[i][j] = resNominal;
                saludEdificios[i][j] = max(10, (resNominal * (100 - porcentajeFatigaPrevia)) / 100);
            } else {
                resistenciaInicial[i][j] = -1;
                saludEdificios[i][j] = -1;
            }
        }
    }
}

void SimuladorSismo::recalcularSilencioso() {
    double distHipocentral = sqrt(distanciaKm * distanciaKm + profundidadKm * profundidadKm);
    double factorAtenuacion = 1.05 / (1.0 + (distHipocentral / 135.0));

    if (historialReciente == 1) {
        porcentajeFatigaPrevia = 0;
    } else if (historialReciente == 2) {
        porcentajeFatigaPrevia = max(1, min(5, static_cast<int>(round((magnitudPrevia - 1.5) * 1.4))));
    } else {
        porcentajeFatigaPrevia = max(6, min(18, static_cast<int>(round(6.0 + (magnitudPrevia - 5.0) * 3.4))));
    }

    intensidadSuperficie = magnitudSimulada * factorAtenuacion * suelos[tipoSuelo].amplificacion;
    if (intensidadSuperficie > 9.5) intensidadSuperficie = 9.5;

    intensidadMercalli = min(10, max(1, static_cast<int>(round(intensidadSuperficie * 1.15))));

    if (intensidadSuperficie < 3.6) {
        nivelRiesgo = 0;
        diagnostico = "TEMBLOR IMPERCEPTIBLE O MUY LEVE: Onda disipada por gran distancia/profundidad.";
    } else if (intensidadSuperficie < 5.3) {
        nivelRiesgo = 1;
        diagnostico = "TEMBLOR LEVE A MODERADO: Sacudida perceptible sin daños estructurales.";
    } else if (intensidadSuperficie < 7.0) {
        nivelRiesgo = 2;
        diagnostico = "SISMO FUERTE: Ondas amplificadas por cercanía/suelo; agrietamiento en muros vulnerables.";
    } else {
        nivelRiesgo = 3;
        diagnostico = "TERREMOTO DESTRUCTIVO: Epicentro cercano/superficial y alta aceleración del suelo.";
    }

    indicePrincipal = magnitudSimulada;
}

void SimuladorSismo::calcularEscenario() {
    recalcularSilencioso();
    double distHipocentral = sqrt(distanciaKm * distanciaKm + profundidadKm * profundidadKm);

    ConsolaVisual::limpiarPantalla();
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "=== EVALUACIÓN GEOTÉCNICA Y SÍSMICA: " << localidad << " ===\n\n";
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "  Magnitud Simulada     : " << fixed << setprecision(1) << magnitudSimulada << " Mw (Distancia hipocentral: " << distHipocentral << " km)\n";
    cout << "  Suelo / Amplificación : " << suelos[tipoSuelo].nombre << " (x" << fixed << setprecision(2) << suelos[tipoSuelo].amplificacion << ")\n";
    if (historialReciente == 1) {
        cout << "  Contexto 3 a 6 meses  : Sin sismos perceptibles (Fatiga estructural previa: 0%)\n";
    } else {
        cout << "  Contexto 3 a 6 meses  : Último evento ~" << fixed << setprecision(1) << magnitudPrevia
             << " Mw (Fatiga estructural previa: -" << porcentajeFatigaPrevia << "%)\n";
    }
    cout << "  Intensidad Superficie : " << fixed << setprecision(1) << intensidadSuperficie << " | Escala Mercalli: Grado " << intensidadMercalli << "/X\n";
    ConsolaVisual::fijarColor(nivelRiesgo >= 2 ? ConsolaVisual::ROJO : ConsolaVisual::AMARILLO);
    cout << "  Resultado             : " << diagnostico << "\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    esperarEnter("\nPresione ENTER para iniciar la animación en matriz...");
}

void SimuladorSismo::simularEnMatriz() {
    generarCiudadBase();

    ConsolaVisual::limpiarPantalla();
    ConsolaVisual::ocultarCursor(true);

    int duracionSegundos = 27;
    int totalPasos = columnas + 2;

    ostringstream ssContexto;
    if (historialReciente == 1) {
        ssContexto << "3-6m: Sin sismos (0% fatiga)";
    } else {
        ssContexto << "3-6m: Últ. " << fixed << setprecision(1) << magnitudPrevia
                   << " Mw (-" << porcentajeFatigaPrevia << "% res.)";
    }
    string textoHistorial = ssContexto.str();

    for (int frenteOndaS = 0; frenteOndaS <= totalPasos; ++frenteOndaS) {
        int seg = (frenteOndaS * duracionSegundos) / totalPasos;
        int frenteOndaP = frenteOndaS + 5;

        int intactos = 0, agrietados = 0, colapsados = 0;

        for (int i = 0; i < filas; ++i) {
            for (int j = 0; j < columnas; ++j) {
                if (saludEdificios[i][j] != -1) {
                    if (nivelRiesgo >= 1 && j == frenteOndaS) {
                        double atenuacionCiudad = 1.0 - (0.18 * j / columnas);
                        double factorLocal = 0.80 + (rand() % 41) / 100.0;
                        int dano = static_cast<int>((intensidadSuperficie - 2.5) * 11.5 * suelos[tipoSuelo].amplificacion * atenuacionCiudad * factorLocal);
                        if (dano < 2) dano = 2;
                        saludEdificios[i][j] = max(0, saludEdificios[i][j] - dano);
                    }

                    if (saludEdificios[i][j] == 0) colapsados++;
                    else if (saludEdificios[i][j] < (resistenciaInicial[i][j] * 55) / 100) agrietados++;
                    else intactos++;
                }
            }
        }

        ConsolaVisual::moverCursorInicio();
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "=====================================================================\n";
        cout << "  SIMULACIÓN SÍSMICA (" << localidad << ") | TIEMPO: ";
        ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
        cout << "T+" << setw(2) << seg << "s";
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "/" << duracionSegundos << "s   \n";
        cout << "=====================================================================\n";

        ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
        cout << "  [DATOS INGRESADOS] Suelo: " << suelos[tipoSuelo].nombre << "        \n";
        cout << "                     Edificación: " << construcciones[tipoConstruccion].nombre << "\n";
        cout << "                     Simulacro: " << fixed << setprecision(1) << magnitudSimulada
             << " Mw | Dist.: " << distanciaKm << " km | Prof.: " << profundidadKm << " km   \n";
        cout << "                     Contexto: " << textoHistorial << "                \n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
        cout << "  -------------------------------------------------------------------\n";

        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "  Intactos [H]: " << setw(2) << intactos << "  |  "
             << "Agrietados [/]: " << setw(2) << agrietados << "  |  "
             << "Colapsados [X]: " << setw(2) << colapsados << "        \n";

        cout << "  Sismógrafo    : [";
        int amplitudVis = (nivelRiesgo == 0) ? 1 : (frenteOndaS < totalPasos ? nivelRiesgo * 6 : 2);
        ConsolaVisual::fijarColor(nivelRiesgo >= 2 ? ConsolaVisual::ROJO : ConsolaVisual::CIAN);
        for (int s = 0; s < 20; ++s) {
            if (abs(s - 10) <= amplitudVis && ((s + frenteOndaS) % 2 == 0)) cout << "^";
            else cout << "-";
        }
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "]          \n";

        cout << "  +----------------------------------------------------------------+\n";
        for (int i = 0; i < filas; ++i) {
            ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
            cout << "  |";
            for (int j = 0; j < columnas; ++j) {
                bool enOndaS = (nivelRiesgo >= 1) && (abs(j - frenteOndaS) <= 1);
                bool enOndaP = (nivelRiesgo >= 1) && (j == frenteOndaP);

                if (saludEdificios[i][j] != -1) {
                    if (saludEdificios[i][j] == 0) {
                        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
                        cout << "X ";
                    } else if (saludEdificios[i][j] < (resistenciaInicial[i][j] * 55) / 100) {
                        ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
                        cout << "/ ";
                    } else {
                        ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
                        cout << "H ";
                    }
                } else if (enOndaS) {
                    ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
                    cout << "} ";
                } else if (enOndaP) {
                    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
                    cout << ") ";
                } else if (i % 2 == 0) {
                    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
                    cout << "= ";
                } else {
                    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
                    cout << ". ";
                }
            }
            ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
            cout << "|\n";
        }
        cout << "  +----------------------------------------------------------------+\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
        cout << "  Leyenda: [H] Intacto  [/] Agrietado  [X] Colapsado  ) Onda P  } Onda S  = Calle\n";

        ConsolaVisual::pausarMs(200);
    }

    ConsolaVisual::ocultarCursor(false);
}

void SimuladorSismo::mostrarRecomendaciones() const {
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "\n=====================================================================\n";
    cout << "  PLAN DE ACCIÓN DE DEFENSA CIVIL PARA: " << localidad << "\n";
    cout << "=====================================================================\n";
    if (nivelRiesgo == 0) {
        ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
        cout << "  * Sin temblor perceptible: Mantenga lista su mochila de emergencia.\n";
    } else if (nivelRiesgo == 1) {
        ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
        cout << "  * Temblor moderado: Conserve la calma, aléjese de ventanas y objetos sueltos.\n";
    } else if (nivelRiesgo == 2) {
        ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
        cout << "  * Sismo fuerte: Ubíquese en zonas seguras internas (columnas/vigas).\n";
        cout << "  * Revise grietas en muros de " << construcciones[tipoConstruccion].nombre << ".\n";
    } else {
        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
        cout << "  * TERREMOTO SEVERO: Evacúe de inmediato hacia zonas abiertas lejos de cables.\n";
        cout << "  * El " << suelos[tipoSuelo].nombre << " amplifica réplicas; no reingrese a edificios dañados.\n";
    }
    if (historialReciente == 3) {
        ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
        cout << "  * Nota por historial reciente (~" << fixed << setprecision(1) << magnitudPrevia
             << " Mw): Evalúe daños acumulativos en columnas y muros ya fatigados.\n";
    }
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
}

string SimuladorSismo::serializarArchivo() const {
    ostringstream ss;
    ss << "SISMO|" << idSimulacion << "|" << localidad << "|"
       << tipoSuelo << "|" << tipoConstruccion << "|" << magnitudSimulada << "|"
       << distanciaKm << "|" << profundidadKm << "|" << historialReciente << "|"
       << magnitudPrevia;
    return ss.str();
}

string SimuladorSismo::obtenerResumenDetalle() const {
    ostringstream ss;
    ss << fixed << setprecision(1)
       << "Mag: " << magnitudSimulada << " Mw | Mercalli: " << intensidadMercalli << "/X (" << distanciaKm << " km)";
    return ss.str();
}

SimuladorSismo* SimuladorSismo::deserializar(const vector<string>& tokens) {
    if (tokens.size() < 10) return NULL;
    int id = textoAEntero(tokens[1]);
    string loc = tokens[2];
    int suelo = textoAEntero(tokens[3]);
    int constTipo = textoAEntero(tokens[4]);
    double mag = textoADecimal(tokens[5]);
    double dist = textoADecimal(tokens[6]);
    double prof = textoADecimal(tokens[7]);
    int hist = textoAEntero(tokens[8]);
    double magPrev = textoADecimal(tokens[9]);
    return new SimuladorSismo(id, loc, suelo, constTipo, mag, dist, prof, hist, magPrev);
}
