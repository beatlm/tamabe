# Estado del proyecto

Actualizado el 24-12-2026. La auditoría inicial de la V0.4 está en el historial de Git (commit `715d711`). Los próximos pasos están en `PLAN.md`.

## Arquitectura

| Módulo | Función |
|---|---|
| `tamabe.ino` | Arranque y bucle principal, sin `delay()` |
| `config.h` | Pines, tiempos, umbrales, volumen y sensibilidad |
| `pet` | Necesidades, ánimo y acciones |
| `behavior` | Elige la animación según el ánimo |
| `animations` | Fotogramas y tiempos |
| `display` | Pantalla: habitación, mascota y barras |
| `input` | Botones, con antirrebote, y órdenes de prueba por el monitor serie |
| `menu` | Menú con todas las acciones, mensajes y premios; pausa a la mascota mientras está abierto |
| `games` | Minijuegos Manzanas y Carrera |
| `sound` | Melodías en una tarea aparte |
| `motion` | Acelerómetro: detecta si se agita |
| `storage` | Guardado en la memoria interna |
| `game_art.h` | Paisaje de los minijuegos por capas, en texto editable |
| `pixel_art` | Dibujos de 8×8 para objetos de los juegos e iconos del menú |
| `shop.h` | Comidas y precios de la tienda |
| `dog` | Recorrido del perro salchicha |
| `dog_art.h` | Perro y cama, en texto editable |
| `stage_art.h` | Tamaño y adorno de joven y adulta |
| `baby_art.h` | Bebé: cuerpo, caras y complementos por piezas, en texto editable |
| `room_art.h` | Habitación de fondo: mapa de 60×51 cuadros de 4×4 píxeles, en texto editable, con colores de día y de noche |
| `sprites/` | Joven y adulta: imágenes de 128×128, un byte por píxel. `babymuchi.piskel` y `babymuchienfermo.piskel` son los originales del bebé y no se compilan |

En los sprites, el color 0 es transparente y deja ver la habitación. Los blancos de ojos y brillos usan el 12: hay que respetarlo al exportar sprites nuevos.

Orden del bucle: botones → menú o juego (si está abierto, el resto espera) → movimiento → mascota → animación → comportamiento → avisos → pantalla → guardado.
La animación va antes que el comportamiento a propósito: así no reaparece la cara anterior al terminar un gesto.

## Reglas

| Evento | Saciedad | Felicidad | Energía |
|---|---|---|---|
| Cada 10 s, despierta | −1 | −1 si saciedad < 30 | −1 |
| Cada 10 s, dormida | −1 | – | +2 |
| Manzana (gratis) | +20 | – | – |
| Galleta (5 monedas) | +15 | +5 | – |
| Pizza (15) | +40 | +10 | – |
| Tarta (30) | +30 | +25 | – |

- Dormida no come ni juega; sí se puede despertar, limpiar y usar Complementos.
- Con saciedad y felicidad a 100 no deja comprar comida.
- El perro salchicha cuesta 150 monedas, una sola vez. Es un adorno: no cambia las necesidades. Da vueltas alrededor de la mascota, con paradas, y duerme en su cama cuando ella duerme.
- Con energía 0 se duerme sola y se despierta sola al llegar a 80. Si la duermes tú, no se despierta sola.
- Edad, contando solo el tiempo encendida: bebé, joven a los 15 min, adulta a la hora (`STAGE_*` en `config.h`).
- Suciedad: una cada 5 min despierta, máximo tres. Con una o dos pierde 1 de felicidad por ciclo; con tres, 2. Limpiar suma 5.
- Minijuegos: cuestan 1 de energía y exigen más de 20. Suman 5 de felicidad más los puntos, hasta 30; sin puntos no hay premio. Carrera da además una moneda por punto.
- En reposo hace un gesto cada 8–15 s. Los gestos se interrumpen; las acciones terminan siempre.
- Enfermedad, solo del bebé: aparece tras 3 min seguidos despierto con suciedad o con saciedad ≤ 20. Pierde 1 de felicidad más por ciclo y no puede jugar. Se cura gratis desde el menú, o al crecer. No muere.
- Ánimo, por prioridad: dormida, enferma, cansada (energía ≤ 20), hambrienta (saciedad ≤ 20), triste (felicidad ≤ 20), feliz (las tres ≥ 80), normal.
- Caras: cansada usa Dizzy; hambrienta, Angry; triste, Sad. Love aparece al limpiar y al crecer.

## Guardado

Cada 60 s, solo si hay cambios. Guarda necesidades, sueño, si se durmió por agotamiento, edad, suciedad, monedas, perro y enfermedad, con número de versión (la 2; lee también partidas de la 1). También guarda al limpiar, al curar, al comprar y al acabar un juego. Si los datos no son válidos, empieza una mascota nueva. El tiempo con el equipo apagado no cuenta.

## Hardware

Waveshare ESP32-S3-LCD-1.54 ([documentación](https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.54)): 16 MB de flash y 8 MB de PSRAM.

| Componente | Pines | En uso |
|---|---|---|
| LCD ST7789 240×240 | DC 45, CS 21, SCK 38, MOSI 39, RST 40, luz 46 | Sí |
| Botones BOOT, PLUS, PWR | 0, 4, 5 | Sí |
| Audio ES8311 | MCLK 8, BCLK 9, WS 10, DOUT 12, amplificador 7 | Sí, solo altavoz |
| Acelerómetro QMI8658 | I2C 41 y 42, compartido con el audio | Sí |
| Control de batería | 2 | **No**; pendiente de tener batería |
| Nivel y carga de batería | 1, 3 | No |
| Micrófono, microSD | 11; 13–18 | No |

## Dependencias

- ESP32 Arduino core 3.2.0, con `Preferences`, `ESP_I2S` y `Wire`. No actualizar sin probarlo aparte.
- GFX Library for Arduino 1.6.0.

## Pendiente conocido

- **Batería:** no se activa `BAT_EN` (GPIO2). Sin USB, es probable que el equipo se apague al soltar PWR.
- **Equilibrio:** la felicidad solo baja con saciedad < 30 o con suciedad, y nunca mientras duerme.
- **PNG originales:** los de `../mascota_bk` son de una versión anterior a los sprites en uso. `eat_03` y `eat_04` no tienen PNG.
- **Espacio:** la partición por defecto limita el programa a 1,25 MB. La placa permite ampliarla desde el menú del IDE.
