# Sistema de Gestión de Riesgos de Desastres

Aplicación de consola desarrollada en **C++** bajo el paradigma de **Programación Orientada a Objetos (POO)** para la asignatura de **Programación Avanzada** (Escuela Profesional de Ingeniería en Informática y Sistemas - UNJBG, Semestre 2026-II).

El sistema permite evaluar, simular visualmente en matriz y gestionar escenarios de riesgos ambientales y desastres naturales (**calor extremo/radiación UV, lluvias/inundaciones y movimientos telúricos**), conservando el historial de evaluaciones mediante archivos secuenciales y generando reportes consolidados para la toma de decisiones preventivas.

---

## Integrantes del Equipo

* **Yaan Patrick Caceres Lopez** — GitHub: `@yaan19`
* **Adrián Luis Mamani Quispe** — GitHub: `@almamaniqu-stack`
* **José Alonso Nina Arocutipa** — GitHub: `@jninaa`

---

## Enlace al Informe Colaborativo

* **Informe Final (Google Docs):** `https://docs.google.com/document/d/1PCK1i0hhuM1X95qW3GI7MZsCpcmEPFXlsK7kxPRquXM/edit?usp=sharing`

---

## Problema Abordado y Solución Implementada

### Problema
Las localidades urbanas y rurales enfrentan amenazas recurrentes por olas de calor, radiación ultravioleta extrema, lluvias intensas con riesgo de huaicos o inundaciones, y actividad sísmica. La falta de herramientas accesibles para modelar cómo interactúan las variables climáticas o geotécnicas con el tipo de suelo, relieve y edificación dificulta la prevención y priorización de zonas vulnerables.

### Solución Implementada
Se diseñó una aplicación modular en C++ que integra:
* **Abstracción, Herencia y Polimorfismo:** Clase base abstracta `SimuladorDesastre` y tres clases derivadas (`SimuladorCalor`, `SimuladorLluvia` y `SimuladorSismo`) manipuladas polimórficamente mediante punteros base.
* **Encapsulamiento:** Atributos protegidos/privados con validación estricta de entradas y métodos públicos de acceso y edición (`getters`/`setters`).
* **Composición y Asociación:** `GestorRiesgos` compone y administra el ciclo de vida de los objetos `SimuladorDesastre*`, mientras que `MenuDesastres` se asocia con el gestor para ejecutar las operaciones del usuario.
* **Sobrecarga de Operadores:**
  * `operator<<`: Formatea cada evaluación para su visualización en consola y exportación en reportes `.txt`.
  * `operator==`: Detecta y evita registros duplicados por ID o por combinación de *Localidad + Fenómeno*.
  * `operator<`: Permite ordenar las evaluaciones según su nivel de riesgo e índice de severidad.
* **Persistencia en Archivos Secuenciales:** Almacenamiento y recuperación automática en `data/simulaciones.txt` (con generación automática de datos de prueba si el archivo no existe) y exportación de informes en `reportes/reporte_riesgos.txt`.

---

## Estructura del Repositorio

    Producto_2da_unidad/
    ├── README.md
    ├── docs/
    │   ├── informe.pdf
    │   ├── diapositivas.pdf
    │   └── diagrama_clases.png
    ├── src/
    │   ├── SimuladorDesastres.dev
    │   ├── main.cpp
    │   ├── ConsolaVisual.h / ConsolaVisual.cpp
    │   ├── SimuladorDesastre.h / SimuladorDesastre.cpp
    │   ├── SimuladorCalor.h / SimuladorCalor.cpp
    │   ├── SimuladorLluvia.h / SimuladorLluvia.cpp
    │   ├── SimuladorSismo.h / SimuladorSismo.cpp
    │   ├── GestorRiesgos.h / GestorRiesgos.cpp
    │   └── MenuDesastres.h / MenuDesastres.cpp
    ├── data/
    │   └── simulaciones.txt
    └── reportes/
        └── reporte_riesgos.txt

---

## Requisitos de Compilación y Ejecución

* **Sistema Operativo:** Windows (soporte completo de colores WinAPI y codificación CP-1252) o Linux/macOS (compatibilidad ANSI).
* **Compilador:** GCC / MinGW (`g++` con soporte C++98 o superior), Dev-C++ 5.11 o Visual Studio Code.

---

## Instrucciones para Compilar y Ejecutar

### Opción 1: Desde terminal con `g++`
Ubicado en la carpeta raíz del repositorio, ejecuta:

    g++ src/*.cpp -o SistemaRiesgos.exe
    ./SistemaRiesgos.exe

### Opción 2: Desde Dev-C++ 5.11
1. Abrir el archivo de proyecto `SimuladorDesastres.dev` ubicado en `src/`.
2. Presionar **`F11`** (*Compile & Run*).

---

## Principales Funcionalidades

1. **Registrar nueva evaluación y simular en matriz:** Solicita parámetros técnicos de la zona, calcula el nivel de riesgo, ejecuta una animación dinámica en matriz y guarda el registro.
2. **Consultar / Listar evaluaciones:** Muestra todas las zonas evaluadas con código de color según su nivel de riesgo (`BAJO`, `MODERADO`, `ALTO`, `CRITICO`).
3. **Buscar evaluaciones:** Filtrado por ID exacto, nombre de localidad/sector o tipo de fenómeno (`CALOR`, `LLUVIA`, `SISMO`).
4. **Reproducir simulación guardada:** Vuelve a ejecutar el cálculo y la animación en matriz de cualquier registro almacenado.
5. **Modificar parámetros:** Permite editar los datos de una evaluación existente y recalcular automáticamente su diagnóstico.
6. **Eliminar registros:** Elimina evaluaciones previa confirmación y actualiza el archivo secuencial.
7. **Ordenar registros:** Ordena las evaluaciones por severidad/riesgo (usando `operator<`) o alfabéticamente por localidad.
8. **Generar reporte consolidado (`.txt`):** Exporta estadísticas generales y el detalle diagnóstico de todas las zonas en `reportes/reporte_riesgos.txt`.

---

## Casos de Prueba

| Caso | Fenómeno | Localidad | Parámetros de Entrada | Resultado Esperado |
| :--- | :--- | :--- | :--- | :--- |
| **CP-01** | Calor / UV | `Tacna Centro` | Región: Costa (`1`), Temp: `26.5 °C`, Nubes: `15%`, Hora: `10`, Proyección: `6h` | Riesgo **ALTO** (`T.Máx ~29.7 °C`, `UV ~10.3`), animación solar y recomendación de protección UV. |
| **CP-02** | Lluvia | `Alto de la Alianza` | Suelo: Arcilloso (`3`), Relieve: Ladera (`2`), Humedad: `82%`, Nubes: `85%`, Hora: `15` | Riesgo **CRÍTICO** (`Prob. Lluvia 83%`), alerta de escorrentía/huaico en pendiente y simulación hidrológica. |
| **CP-03** | Sismo | `Gregorio Albarracin` | Suelo: Blando (`3`), Edificación: Ladrillo s/refuerzo (`2`), Magnitud: `7.2 Mw`, Dist: `35 km`, Prof: `30 km`, Historial: Sismo fuerte reciente (`5.4 Mw`) | Riesgo **CRÍTICO** (`Mercalli Grado X`), propagación de ondas P y S y conteo de estructuras intactas, agrietadas y colapsadas. |
| **CP-04** | Duplicado | `Tacna Centro` (`CALOR`) | Intentar registrar nuevamente `Tacna Centro` con fenómeno `CALOR` | El operador `==` detecta el duplicado y pregunta si desea sobrescribir el ID existente. |
| **CP-05** | Persistencia | Todos | Cerrar el programa (`[0]`), volver a abrirlo y generar reporte (`[8]`) | Los registros se recuperan desde `data/simulaciones.txt` y se exporta `reportes/reporte_riesgos.txt`. |
