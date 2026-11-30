# TBM STUDIOS VOCAL CHAIN

Proyecto JUCE/CMake para compilar un plugin VST3 de 64 bits en Windows mediante GitHub Actions.

## Subir a GitHub
1. Crea un repositorio llamado `TBM-STUDIOS-VOCAL-CHAIN`.
2. Sube todos los archivos y carpetas de este ZIP a la raíz del repositorio.
3. Abre la pestaña **Actions**.
4. Selecciona **Build TBM Studios Vocal Chain** y pulsa **Run workflow**.
5. Cuando termine, descarga el artefacto `TBM-STUDIOS-VOCAL-CHAIN-VST3`.

JUCE se descarga automáticamente durante la configuración de CMake mediante FetchContent.

## Estado de esta plantilla
Incluye interfaz inicial personalizada, parámetros guardables, bypass general, compresión básica y reverb básica. Los controles de brillo, claridad, cuerpo y de-esser ya tienen parámetros e interfaz, pero sus algoritmos DSP dedicados todavía deben implementarse. La afinación/pitch correction y el doble/eco avanzados también requieren desarrollo adicional; no se afirma que esta plantilla replique los algoritmos internos de NIMBO.
