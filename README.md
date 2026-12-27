# KOBLACK PRODUCE - INFINITE EDITION (v0.1, primera base)

## Compilar
Requisitos: CMake 3.22+, y Visual Studio 2022 (C++), Xcode o GCC. JUCE 8.0.4 se descarga solo.

    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release

El VST3 queda en `build/Koblack_artefacts/Release/VST3/`. En Windows, copialo a `C:\Program Files\Common Files\VST3`.
En Linux instala ALSA, X11, Xext, Xrandr, Xinerama, Xcursor, FreeType y Fontconfig (paquetes -dev).
Pruebas: ejecuta `KoblackTests` (en `build/KoblackTests_artefacts/`).

## Terminado
- Sampler monofonico (WAV, AIFF, FLAC, OGG): carga, arrastre, play, stop, loop, forma de onda, MIDI.
- Pitch (cambia tambien la duracion), filtro pasabajos, distorsion, chorus, phaser, delay fijo de 375 ms, reverb, ancho, mix, master.
- Parametros automatizables y estado guardado en el proyecto del DAW (el sample se guarda como ruta).
- Interfaz redimensionable con estetica roja y corona.

## Pendiente (no implementado)
- Key, BPM y sincronizacion, flanger, compresor, EQ, saturacion, transient, texture.
- Las 12 secciones con navegador, presets propios, favoritos, exportacion.
- Tonalidades, escalas, Auto Key, Key Lock, MIDI Pack, Mystery Mode.
- Interfaz completa de la referencia.

## Requieren servicios externos (aun sin integrar)
- Generadores de IA: una API de generacion de audio o MIDI con cuenta, clave y licencia de uso comercial.
- Buscador global: una API de biblioteca (por ejemplo Freesound, que exige clave; la licencia varia por sonido
  y el uso comercial de su API requiere acuerdo).

## Licencia
JUCE 8 se ofrece bajo AGPLv3 o licencia comercial: revisa sus condiciones antes de vender el plugin.
