# PROJECT_STATUS: Tamagotchi «tamabe» V0.4

Auditoría del 23-12-2026 sobre el commit `bf3aa1e`. La auditoría no modificó código.

**Etapa 1 aplicada (23-12-2026):** P4, P7 y P11 corregidos en `tamabe.ino`, `animations.cpp` y `display.cpp`. Probada en la placa con resultado correcto; las barras parpadeaban a veces (P5).

**Etapa 2 aplicada (23-12-2026):** P3, P5 y P8 corregidos en `display.cpp` y `animations.cpp`. En una simulación de 30 minutos la imagen es idéntica a la anterior y se envían unas 12 veces menos datos a la pantalla. Probada en la placa: sin parpadeo y más fluida.

**Etapa 3 aplicada (23-12-2026):** P1 y P10 corregidos en `storage.cpp` y `display.cpp`. Guarda cada 60 s, solo si hay cambios, las tres necesidades, el sueño y la edad. Si los datos no son válidos, empieza una mascota nueva. Compila y pasa la simulación; probada en la placa: conserva la partida.

**Etapa 4 aplicada (23-12-2026):** P6 y P9 corregidos en `pet`, `input` y `behavior`. Compila y pasa la simulación; probada en la placa con resultado correcto.

- Con energía ≤ 20 no juega y muestra Angry.
- Cansada usa Dizzy; hambrienta, Angry; triste, Sad.
- Love aparece cuando jugar completa la felicidad.
- `eat_03` (manzana mordida) y `eat_04` (masticando) tienen dibujo propio. No existen como PNG en `mascota_bk`.
- P13 (ritmo y equilibrio) se aplaza hasta tener batería.

**Etapa 5, sonido, aplicada (23-12-2026):** módulo nuevo `sound.h` / `sound.cpp`. Compila y pasa la simulación; probado en la placa; volumen ajustado a 60 tras las pruebas.

- Melodías para comer, jugar, negarse, Love, dormir y despertar, y un aviso al pasar a estar cansada, hambrienta o triste.
- Suena en una tarea aparte: no bloquea pantalla ni botones. Si el audio falla, el juego sigue en silencio.
- Usa `ESP_I2S` y `Wire`, incluidas en el core. Pines nuevos en `config.h`: 7, 8, 9, 10, 12, 41 y 42, según la documentación de Waveshare.
- Volumen en `SOUND_VOLUME` (`config.h`), de 0 a 100; 0 lo desactiva.

**Etapa 5, agitar, aplicada (23-12-2026):** módulo nuevo `motion.h` / `motion.cpp`, que lee el acelerómetro QMI8658 por I2C cada 20 ms. Compila y pasa la simulación; probado en la placa con resultado correcto.

- Despierta: se marea 1,5 s, con sonido propio. No cambia ninguna necesidad.
- Dormida: se despierta.
- Sensibilidad en `config.h`: `SHAKE_THRESHOLD_MG` y `SHAKE_HITS`. Más bajos, más sensible.
- Si el sensor no responde, avisa por serie y el juego sigue.

Las secciones 1, 3, 4, 5 y 7 describen el código anterior, salvo donde se indica.

**Cómo se ha comprobado cada cosa**

- **Compilado**: copia temporal compilada con ESP32 core 3.2.0 y placa genérica `esp32:esp32:esp32s3`.
- **Simulado**: `pet`, `animations`, `behavior` e `input` ejecutados en el PC con un reloj ficticio.
- **Leído**: deducido del código.
- **Sin probar**: nada se ha ejecutado en la placa física. Imagen, colores, parpadeo y botones reales están por confirmar.

## 1. Resumen

El proyecto compila y tiene una base modular sana: necesidades, estados de ánimo, animaciones, botones e indicadores en pantalla. Las carencias principales son:

1. **No guarda la partida.** El módulo existe, pero sus funciones están vacías: cada reinicio empieza de cero.
2. **No controla la alimentación por batería** (GPIO2, `BAT_EN`), lo que probablemente impida usarlo sin USB. No urge: aún no hay batería.
3. **El dibujo del sprite es lento** y bloquea la lectura de botones mientras dura.

## 2. Inventario

| Tipo | Archivos |
|---|---|
| `.ino` (1) | `tamabe.ino` |
| `.cpp` (6) | `animations`, `behavior`, `display`, `input`, `pet`, `storage` |
| `.h` propios (7) | `config`, `animations`, `behavior`, `display`, `input`, `pet`, `storage` |
| `.h` de sprites (21) | `sprites/sprites.h` (índice y paleta) y 20 imágenes de 128×128 |
| Otros | `README.md` |

Fuera del proyecto, `../mascota_bk` contiene los PNG, un sketch de demostración y **versiones anteriores de los 20 sprites**. Todas difieren de las actuales (entre 1117 y 3855 píxeles), así que los PNG de esa carpeta podrían no corresponder a los sprites en uso.

### Hardware

Los 9 pines de `config.h` coinciden con los publicados para la **Waveshare ESP32-S3-LCD-1.54** y su variante táctil ([documentación](https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.54)). El modelo se deduce de esa coincidencia; conviene confirmarlo en la placa.

| Componente | Pines | Uso actual |
|---|---|---|
| LCD ST7789 240×240, SPI | DC 45, CS 21, SCK 38, MOSI 39, RST 40 | Sí |
| Retroiluminación | 46 | Sí, siempre encendida |
| Botón BOOT | 0 | Alimentar |
| Botón PLUS | 4 | Jugar |
| Botón PWR | 5 | Dormir / despertar |
| Control de batería `BAT_EN` | 2 | **No** |
| Nivel y carga de batería | 1, 3 | No |
| Acelerómetro QMI8658 | 41, 42, 6 | Sí, sin usar el pin 6 (etapa 5) |
| Audio ES8311 | 7–12 (I2C 41, 42) | Sí, solo altavoz (etapa 5) |
| microSD | 13–18 | No |

Según Waveshare, la placa lleva 16 MB de flash y 8 MB de PSRAM.

## 3. Arquitectura actual

```
tamabe.ino   loop():
  updateInput      input.cpp      botones → acciones y animación puntual
  updatePet        pet.cpp        cada 10 s cambia las necesidades y el ánimo
  updateAnimation  animations.cpp avanza fotogramas
  updateBehavior   behavior.cpp   ánimo → animación base   (orden cambiado en la etapa 1)
  updateDisplay    display.cpp    sprite e indicadores
  saveIfNeeded     storage.cpp    cada 60 s (sin efecto)
```

El bucle no usa `delay()`. Los datos de la mascota viven en un único `struct Pet`.

### Estado de la mascota

| Variable | Inicial | Significado |
|---|---|---|
| `saciedad`, `felicidad`, `energia` | 100 | Necesidades, limitadas a 0–100 |
| `durmiendo` | `false` | Sueño |
| `edadTicks` | 0 | Se incrementa, pero nadie la lee |
| `ultimoTick` | 0 | Marca del último ciclo |
| `mood` | `Happy` | Ánimo calculado |

| Evento | Saciedad | Felicidad | Energía |
|---|---|---|---|
| Cada 10 s, despierta | −1 | −1 solo si saciedad < 30 | −1 |
| Cada 10 s, dormida | −1 | sin cambios | +2 |
| Alimentar | +20 | – | – |
| Jugar | – | +15 | −10 |

Dormida, ignora alimentar y jugar.

**Prioridad del ánimo:** `Sleeping` → `Tired` (energía ≤ 20) → `Hungry` (saciedad ≤ 20) → `Sad` (felicidad ≤ 20) → `Happy` (las tres ≥ 80) → `Normal`. Coincide con el README.

**Animación base:** `Sleeping` usa Sleep; `Tired`, `Hungry` y `Sad` usan Sad; `Happy` usa Happy; `Normal` usa Idle.

**Evolución simulada**

- Despierta y sin cuidados: deja de estar feliz a los 3 min 30 s, está cansada a los 13 min 20 s y tiene las tres necesidades a 0 antes de una hora.
- Dormida una hora: saciedad 0, felicidad 100, energía 100. No despierta sola.

### Temporizadores

| Constante | Valor | Función |
|---|---|---|
| `PET_TICK_MS` | 10 000 ms | Ciclo de necesidades |
| `UI_REFRESH_MS` | 50 ms | Redibujo de indicadores |
| `AUTOSAVE_MS` | 60 000 ms | Autoguardado |
| `BUTTON_DEBOUNCE_MS` | 50 ms | Antirrebote |
| `BLINK_MS` (en `animations.cpp`) | 3 500 ms | Parpadeo en reposo |
| Fotogramas | 150–700 ms | Según animación |

Todos usan restas sin signo, correctas ante el desbordamiento de `millis()`.

### Comunicación con la pantalla

- Bus SPI por hardware (`Arduino_ESP32SPI`), solo escritura, a 40 MHz por defecto de la librería. Controlador `Arduino_ST7789`, rotación 0, modo IPS.
- Sprite de 128×128 en (56, 62): un byte por píxel, convertido a RGB565 con una paleta de 9 colores.
- El sprite solo se envía al cambiar de fotograma, pero **píxel a píxel** (16 384 llamadas a `drawPixel`).
- Los indicadores (franja de 240×34) se borran y redibujan enteros cada 50 ms, aunque nada cambie.

## 4. Funcionalidades implementadas

| Funcionalidad | Estado |
|---|---|
| Necesidades y ánimo con prioridades | Funciona (simulado) |
| Alimentar, jugar, dormir y despertar | Funciona (simulado); botones reales sin probar |
| Animaciones base, puntuales y parpadeo | Funciona (simulado), con los defectos P4 y P7 |
| Indicadores con barras graduales y colores | Aparentemente correcto (leído) |
| Dibujo de sprites | Aparentemente correcto (leído); los 20 tienen tamaño y colores válidos |
| Autoguardado | **Solo la estructura; no guarda nada** |

## 5. Funcionalidades pendientes

**Empezadas**

- Guardado y carga (`storage.cpp`).
- Animaciones Angry, Dizzy y Love: definidas, pero nunca se activan. Ocupan 48 KB.
- Edad: se cuenta, pero no se muestra ni influye.

**No existen** (ideas, no defectos): enfermedad o muerte, higiene, evolución, menú, sonido, gestos con el acelerómetro, nivel de batería, ahorro de energía y paso del tiempo con el equipo apagado.

## 6. Dependencias

| Dependencia | Versión instalada | Uso |
|---|---|---|
| ESP32 Arduino core | 3.2.0 | Sí; incluye `Preferences` (guardado), `ESP_I2S` (sonido) y `Wire` (sonido y acelerómetro) |
| GFX Library for Arduino | 1.6.0 | Sí, única librería externa |
| ESP32-audioI2S, OneButton, SensorLib, U8g2, arduinoVNC, lvgl | varias | Instaladas, no usadas |

La combinación core 3.2.0 + GFX 1.6.0 **compila**. Hay una versión 4.0.0 del core: no conviene actualizar sin probarla aparte.

**Memoria:** programa 728 394 bytes (55 % de 1,25 MB) y RAM global 22 100 bytes (6 %). Los sprites ocupan 327 680 bytes. El límite de 1,25 MB es de la configuración genérica, no de la placa.

## 7. Problemas detectados

### Prioridad alta

**P1. [Corregido en la etapa 3] La partida no se guarda** (`storage.cpp:3`). `loadPet` siempre reinicia y `savePet` está vacía.

**P2. `BAT_EN` (GPIO2) no se activa.** Waveshare lo identifica como control de batería. Si funciona como retención de alimentación, con batería el equipo se apagaría al soltar PWR. *Hay que confirmarlo en la placa o el esquema.* Además, PWR ya se usa para dormir. **Aplazado** hasta disponer de batería.

### Prioridad media

**P3. [Corregido en la etapa 2] Dibujo lento y bloqueante** (`display.cpp:7`). Cada píxel requiere al menos 8 bytes de SPI en lugar de 2: un mínimo teórico de 26 ms por sprite frente a 6,6 ms en bloque. El tiempo real será mayor y está por medir. Mientras dibuja no se leen los botones, de modo que una pulsación muy breve puede perderse.

**P4. [Corregido en la etapa 1] Fotograma incorrecto al despertar** (simulado). La secuencia es `wake_up → sleep_01 → happy_01`: al terminar una animación puntual se muestra la base antigua hasta la siguiente vuelta del bucle. Se vería como un destello de la mascota dormida.

**P5. [Corregido en la etapa 2; confirmado antes en la placa] Parpadeo de los indicadores** (`display.cpp:14`). Se pinta la franja de blanco y se redibuja 20 veces por segundo.

**P6. [Corregido en la etapa 4] Se puede jugar sin energía** (simulado). Con energía 0, jugar sigue sumando felicidad y no tiene coste.

### Prioridad baja

**P7. [Corregido en la etapa 1] Animación puntual omitida en casos raros** (simulado). `start()` usa `millis()` y `updateAnimation()` usa el `now` tomado al inicio del bucle. Si cambia el milisegundo entre ambos, la resta desborda y se salta un fotograma; con `WakeUp`, la animación entera. La ventana es muy corta.

**P8. [Corregido en la etapa 2] Redibujos inútiles.** Sad tiene un solo fotograma, pero se vuelve a enviar cada 650 ms (16 veces en 10 s).

**P9. [Corregido en la etapa 4] Hambre, cansancio y tristeza se ven igual.** Las tres usan el sprite Sad; solo las barras las distinguen.

**P10. [Corregido en la etapa 3] Las barras arrancan siempre en 100** (`display.cpp:6`). Al existir guardado, bajarán visiblemente desde 100 en cada arranque.

**P11. [Corregido en la etapa 1: avisa por el puerto serie] No se comprobaba `gfx->begin()`.** Un fallo de pantalla pasaría inadvertido.

**P12. Mensajes serie quizá invisibles.** En la placa genérica, «USB CDC On Boot» está desactivado; si se usa el USB nativo hay que activarlo.

**P13. [Aplazado] Equilibrio del juego.** La felicidad no baja hasta que la saciedad es menor de 30, y dormida no baja nunca. Puede ser intencionado.

### Código duplicado o sin uso

- [Corregido en la etapa 4] `blink`, `eat_03` y `eat_04` son **idénticos**: 32 KB repetidos, y la segunda mitad de la animación de comer es en realidad una cara parpadeando. No es intencionado. Los PNG de `mascota_bk` también son idénticos entre sí, así que no hay original que recuperar: hay que dibujar los dos fotogramas.
- En `input.cpp`, los bloques de alimentar y jugar repiten el mismo patrón. Es aceptable.
- `jugar()` comprueba `durmiendo` y `updateInput` también; `alimentar()` no lo comprueba.
- `drawPetStatus` recibe `Pet` y no lo usa.
- `Sad`, `Angry` y `Dizzy` están en bucle con un solo fotograma.
- Varias funciones comparten línea, lo que dificulta leer errores, depurar y comparar cambios en Git.

## 8. Recomendaciones

1. Probar V0.4 en la placa y anotar el resultado antes de cambiar nada.
2. Anotar en el README la placa, las opciones del IDE y las versiones probadas.
3. Guardar con `Preferences`, incluida en el core. Añadir número de versión y validar los datos leídos. Escribir solo si hay cambios, para limitar el desgaste de la flash.
4. Dibujar el sprite por bloques con funciones que GFX ya ofrece, sin cambiar de librería.
5. Refrescar los indicadores solo cuando cambien.
6. Hacer cambios pequeños, con un commit y una prueba en placa por cada uno.
7. No actualizar core ni GFX durante la estabilización.

## 9. Plan de desarrollo por etapas

Cada etapa termina compilando, probada en la placa y con su commit. Se mantienen pines, librerías y organización.

| Etapa | Contenido | Resuelve | Se da por buena cuando |
|---|---|---|---|
| **0. Referencia** | Probar V0.4 en placa, confirmar modelo y opciones del IDE; etiquetar `v0.4` | P12 | Hay una lista de lo que funciona de verdad |
| **1. Correcciones mínimas** (hecha y probada en placa) | Transición tras animaciones y desfase del reloj | P4, P7, P11 | Despertar no muestra la cara dormida |
| **2. Pantalla** (hecha y probada en placa) | Sprite por bloques, indicadores solo al cambiar, sin redibujos inútiles | P3, P5, P8 | Misma imagen, sin parpadeo; tiempo medido antes y después |
| **3. Guardado** (hecha y probada en placa) | `Preferences`, versión, validación y valores iniciales de las barras | P1, P10 | Los valores sobreviven a un reinicio y los datos dañados no lo bloquean |
| **3b. Tiempo apagada** (aplazada hasta tener batería) | Guardar la hora, obtenerla al arrancar y aplicar el tiempo transcurrido con ritmo reducido y límite | – | Tras horas desenchufada, el cambio es el esperado; sin hora fiable, no se aplica ninguno |
| **4. Reglas de juego** (hecha y probada en placa) | Límite al jugar, equilibrio, animaciones diferenciadas, Angry, Dizzy y Love; dibujar `eat_03` y `eat_04` | P6, P9, P13 | Cada estado se reconoce a simple vista |
| **5. Ampliaciones** | Una cada vez: edad, batería (P2, cuando se disponga de ella), ahorro de energía, sonido (hecho y probado en placa), acelerómetro (hecho y probado en placa) | – | Sin regresiones respecto a la etapa 4 |

Dar formato al código (una función por bloque) puede hacerse tras la etapa 1, en un commit propio y sin cambios de lógica.

### Decisiones tomadas (23-12-2026)

- **Batería:** todavía no hay. P2 se aplaza.
- **Tiempo con el equipo apagado:** debe transcurrir para la mascota (etapa 3b). La sincronización de hora y el ritmo se aplazan hasta disponer de batería.
- **`eat_03` y `eat_04`:** no debían ser iguales a `blink`. Hay que dibujarlos.

### Condicionantes del tiempo apagada

- La documentación de Waveshare no menciona ningún reloj con pila propia. Al desenchufar el USB sin batería, el ESP32 pierde la hora: para saber cuánto ha pasado necesita obtenerla de fuera. La opción recomendada es WiFi + NTP, con funciones incluidas en el core.
- Con el ritmo actual (1 punto cada 10 s), cualquier necesidad llega a 0 en unos 17 minutos. Sin un ritmo reducido y un límite, la mascota amanecería siempre a cero.

### Decisiones pendientes

- ¿Se acepta conectar a WiFi al arrancar para obtener la hora?
- ¿Cuánto debe empeorar tras una noche apagada?
- ¿Puede morir o enfermar la mascota?
