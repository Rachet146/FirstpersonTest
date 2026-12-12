# FirstpersonTest
 Una prueba para aprender como funcionaban los raycasters de juegos como Wolfenstein. La pantalla está dividida en lo que es realmente el juego por lo bajo, y lo que ve el jugador
## Features
- Mapa 10x10 con colision
- Shading respecto a distancia 
## Controles

| Key | Action |
|-----|--------|
| W | Move forward |
| S | Move backward |
| A | Turn left |
| D | Turn right |

## Building

Requerido:

- Compilador c++
- CMake
- SDL3 

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## TODO

- [ ] Aplicar DDA
- [ ] Aplicar colores respecto a orientacion
- [ ] Texturas
