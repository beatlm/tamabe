# Tamagotchi

Mascota virtual para la placa Waveshare ESP32-S3-LCD-1.54.

## Controles

| Botón | En la pantalla principal | En el menú |
|---|---|---|
| BOOT | Abrir el menú | Pasar de opción |
| PWR | – | Elegir |
| PLUS | – | Salir |

Opciones del menú: Alimentar, Dormir (o Despertar), Limpiar, Manzanas, Carrera y Complementos. Si el bebé está enfermo aparece además Curar.
Alimentar y Complementos abren una lista; en ella PLUS vuelve al menú. La comida, salvo la manzana, y el perro salchicha se pagan con monedas.
Si la agitas, se marea; si duerme, se despierta.

| Juego | Controles |
|---|---|
| Manzanas | BOOT izquierda, PLUS derecha (mantener). Los gusanos quitan vida |
| Carrera | BOOT o PLUS saltan. Las piedras quitan vida; las monedas se guardan |

PWR abandona la partida y conserva lo ganado.

## Compilar

- Placa «ESP32S3 Dev Module», core ESP32 3.2.0.
- Librería GFX Library for Arduino 1.6.0. No hace falta ninguna más.
- «USB CDC On Boot» activado para ver los mensajes en el monitor serie (115200).
- Para empezar una partida nueva, activa una vez «Erase All Flash Before Sketch Upload».

Los ajustes de volumen, sensibilidad y tiempos están en `config.h`.

## Órdenes de prueba

Desde el monitor serie, envía `b` (bebé), `j` (joven) o `a` (adulta). Con `c` se ensucia y con `e` se llena la energía. Con `m` se suman 100 monedas y con `x` enferma el bebé. Cambian la partida actual.

## Estados

Por prioridad: dormida, enferma, energía crítica, hambre crítica, felicidad crítica, feliz y normal.
Barras: normal >40, naranja <=40, rojo <=20. Feliz cuando las tres necesidades son >=80.

## Versiones

- V0.3.1: HUD con manzana, corazón, rayo y barras de cinco segmentos.
- V0.3.2: Las barras se animan gradualmente al cambiar los valores.
- V0.4: Estados automáticos con prioridad.
- Posterior a V0.4: guardado, sonido, reacción al agitarla y mejoras de dibujo.

Más información en `PLAN.md` y `PROJECT_STATUS.md`.
