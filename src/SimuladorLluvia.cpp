#include "SimuladorLluvia.h"
#include "ConsolaVisual.h"
#include "Utilidades.h"
#include <iostream>
#include <cstdlib>
#include <algorithm>

using namespace std;

SimuladorLluvia::SimuladorLluvia() : SimuladorDesastre(12, 32) {
    suelos[0].nombre = "Suelo Arenoso";
    suelos[0].descripcion = "Arena o tierra suelta; filtra el agua muy rápido y casi no forma charcos.";
    suelos[0].absorcionPorHora = 0.82;

    suelos[1].nombre = "Suelo Agrícola / Tierra Natural";
    suelos[1].descripcion = "Tierra de jardín, parque o chacra; absorbe parte del agua de forma moderada.";
    suelos[1].absorcionPorHora = 0.50;

    suelos[2].nombre = "Suelo Arcilloso";
    suelos[2].descripcion = "Tierra compacta o barro pesado; drena muy lento y tiende a empozarse.";
    suelos[2].absorcionPorHora = 0.20;

    suelos[3].nombre = "Zona Urbana / Asfaltada";
    suelos[3].descripcion = "Pistas, veredas y cemento; el agua no se filtra y corre por la superficie.";
    suelos[3].absorcionPorHora = 0.05;

    relieves[0].nombre = "Zona Alta / Colina";
    relieves[0].descripcion = "Su vivienda está en parte alta; el agua escurre hacia los costados.";

    relieves[1].nombre = "Ladera / Pendiente Inclinada";
    relieves[1].descripcion = "Terreno inclinado (cerro o bajada) donde el agua corre hacia abajo.";

    relieves[2].nombre = "Terreno Plano / Valle Abierto";
    relieves[2].descripcion = "Sin inclinación; el agua no corre y depende solo de que el suelo la absorba.";

    relieves[3].nombre = "Cuenca Baja / Hondonada o Quebrada";
    relieves[3].descripcion = "Zona hundida o parte baja donde se junta toda el agua de las zonas altas.";

    alturaTerreno.assign(columnas, 2);
    aguaAcumulada.assign(columnas, 0);
    casaInundada = false;
    alertaEscorrentiaLadera = false;
}

void SimuladorLluvia::pedirDatosUsuario() {
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "=================================================================\n";
    cout << "       CONFIGURACIÓN: LLUVIAS Y RIESGO DE INUNDACIÓN ZONAL       \n";
    cout << "=================================================================\n\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);

    cout << "1) Tipo de suelo predominante en su zona:\n";
    for (int i = 0; i < 4; ++i) {
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "   " << (i + 1) << ". " << suelos[i].nombre << "\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
        cout << "      -> " << suelos[i].descripcion << "\n";
    }
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    tipoSuelo = leerEntero("   Seleccione suelo (1-4): ", 1, 4) - 1;

    cout << "\n2) Defina la forma o relieve de su terreno:\n";
    for (int i = 0; i < 4; ++i) {
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "   " << (i + 1) << ". " << relieves[i].nombre << "\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
        cout << "      -> " << relieves[i].descripcion << "\n";
    }
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    tipoRelieve = leerEntero("   Seleccione relieve (1-4): ", 1, 4) - 1;

    cout << "\n3) Humedad relativa del ambiente (10% a 100%):\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "   [Guía: <40% = aire seco | 50-70% = normal | >80% = aire muy cargado/bochornoso]\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    humedad = leerEntero("   Ingrese porcentaje de humedad: ", 10, 100);

    cout << "\n4) Nubosidad oscura en el cielo (0% a 100%):\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "   [Guía: Cantidad de nubes grises/cargadas. >70% indica alta probabilidad de lluvia]\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    nubosidad = leerEntero("   Ingrese porcentaje de nubes oscuras: ", 0, 100);

    cout << "\n5) Hora actual de inicio del pronóstico (0 a 23h):\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "   [Guía: Formato 24h (ej. 15 = 03:00 PM). Se simularán las próximas 8 horas de lluvia]\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    horaInicio = leerEntero("   Ingrese hora actual: ", 0, 23);
}

void SimuladorLluvia::construirPerfilTopografico() {
    for (int j = 0; j < columnas; ++j) {
        aguaAcumulada[j] = 0;
        if (tipoRelieve == 0) {
            int distCentro = abs(j - columnas / 2);
            alturaTerreno[j] = max(1, 6 - distCentro / 3);
            colCasa = columnas / 2;
        } else if (tipoRelieve == 1) {
            alturaTerreno[j] = max(1, 6 - (j * 5) / columnas);
            colCasa = columnas / 2;
        } else if (tipoRelieve == 2) {
            alturaTerreno[j] = 2;
            colCasa = columnas / 2;
        } else {
            int distCentro = abs(j - columnas / 2);
            alturaTerreno[j] = min(6, 1 + distCentro / 3);
            colCasa = columnas / 2;
        }
    }
}

void SimuladorLluvia::calcularEscenario() {
    probLluvia = static_cast<int>(humedad * 0.50 + nubosidad * 0.50);
    if (probLluvia > 99) probLluvia = 99;
    if (probLluvia < 5) probLluvia = 5;

    if (probLluvia < 35) {
        nivelLluvia = 0;
        textoIntensidadLluvia = "Sin lluvia / Llovizna aislada";
    } else if (probLluvia < 58) {
        nivelLluvia = 1;
        textoIntensidadLluvia = "Lluvia moderada";
    } else if (probLluvia < 78) {
        nivelLluvia = 2;
        textoIntensidadLluvia = "Lluvia fuerte";
    } else {
        nivelLluvia = 3;
        textoIntensidadLluvia = "Tormenta intensa";
    }

    double factorRelieve = (tipoRelieve == 3) ? 1.50 : (tipoRelieve == 2) ? 1.15 : (tipoRelieve == 1) ? 1.00 : 0.65;
    double indiceInundacion = (nivelLluvia / 3.0) * (1.20 - suelos[tipoSuelo].absorcionPorHora) * factorRelieve;

    construirPerfilTopografico();
    casaInundada = false;

    alertaEscorrentiaLadera = (tipoRelieve == 1) &&
        ((nivelLluvia >= 2 && (tipoSuelo == 1 || tipoSuelo == 2 || tipoSuelo == 3)) || nivelLluvia == 3);

    if (nivelLluvia == 0) {
        diagnostico = "SIN RIESGO HÍDRICO: Precipitación mínima o nula; terreno seco.";
    } else if (alertaEscorrentiaLadera) {
        diagnostico = "PELIGRO DE ESCORRENTÍA / HUAICO: Corrientes rápidas bajando por la pendiente.";
    } else if (indiceInundacion >= 0.72) {
        diagnostico = "RIESGO CRÍTICO DE INUNDACIÓN: El suelo y relieve acumularán agua en su vivienda.";
    } else if (indiceInundacion >= 0.42) {
        diagnostico = "PRECAUCIÓN POR ANIEGOS: Lluvia significativa con encharcamiento parcial.";
    } else {
        diagnostico = "DRENAJE FAVORABLE: La pendiente o filtración del suelo evitan inundación.";
    }

    ConsolaVisual::limpiarPantalla();
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "=== BOLETÍN HIDROMETEOROLÓGICO PREVIO ===\n\n";
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "  Probabilidad de lluvia : " << probLluvia << "% (" << textoIntensidadLluvia << ")\n";
    cout << "  Tipo de suelo          : " << suelos[tipoSuelo].nombre << "\n";
    cout << "  Relieve configurado    : " << relieves[tipoRelieve].nombre << "\n";
    ConsolaVisual::fijarColor((indiceInundacion >= 0.72 || alertaEscorrentiaLadera) ? ConsolaVisual::ROJO : ConsolaVisual::AMARILLO);
    cout << "  Aviso previo           : " << diagnostico << "\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    esperarEnter();
}

void SimuladorLluvia::simularEnMatriz() {
    ConsolaVisual::limpiarPantalla();
    ConsolaVisual::ocultarCursor(true);

    int horasSimular = 8;
    int aporteBase = (nivelLluvia == 0) ? 0 : (nivelLluvia == 1) ? 1 : (nivelLluvia == 2) ? 2 : 3;

    for (int h = 0; h <= horasSimular; ++h) {
        int horaActual = (horaInicio + h) % 24;

        for (int j = 0; j < columnas; ++j) {
            int aporte = (nivelLluvia == 0) ? ((rand() % 100 < 15) ? 1 : 0) : (aporteBase + (rand() % 2));
            aguaAcumulada[j] += aporte;

            int probAbsorcion = static_cast<int>(suelos[tipoSuelo].absorcionPorHora * 100);
            int vecesAbsorbe = (tipoSuelo == 0) ? 3 : (tipoSuelo == 1) ? 2 : 1;
            for (int a = 0; a < vecesAbsorbe; ++a) {
                if (aguaAcumulada[j] > 0 && (rand() % 100) < probAbsorcion) {
                    aguaAcumulada[j]--;
                }
            }
        }

        for (int pasoFlujo = 0; pasoFlujo < 12; ++pasoFlujo) {
            for (int j = 0; j < columnas; ++j) {
                if (aguaAcumulada[j] > 0) {
                    int nivelTotal = alturaTerreno[j] * 2 + aguaAcumulada[j];
                    if (j > 0 && alturaTerreno[j - 1] * 2 + aguaAcumulada[j - 1] + 1 < nivelTotal) {
                        aguaAcumulada[j]--;
                        aguaAcumulada[j - 1]++;
                    } else if (j + 1 < columnas && alturaTerreno[j + 1] * 2 + aguaAcumulada[j + 1] + 1 < nivelTotal) {
                        aguaAcumulada[j]--;
                        aguaAcumulada[j + 1]++;
                    }
                }
            }

            if (tipoRelieve == 0) {
                if (aguaAcumulada[0] > 0) aguaAcumulada[0]--;
                if (aguaAcumulada[columnas - 1] > 0) aguaAcumulada[columnas - 1]--;
            } else if (tipoRelieve == 1) {
                if (aguaAcumulada[columnas - 1] > 0) aguaAcumulada[columnas - 1]--;
            }
        }

        int laminaAguaCasa = aguaAcumulada[colCasa] / 2;
        if (laminaAguaCasa >= 2) casaInundada = true;

        for (int i = 0; i < filas; ++i)
            for (int j = 0; j < columnas; ++j)
                matriz[i][j] = ' ';

        for (int j = 0; j < columnas; ++j) {
            if ((j + h) % 4 != 0 || nivelLluvia >= 2) {
                matriz[0][j] = '=';
                if (nivelLluvia >= 1 && (j % 2 == 0)) matriz[1][j] = '~';
            }
        }

        for (int j = 0; j < columnas; ++j) {
            if ((j + h) % (nivelLluvia == 0 ? 7 : (nivelLluvia == 1 ? 4 : (nivelLluvia == 2 ? 2 : 1))) == 0) {
                for (int i = 2; i < filas - alturaTerreno[j]; ++i) {
                    if (i % 2 == h % 2) matriz[i][j] = (nivelLluvia >= 2) ? '|' : '\'';
                }
            }
        }

        for (int j = 0; j < columnas; ++j) {
            int filasTierra = alturaTerreno[j];
            int maxAguaVisible = max(0, filas - 3 - filasTierra);
            int filasAgua = min(maxAguaVisible, aguaAcumulada[j] / 2);

            for (int k = 0; k < filasTierra; ++k) {
                matriz[filas - 1 - k][j] = '#';
            }
            for (int w = 0; w < filasAgua; ++w) {
                int filaW = filas - 1 - filasTierra - w;
                if (filaW >= 2) matriz[filaW][j] = (filasAgua >= 2) ? 'W' : '~';
            }
        }

        int filaCasa = filas - 1 - alturaTerreno[colCasa];
        if (filaCasa >= 2 && colCasa > 0 && colCasa < columnas - 1) {
            matriz[filaCasa][colCasa - 1] = '[';
            matriz[filaCasa][colCasa] = casaInundada ? '!' : 'H';
            matriz[filaCasa][colCasa + 1] = ']';
        }

        ConsolaVisual::moverCursorInicio();
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "=====================================================================\n";
        cout << "  SIMULACIÓN HIDROLÓGICA POR RELIEVE  |  HORA: ";
        ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
        cout << formatearHora(horaActual);
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "  (+" << h << "h de " << horasSimular << "h)   \n";
        cout << "=====================================================================\n";

        ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
        cout << "  [DATOS INGRESADOS] Suelo: " << suelos[tipoSuelo].nombre << "          \n";
        cout << "                     Relieve: " << relieves[tipoRelieve].nombre << "        \n";
        cout << "                     Humedad: " << humedad << "% | Nubes: " << nubosidad
             << "% | Inicio: " << formatearHora(horaInicio) << " (+8h)        \n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
        cout << "  -------------------------------------------------------------------\n";

        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "  Lluvia: " << probLluvia << "% (" << textoIntensidadLluvia << ") | Agua en casa: " << laminaAguaCasa << " blq | ";
        if (casaInundada) {
            ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
            cout << "INUNDADA [!]   \n";
        } else if (alertaEscorrentiaLadera) {
            ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
            cout << "HUAICO/CORRIENTE\n";
        } else {
            ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
            cout << "SEGURA [OK]    \n";
        }

        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "  +----------------------------------------------------------------+\n";
        for (int i = 0; i < filas; ++i) {
            ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
            cout << "  |";
            for (int j = 0; j < columnas; ++j) {
                char ch = matriz[i][j];
                if (ch == '=' || (ch == '~' && i <= 1)) ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
                else if (ch == '|' || ch == '\'') ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
                else if (ch == '~') ConsolaVisual::fijarColor(ConsolaVisual::AZUL);
                else if (ch == 'W') ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
                else if (ch == '#') ConsolaVisual::fijarColor(ConsolaVisual::MARRON);
                else if (ch == '[' || ch == 'H' || ch == '!' || ch == ']') {
                    if (casaInundada || alertaEscorrentiaLadera) ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
                    else if (laminaAguaCasa == 1) ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
                    else ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
                }
                cout << ch << " ";
            }
            ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
            cout << "|\n";
        }
        cout << "  +----------------------------------------------------------------+\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
        cout << "  Leyenda: [H] Vivienda Segura  [!] Inundada  # Terreno  ~ Charco  W Inundación\n";

        ConsolaVisual::pausarMs(650);
    }

    ConsolaVisual::ocultarCursor(false);
}

void SimuladorLluvia::mostrarRecomendaciones() {
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "\n=====================================================================\n";
    cout << "  DICTAMEN FINAL DE INUNDACIÓN Y RECOMENDACIONES\n";
    cout << "=====================================================================\n";
    if (casaInundada) {
        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
        cout << "  [ALERTA] SU ZONA SE INUNDÓ: La combinación de " << relieves[tipoRelieve].nombre << "\n";
        cout << "  con " << suelos[tipoSuelo].nombre << " acumuló agua sobre el nivel de su vivienda.\n";
        cout << "  * Coloque sacos de arena en puertas, limpie desagües y corte la energía eléctrica.\n";
    } else if (alertaEscorrentiaLadera) {
        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
        cout << "  [PELIGRO DE ESCORRENTÍA / HUAICO] Aunque el agua no se empozó por la pendiente,\n";
        cout << "  la " << textoIntensidadLluvia << " genera corrientes rápidas peligrosas en " << relieves[tipoRelieve].nombre << ".\n";
        cout << "  * Aléjese de cauces, quebradas, laderas inestables y muros de contención.\n";
    } else if (nivelLluvia >= 2) {
        ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
        cout << "  [PRECAUCIÓN] " << textoIntensidadLluvia << ", pero el relieve y drenaje evitaron inundación.\n";
        cout << "  * Evite cruzar calles bajas o quebradas cercanas donde sí se concentró el agua.\n";
    } else {
        ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
        cout << "  [SIN RIESGO] Su vivienda permanece segura y seca frente a este escenario.\n";
    }
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
}
