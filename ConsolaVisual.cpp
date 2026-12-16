#include "ConsolaVisual.h"
#include <iostream>
#include <sstream>
#include <cstdlib>
#include <clocale>
#include <cctype>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
    #include <sys/stat.h>
#endif

void ConsolaVisual::configurarIdiomaConsola() {
    setlocale(LC_ALL, "spanish");
    #ifdef _WIN32
        SetConsoleOutputCP(1252);
        SetConsoleCP(1252);
    #endif
}

void ConsolaVisual::limpiarPantalla() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void ConsolaVisual::moverCursorInicio() {
    #ifdef _WIN32
        COORD coord;
        coord.X = 0;
        coord.Y = 0;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    #else
        cout << "\033[H";
    #endif
}

void ConsolaVisual::ocultarCursor(bool ocultar) {
    #ifdef _WIN32
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(hOut, &cursorInfo);
        cursorInfo.bVisible = !ocultar;
        SetConsoleCursorInfo(hOut, &cursorInfo);
    #else
        (void)ocultar;
    #endif
}

void ConsolaVisual::fijarColor(int color) {
    #ifdef _WIN32
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    #else
        (void)color;
    #endif
}

void ConsolaVisual::pausarMs(int ms) {
    #ifdef _WIN32
        Sleep(ms);
    #else
        usleep(ms * 1000);
    #endif
}

string formatearHora(int hora24) {
    int h = ((hora24 % 24) + 24) % 24;
    ostringstream ss;
    if (h < 10) ss << "0";
    ss << h << ":00";
    return ss.str();
}

int leerEntero(const string& mensaje, int minVal, int maxVal) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor && valor >= minVal && valor <= maxVal) {
            cin.ignore(1000, '\n');
            return valor;
        }
        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
        cout << "  [!] Valor inválido. Ingrese un número entre " << minVal << " y " << maxVal << ".\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

double leerDecimal(const string& mensaje, double minVal, double maxVal) {
    double valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor && valor >= minVal && valor <= maxVal) {
            cin.ignore(1000, '\n');
            return valor;
        }
        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
        cout << "  [!] Número inválido. Ingrese un valor entre " << minVal << " y " << maxVal << ".\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

string leerTextoNoVacio(const string& mensaje) {
    string texto;
    while (true) {
        cout << mensaje;
        getline(cin, texto);
        size_t inicio = texto.find_first_not_of(" \t\r\n");
        if (inicio != string::npos) {
            size_t fin = texto.find_last_not_of(" \t\r\n");
            texto = texto.substr(inicio, fin - inicio + 1);
            for (size_t i = 0; i < texto.size(); ++i) {
                if (texto[i] == '|') texto[i] = '-';
            }
            return texto;
        }
        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
        cout << "  [!] El texto no puede estar vacío.\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    }
}

bool leerConfirmacionSN(const string& mensaje) {
    string entrada;
    while (true) {
        cout << mensaje;
        getline(cin, entrada);
        size_t inicio = entrada.find_first_not_of(" \t\r\n");
        if (inicio != string::npos) {
            size_t fin = entrada.find_last_not_of(" \t\r\n");
            entrada = entrada.substr(inicio, fin - inicio + 1);
            if (entrada == "s" || entrada == "S") return true;
            if (entrada == "n" || entrada == "N") return false;
        }
        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
        cout << "  [!] Respuesta inválida. Ingrese 's' (Sí) o 'n' (No).\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    }
}

void esperarEnter(const string& mensaje) {
    cout << mensaje;
    cin.get();
}

bool existeDirectorio(const string& ruta) {
    #ifdef _WIN32
        DWORD attr = GetFileAttributesA(ruta.c_str());
        return (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY));
    #else
        struct stat st;
        return (stat(ruta.c_str(), &st) == 0 && S_ISDIR(st.st_mode));
    #endif
}

void asegurarDirectorio(const string& ruta) {
    #ifdef _WIN32
        CreateDirectoryA(ruta.c_str(), NULL);
    #else
        mkdir(ruta.c_str(), 0755);
    #endif
}

string obtenerRutaRaizProyecto() {
    if (existeDirectorio("../src")) {
        return "../";
    }
    return "";
}

string aMinusculas(const string& texto) {
    string res = texto;
    for (size_t i = 0; i < res.size(); ++i) {
        res[i] = static_cast<char>(tolower(static_cast<unsigned char>(res[i])));
    }
    return res;
}

vector<string> dividirCadena(const string& linea, char delimitador) {
    vector<string> tokens;
    string token;
    istringstream stream(linea);
    while (getline(stream, token, delimitador)) {
        tokens.push_back(token);
    }
    return tokens;
}

int textoAEntero(const string& s, int defecto) {
    istringstream iss(s);
    int v;
    return (iss >> v) ? v : defecto;
}

double textoADecimal(const string& s, double defecto) {
    istringstream iss(s);
    double v;
    return (iss >> v) ? v : defecto;
}
