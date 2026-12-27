# FORMANTES TROVAXXX v1.0
Plugin VST3 de cambio de formantes SIN alterar el tono. (c) TrovaEstudios.

## Caracteristicas
- Formant Shift -24..+24 (solo timbre, no nota)
- Mix 0-10, Smooth 0-10, Bypass, modo LIVE
- EQ 3 bandas (Bass/Med/High) + Gain + medidor OUT
- 20 presets de fabrica, Load/Save

## Compilar (requiere JUCE 7+ como carpeta JUCE/ en la raiz)
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release