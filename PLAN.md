# Plan de desarrollo

Actualizado el 23-12-2026. El estado técnico está en `PROJECT_STATUS.md`.

## Forma de trabajo

- Un bloque cada vez: compilar, simular, probar en la placa y hacer commit.
- Se conservan los pines y las librerías. No se añaden librerías externas sin acordarlo.
- `main` contiene solo lo probado en la placa.

## Hecho

| Etapa | Contenido |
|---|---|
| 1 | Correcciones de animación |
| 2 | Dibujo por bloques, sin parpadeo |
| 3 | Guardado de la partida |
| 4 | Reglas de juego, una cara para cada necesidad y sprites de comer |
| 5 | Sonido y reacción al agitarla |

## Bloque A. Puesta al día (hecho)

- Código con formato legible, sin cambiar lo que hace: el código máquina compilado es idéntico.
- README, estado y plan actualizados.

## Bloque C. Más vida (hecho y probado en placa)

1. **Crecimiento:** bebé, joven y adulta. Cambian el tamaño y un adorno, no el personaje.
2. **Sueño automático:** se duerme sola al agotarse y se despierta al recuperarse.
3. **Gestos en reposo:** mirar a los lados, bostezar y guiñar un ojo.

## Bloque D. Más juego (siguiente)

- Menú sencillo con los tres botones.
- Un minijuego.
- Suciedad y limpieza.

## Bloque E. Cuando haya batería

- Activar `BAT_EN` (GPIO2) y comprobar el encendido sin USB.
- Nivel de carga y ahorro de energía.
- Hora real, para que el tiempo pase con el equipo apagado. La placa no tiene reloj con pila propia, así que habrá que decidir de dónde obtenerla (por ejemplo, WiFi).
- Ritmo definitivo de las necesidades. El actual, de 1 punto cada 10 s, se mantiene porque es cómodo para probar.

## Descartado por ahora

- **Bloque B:** silenciar con una pulsación larga y mostrar la edad.
- Enfermedad y muerte.
