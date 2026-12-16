#include "SimuladorCalor.h"
#include "ConsolaVisual.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>

SimuladorCalor::SimuladorCalor()
    : SimuladorDesastre(11, 32, "CALOR"), tipoZona(0), tempInicial(24.0),
      nubosidadInicial(20), horaInicio(9), horasProyeccion(6),
      tempMaximaDia(0.0), tempMinimaDia(0.0), sensacionMaximaDia(0.0),
      uvMaximoDia(0.0), huboDespejeMatinal(false) {
    zonas[0].nombre = "Costa / Zona Árida";
    zonas[0].descripcion = "Nivel del mar o valles bajos. Calor moderado a alto y humedad variable.";
    zonas[0].uvMaximoRegion = 11.0;
    zonas[0].amplitudTermica = 8.5;
    zonas[0].bonoBochorno = 1.5;

    zonas[1].nombre = "Sierra / Alta Montaña";
    zonas[1].descripcion = "Mayor altitud: radiación UV muy intensa y cambios bruscos de frío a calor.";
    zonas[1].uvMaximoRegion = 14.5;
    zonas[1].amplitudTermica = 12.5;
    zonas[1].bonoBochorno = 0.0;

    zonas[2].nombre = "Selva / Zona Tropical";
    zonas[2].descripcion = "Clima cálido y húmedo constante todo el día, con alta sensación térmica.";
    zonas[2].uvMaximoRegion = 11.5;
    zonas[2].amplitudTermica = 8.0;
    zonas[2].bonoBochorno = 3.2;
}

SimuladorCalor::SimuladorCalor(int id, const string& loc, int zona, double tempIni, int nubIni, int horaIni, int horasProy)
    : SimuladorDesastre(11, 32, "CALOR") {
    zonas[0].nombre = "Costa / Zona Árida";
    zonas[0].descripcion = "Nivel del mar o valles bajos. Calor moderado a alto y humedad variable.";
    zonas[0].uvMaximoRegion = 11.0;
    zonas[0].amplitudTermica = 8.5;
    zonas[0].bonoBochorno = 1.5;

    zonas[1].nombre = "Sierra / Alta Montaña";
    zonas[1].descripcion = "Mayor altitud: radiación UV muy intensa y cambios bruscos de frío a calor.";
    zonas[1].uvMaximoRegion = 14.5;
    zonas[1].amplitudTermica = 12.5;
    zonas[1].bonoBochorno = 0.0;

    zonas[2].nombre = "Selva / Zona Tropical";
    zonas[2].descripcion = "Clima cálido y húmedo constante todo el día, con alta sensación térmica.";
    zonas[2].uvMaximoRegion = 11.5;
    zonas[2].amplitudTermica = 8.0;
    zonas[2].bonoBochorno = 3.2;

    idSimulacion = id;
    localidad = loc;
    tipoZona = max(0, min(2, zona));
    tempInicial = tempIni;
    nubosidadInicial = nubIni;
    horaInicio = horaIni;
    horasProyeccion = horasProy;
    recalcularSilencioso();
}

double SimuladorCalor::calcularFactorSolarHora(int hora) const {
    int h = ((hora % 24) + 24) % 24;
    if (h < 6 || h > 18) return 0.0;
    double rad = ((h - 6.0) / 12.0) * 3.14159265;
    return sin(rad);
}

double SimuladorCalor::calcularCurvaTermica24h(int hora) const {
    int h = ((hora % 24) + 24) % 24;
    double rad = ((h - 3.0) / 24.0) * 2.0 * 3.14159265;
    return 0.5 * (1.0 - cos(rad));
}

void SimuladorCalor::calcularEstadoHora(int offset, double& tempHora, double& sensacionHora, double& uvHora, int& nubHora) const {
    int horaActual = (horaInicio + offset) % 24;
    double fSolar = calcularFactorSolarHora(horaActual);

    nubHora = nubosidadInicial;
    if (nubosidadInicial >= 80) {
        nubHora = max(65, nubosidadInicial - offset * 2);
    } else if (nubosidadInicial >= 45 && horaInicio <= 10 && offset >= 2) {
        nubHora = max(10, nubosidadInicial - offset * 9);
    } else if (horaActual >= 10 && horaActual <= 15 && nubosidadInicial < 80) {
        nubHora = max(0, nubosidadInicial - offset * 3);
    }
    double despejado = (100.0 - nubHora) / 100.0;

    double curvaBase = calcularCurvaTermica24h(horaInicio);
    double curvaActual = calcularCurvaTermica24h(horaActual);

    double deltaTemp = (curvaActual - curvaBase) * zonas[tipoZona].amplitudTermica * (0.45 + 0.55 * despejado);
    tempHora = tempInicial + deltaTemp;
    if (tempHora < -5.0) tempHora = -5.0;

    double extraHumedad = (tempHora >= 25.0) ? zonas[tipoZona].bonoBochorno * ((tempHora - 24.0) / 10.0) : 0.0;
    sensacionHora = tempHora + extraHumedad;

    uvHora = fSolar * zonas[tipoZona].uvMaximoRegion * (0.25 + 0.75 * despejado);
    if (uvHora < 0.0) uvHora = 0.0;
}

void SimuladorCalor::pedirDatosUsuario() {
    ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
    cout << "=================================================================\n";
    cout << "        CONFIGURACIÓN: CALOR Y RADIACIÓN SOLAR POR HORAS         \n";
    cout << "=================================================================\n\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);

    localidad = leerTextoNoVacio("0) Nombre de la localidad o distrito evaluado (ej. Tacna Centro): ");

    cout << "\n1) Seleccione su región geográfica:\n";
    for (int i = 0; i < 3; ++i) {
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "   " << (i + 1) << ". " << zonas[i].nombre << "\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
        cout << "      -> " << zonas[i].descripcion << "\n";
    }
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    tipoZona = leerEntero("   Opción (1-3): ", 1, 3) - 1;

    cout << "\n2) Temperatura actual en su zona en grados °C (0 a 42):\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "   [Guía: <15 °C = frío/madrugada | 18-24 °C = templado | >28 °C = calor fuerte]\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    tempInicial = leerDecimal("   Ingrese temperatura: ", 0.0, 42.0);

    cout << "\n3) Porcentaje actual de nubes (0 a 100):\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "   [Guía: 0% = cielo despejado | 50% = nubes dispersas | 100% = cielo gris tapado]\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    nubosidadInicial = leerEntero("   Ingrese porcentaje de nubes: ", 0, 100);

    cout << "\n4) Hora actual en formato 24h (0 a 23):\n";
    horaInicio = leerEntero("   Ingrese hora actual: ", 0, 23);

    cout << "\n5) ¿Cuántas horas desea simular hacia adelante? (4 a 12):\n";
    horasProyeccion = leerEntero("   Ingrese horas a proyectar: ", 4, 12);
}

void SimuladorCalor::editarParametros() {
    ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
    cout << "\n--- EDITANDO EVALUACIÓN TÉRMICA [ID #" << idSimulacion << " - " << localidad << "] ---\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    cout << "Valores actuales -> Región: " << zonas[tipoZona].nombre
         << " | Temp: " << tempInicial << " °C | Nubes: " << nubosidadInicial
         << "% | Hora: " << formatearHora(horaInicio) << " | +" << horasProyeccion << "h\n\n";

    localidad = leerTextoNoVacio("Nueva localidad o distrito: ");
    tipoZona = leerEntero("Nueva región (1=Costa, 2=Sierra, 3=Selva): ", 1, 3) - 1;
    tempInicial = leerDecimal("Nueva temperatura inicial °C (0 a 42): ", 0.0, 42.0);
    nubosidadInicial = leerEntero("Nueva nubosidad inicial % (0 a 100): ", 0, 100);
    horaInicio = leerEntero("Nueva hora de inicio (0 a 23): ", 0, 23);
    horasProyeccion = leerEntero("Nuevas horas a proyectar (4 a 12): ", 4, 12);
    recalcularSilencioso();
}

void SimuladorCalor::recalcularSilencioso() {
    tempMaximaDia = -100.0;
    tempMinimaDia = 100.0;
    sensacionMaximaDia = -100.0;
    uvMaximoDia = 0.0;
    huboDespejeMatinal = (nubosidadInicial >= 45 && nubosidadInicial < 80 && horaInicio <= 10);

    for (int offset = 0; offset <= horasProyeccion; ++offset) {
        double tempH = 0.0, sensH = 0.0, uvH = 0.0;
        int nubH = 0;
        calcularEstadoHora(offset, tempH, sensH, uvH, nubH);

        if (tempH > tempMaximaDia) tempMaximaDia = tempH;
        if (tempH < tempMinimaDia) tempMinimaDia = tempH;
        if (sensH > sensacionMaximaDia) sensacionMaximaDia = sensH;
        if (uvH > uvMaximoDia) uvMaximoDia = uvH;
    }

    if (tempMaximaDia >= 30.5 || sensacionMaximaDia >= 32.5 || uvMaximoDia >= 10.5) {
        nivelRiesgo = 3;
        diagnostico = "ALERTA DE CALOR EXTREMO Y RADIACIÓN UV ALTA: Riesgo alto de insolación.";
    } else if (tempMaximaDia >= 25.0 || uvMaximoDia >= 6.0) {
        nivelRiesgo = 2;
        if (huboDespejeMatinal) {
            diagnostico = "NUBLADO AL INICIO, CALOR Y SOL FUERTE HACIA EL MEDIODÍA: Use protección UV.";
        } else {
            diagnostico = "CLIMA CÁLIDO / RADIACIÓN SOLAR ALTA: Se recomienda hidratación y bloqueador.";
        }
    } else if (tempMaximaDia < 19.0 || (uvMaximoDia < 2.0 && tempMaximaDia < 24.0)) {
        nivelRiesgo = 0;
        diagnostico = "JORNADA FRESCA, FRÍA O NOCTURNA: Sin riesgo de golpe de calor ni radiación UV.";
    } else {
        nivelRiesgo = 1;
        diagnostico = "CLIMA TEMPLADO Y AGRADABLE: Radiación moderada; protección solar básica.";
    }

    indicePrincipal = tempMaximaDia;
}

void SimuladorCalor::calcularEscenario() {
    recalcularSilencioso();

    ConsolaVisual::limpiarPantalla();
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "=== PRONÓSTICO TÉRMICO CALCULADO PARA: " << localidad << " ===\n\n";
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "  Región             : " << zonas[tipoZona].nombre << "\n";
    cout << "  Inicio simulación  : " << formatearHora(horaInicio) << " (" << fixed << setprecision(1) << tempInicial << " °C, Nubes: " << nubosidadInicial << "%)\n";
    cout << "  Rango térmico est. : Mín " << tempMinimaDia << " °C / Máx " << tempMaximaDia << " °C (Sensación máx: " << sensacionMaximaDia << " °C)\n";
    cout << "  Índice UV máximo   : " << uvMaximoDia << "\n";
    ConsolaVisual::fijarColor(nivelRiesgo == 3 ? ConsolaVisual::ROJO : (nivelRiesgo == 2 ? ConsolaVisual::AMARILLO : ConsolaVisual::VERDE));
    cout << "  Diagnóstico        : " << diagnostico << "\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    esperarEnter("\nPresione ENTER para iniciar la animación en matriz...");
}

void SimuladorCalor::simularEnMatriz() {
    ConsolaVisual::limpiarPantalla();
    ConsolaVisual::ocultarCursor(true);

    for (int offset = 0; offset <= horasProyeccion; ++offset) {
        int horaActual = (horaInicio + offset) % 24;
        double fSolar = calcularFactorSolarHora(horaActual);
        double tempHora = 0.0, sensHora = 0.0, uvHora = 0.0;
        int nubHora = 0;

        calcularEstadoHora(offset, tempHora, sensHora, uvHora, nubHora);

        for (int i = 0; i < filas; ++i)
            for (int j = 0; j < columnas; ++j)
                matriz[i][j] = ' ';

        int colSol = -1;
        if (horaActual >= 6 && horaActual <= 18) {
            colSol = 2 + ((horaActual - 6) * (columnas - 5)) / 12;
            matriz[0][colSol] = 'O';
            if (colSol - 1 >= 0) matriz[0][colSol - 1] = '(';
            if (colSol + 1 < columnas) matriz[0][colSol + 1] = ')';
        } else {
            int horaNoche = (horaActual >= 19) ? (horaActual - 19) : (horaActual + 5);
            int colLuna = 2 + (horaNoche * (columnas - 5)) / 10;
            if (colLuna >= 0 && colLuna < columnas) matriz[0][colLuna] = 'C';
            for (int s = 3; s < columnas - 2; s += 7) {
                if (abs(s - colLuna) > 2) matriz[0][s] = '*';
            }
        }

        int numNubes = (nubHora * columnas) / 100;
        for (int n = 0; n < numNubes; ++n) {
            int cNube = (n * 3 + offset * 2) % columnas;
            int fNube = 1 + (n % 2);
            matriz[fNube][cNube] = '~';
        }

        if (colSol != -1 && fSolar > 0.15) {
            for (int j = 0; j < columnas; ++j) {
                bool tapadoPorNube = (matriz[1][j] == '~' && matriz[2][j] == '~');
                if (!tapadoPorNube && (j % 2 == offset % 2)) {
                    int alcance = (fSolar > 0.7) ? 5 : 4;
                    for (int r = 3; r <= alcance; ++r) {
                        matriz[r][j] = (uvHora >= 8.0) ? '|' : ':';
                    }
                }
            }
        }

        char simboloSuelo = '.';
        if (tempHora < 19.0) simboloSuelo = '.';
        else if (tempHora < 25.0) simboloSuelo = '-';
        else if (tempHora < 30.5) simboloSuelo = '+';
        else simboloSuelo = '#';

        for (int i = 6; i < filas; ++i) {
            for (int j = 0; j < columnas; ++j) {
                if (matriz[2][j] == '~' && simboloSuelo == '#') matriz[i][j] = '+';
                else if (matriz[2][j] == '~' && simboloSuelo == '+') matriz[i][j] = '-';
                else matriz[i][j] = simboloSuelo;
            }
        }

        ConsolaVisual::moverCursorInicio();
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "=====================================================================\n";
        cout << "  SIMULACIÓN TÉRMICA (" << localidad << ")  |  RELOJ: ";
        ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
        cout << formatearHora(horaActual);
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "  (+" << offset << "h/" << horasProyeccion << "h)   \n";
        cout << "=====================================================================\n";

        ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
        cout << "  [DATOS INGRESADOS] Región: " << zonas[tipoZona].nombre
             << " | Temp. Inicial: " << fixed << setprecision(1) << tempInicial << " °C      \n";
        cout << "                     Nubes Inicial: " << nubosidadInicial << "% | Hora Inicio: "
             << formatearHora(horaInicio) << " | Proyección: +" << horasProyeccion << "h    \n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
        cout << "  -------------------------------------------------------------------\n";

        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "  Temp. Actual  : " << fixed << setprecision(1) << setw(4) << tempHora << " °C  |   "
             << "Nubosidad: " << setw(3) << nubHora << "%   |   "
             << "Índice UV: " << setw(4) << uvHora << "        \n";

        cout << "  Nivel Térmico : [";
        int barras = min(20, max(1, static_cast<int>((tempHora / 40.0) * 20)));
        ConsolaVisual::fijarColor(tempHora >= 30.5 ? ConsolaVisual::ROJO : (tempHora >= 25.0 ? ConsolaVisual::AMARILLO : ConsolaVisual::CIAN));
        for (int b = 0; b < 20; ++b) cout << (b < barras ? "#" : " ");
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "]          \n";

        cout << "  +----------------------------------------------------------------+\n";
        for (int i = 0; i < filas; ++i) {
            ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
            cout << "  |";
            for (int j = 0; j < columnas; ++j) {
                char ch = matriz[i][j];
                if (ch == 'O' || ch == '(' || ch == ')') ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
                else if (ch == 'C' || ch == '*') ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
                else if (ch == '~') ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
                else if (ch == '|' || ch == ':') ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
                else if (ch == '.') ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
                else if (ch == '-') ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
                else if (ch == '+') ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
                else if (ch == '#') ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
                cout << ch << " ";
            }
            ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
            cout << "|\n";
        }
        cout << "  +----------------------------------------------------------------+\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
        cout << "  Cielo: (O) Sol  C Luna  ~ Nubes || Suelo: . Fresco  - Templado  + Cálido  # Extremo\n";

        ConsolaVisual::pausarMs(550);
    }

    ConsolaVisual::ocultarCursor(false);
}

void SimuladorCalor::mostrarRecomendaciones() const {
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "\n=====================================================================\n";
    cout << "  RECOMENDACIONES SEGÚN EL PRONÓSTICO DE: " << localidad << "\n";
    cout << "=====================================================================\n";
    if (nivelRiesgo == 0) {
        ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
        cout << "  * Jornada fresca/fría o nocturna (Máx " << fixed << setprecision(1) << tempMaximaDia << " °C | UV máx " << uvMaximoDia << "):\n";
        cout << "  * Sin riesgo de golpe de calor ni insolación; use ropa abrigadora según la hora.\n";
    } else if (nivelRiesgo == 1) {
        ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
        cout << "  * Clima templado agradable (Máx " << fixed << setprecision(1) << tempMaximaDia << " °C | UV máx " << uvMaximoDia << "):\n";
        cout << "  * Use bloqueador solar básico si estará al aire libre durante las horas de sol.\n";
    } else if (nivelRiesgo == 2) {
        ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
        cout << "  * Clima cálido / radiación alta (Máx " << fixed << setprecision(1) << tempMaximaDia << " °C | UV máx " << uvMaximoDia << "):\n";
        cout << "  * Aplique bloqueador FPS 30+, use gorra o gafas UV y manténgase hidratado.\n";
    } else {
        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
        cout << "  * PELIGRO DE CALOR EXTREMO (Máx " << fixed << setprecision(1) << tempMaximaDia << " °C | Sensación " << sensacionMaximaDia << " °C | UV " << uvMaximoDia << "):\n";
        cout << "  * Use bloqueador FPS 50+ cada 2 horas, sombrero de ala ancha y tome agua constante.\n";
        cout << "  * Evite exposición directa al sol entre las 11:00 y 15:00 horas.\n";
    }
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
}

string SimuladorCalor::serializarArchivo() const {
    ostringstream ss;
    ss << "CALOR|" << idSimulacion << "|" << localidad << "|"
       << tipoZona << "|" << tempInicial << "|" << nubosidadInicial << "|"
       << horaInicio << "|" << horasProyeccion;
    return ss.str();
}

string SimuladorCalor::obtenerResumenDetalle() const {
    ostringstream ss;
    ss << fixed << setprecision(1)
       << "T.Máx: " << tempMaximaDia << "°C | UV: " << uvMaximoDia << " (" << zonas[tipoZona].nombre << ")";
    return ss.str();
}

SimuladorCalor* SimuladorCalor::deserializar(const vector<string>& tokens) {
    if (tokens.size() < 8) return NULL;
    int id = textoAEntero(tokens[1]);
    string loc = tokens[2];
    int zona = textoAEntero(tokens[3]);
    double tIni = textoADecimal(tokens[4]);
    int nIni = textoAEntero(tokens[5]);
    int hIni = textoAEntero(tokens[6]);
    int hProy = textoAEntero(tokens[7]);
    return new SimuladorCalor(id, loc, zona, tIni, nIni, hIni, hProy);
}
