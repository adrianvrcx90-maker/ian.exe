========================================
         VILLAGEPILOT PRO v1.0
========================================
C++20 / Qt 6 / CMake / Windows x64

CONTENIDO
---------
CMakeLists.txt
src/main.cpp, Models.h, PlannerEngine.h/cpp, MainWindow.h/cpp
build_windows.bat
.github/workflows/build-exe.yml
README.txt
SUBIR-A-GITHUB.txt

PARA OBTENER EL .EXE (sin instalar nada)
----------------------------------------
1. Descomprime SUBIR-A-GITHUB.zip
2. Sube TODO su contenido a la RAIZ de tu repo GitHub
   (importante: incluye la carpeta oculta .github)
3. Actions > espera 4-8 min > descarga el artefacto
   VillagePilotPro-Windows-x64
4. Ejecuta VillagePilotPro.exe

PARA COMPILAR EN TU PC
----------------------
Requiere VS2022 C++ + Qt 6 MSVC + CMake.
Ejecuta build_windows.bat.

FUNCIONES
---------
Interfaz Dark Purple / TH1-TH18 / recursos / 100 perfiles
Guardado JSON / 8 estrategias / planificador por reglas
Calculadora de muros / Smart Potions / Builder Base
Auditoria de maximizacion / visor de capturas / log

LIMITACIONES
------------
Asistente de escritorio. No incluye OCR, modelos IA,
control del juego ni ataques automaticos. Los costes
y niveles son de ejemplo, no datos oficiales.
========================================