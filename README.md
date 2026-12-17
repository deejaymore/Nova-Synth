# Nova Synth

**Sinte VST3 para house, tech house y dance**, con presets listos para usar y sin mil pantallas.

Creado y desarrollado por **Deejaymore** · [bitymas.es](https://bitymas.es)

> ⚠️ **Versión en desarrollo (0.1.0 beta).** Probada en Windows 11 con Ableton Live.
> Si encuentras un fallo, cuéntalo en *Issues*.

## Qué tiene

- **Dos capas de osciladores** (seno, sierra, cuadrada, triángulo, ruido) con unison y detune.
- **Capa de samples**: pianos, keys, órganos y voces incluidos, y puedes añadir los tuyos.
- **Filtro** paso bajo 12/24 dB, paso alto y paso banda, con envolvente propia.
- **Macros**: brillo, movimiento, espacio y bombeo.
- **Arpegiador** sincronizado al tempo.
- **Efectos**: chorus, delay y reverb.
- **Unos 70 presets** de house, tech house y dance.

## Instalación

Descarga el zip de la última versión en [Releases](../../releases) y sigue el `LEEME.txt`:

1. `Nova Synth.vst3` → `C:\Program Files\Common Files\VST3`
2. `Samples` → `Documentos\Nova Synth\Samples`

## Samples

Los samples de fábrica no están en el repositorio: vienen en el zip de cada versión.
También se pueden generar con la herramienta `NovaForge` (`tools/Forge.cpp`):

```
NovaForge <carpetaSalida> <carpeta del Salamander Grand Piano 44.1khz16bit>
```

- Los **pianos** salen del [Salamander Grand Piano V3](https://sfzinstruments.github.io/pianos/salamander)
  de Alexander Holm, con licencia **CC-BY 3.0**.
- Las **keys, órganos y voces** los sintetiza NovaForge, así que se distribuyen con la licencia del programa.

### Tus propios samples

Crea `Documentos\Nova Synth\Samples\<Categoría>\<Nombre>\` y pon WAV, AIFF o FLAC con la nota en el nombre
(`C3.wav`, `060.wav`...). Aparecerán en el selector de samples al volver a abrir la ventana del plugin.

## Compilar

Windows con Visual Studio 2022 o posterior (componente "Desarrollo para escritorio con C++"), CMake y Ninja.
Ejecuta `build.bat`. JUCE 8 se descarga solo la primera vez (o usa una copia local en `libs/JUCE`).

## Licencia

Código bajo **GNU AGPL v3** (ver `LICENSE`). Usa el framework [JUCE](https://juce.com).
