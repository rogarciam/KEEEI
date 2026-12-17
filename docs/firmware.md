# Firmware

C99 casi todo (`LedManager.c`, `SensorManager.c`), con un poco de C++ allí donde
mandan las librerías de Arduino (`main.cpp`, `TelegramManager.cpp`). Las
cabeceras llevan `extern "C"` para que los dos mundos se entiendan.

| Módulo | Qué hace |
|---|---|
| `SensorManager` | Lee el microswitch por sondeo, con antirrebote de 80 ms, y guarda o lee el último estado en la NVS |
| `LedManager` | Gestiona los LED sin bloquear: fijo, parpadeo rápido (5 Hz) y lento (1 Hz) |
| `TelegramManager` | Wifi y HTTPS. Antes de publicar borra el mensaje anterior, cuyo id también guarda en la NVS |
| `WebManager` | Opcional. Envía el estado a la cabecera de ieeesbuz.es desde su propia tarea |
| `main.cpp` | La máquina de estados en `loop()` y una tarea de FreeRTOS que envía los mensajes |

## La máquina de estados

Cada vuelta de `loop()` mira el sensor y hace lo que toca según el estado:

| Estado | Qué hace | Pasa a |
|---|---|---|
| `INICIALIZANDO` | Espera al wifi (los dos LED lentos) | `REPOSO` al conectar; `ERROR` si tarda más de 15 s |
| `REPOSO` | Compara el sensor con el último estado guardado en la NVS | `LLAVES_*` si coinciden; `TRAMITANDO_*` si no |
| `LLAVES_PUESTAS` / `LLAVES_QUITADAS` | LED fijo. Espera a que el sensor diga lo contrario | `TRAMITANDO_*` del estado contrario |
| `TRAMITANDO_PUESTAS` / `TRAMITANDO_QUITADAS` | Encola el mensaje y parpadea mientras se envía | `LLAVES_*` si Telegram confirma (y lo guarda en la NVS); `ERROR` si falla |
| `ERROR` | Los dos LED rápidos. Reintenta el wifi cada 10 s | `REPOSO` cuando se recupera; reinicia el ESP32 tras 5 intentos de wifi |

En `LLAVES_*` se compara el **nivel** del sensor, no el cambio: si alguien mete
y saca las llaves mientras se envía el mensaje anterior, al terminar se ve que
no coinciden y se manda el aviso correcto.

Detalles que conviene saber antes de tocar nada:

- **El estado bueno es el de la NVS**, no el de la RAM. Solo se escribe cuando
  Telegram confirma el envío. Si falla, al volver a `REPOSO` el sensor no
  coincide con la NVS y el aviso se repite solo. Así no se pierde ningún
  cambio aunque se vaya la luz a mitad.
- **El envío no bloquea el bucle.** `loop()` mete el mensaje en una cola de 5
  huecos y una tarea de FreeRTOS en el núcleo 0 lo envía, con 3 intentos.
  Mientras tanto los LED siguen parpadeando con `millis()`; no hay ningún
  `delay()` en el bucle principal.
- **Los mensajes caben en 64 bytes** (`mensaje_telegram_t.texto`). Ojo: cada
  emoji ocupa 4.
- **Sin ISR.** Antes el sensor iba por interrupción; ahora se lee por sondeo
  con antirrebote de 80 ms, que con un microswitch de rodillo es más
  predecible.

## El estado en la web

Con `WEB_URL` y `WEB_CLAVE` en `secrets.h`, la cabecera de
[ieeesbuz.es](https://ieeesbuz.es) muestra «Taller abierto» o «Taller cerrado».
El motivo está en la [ADR 0010](decisiones/0010-estado-en-la-web.md).

- **Qué envía:** un `POST` con `1` (llaves puestas) o `0`, al cambiar y cada
  5 minutos. Si falla, lo repite a los 30 segundos. La web da el estado por
  perdido a los 15 minutos sin noticias.
- **No toca la máquina de estados.** `loop()` le pasa el sensor ya filtrado y
  una tarea aparte hace el envío. Si la web falla, ni Telegram ni los LED se
  enteran; por el puerto serie sale el código HTTP.
- **Dos conexiones TLS a la vez** ocupan unos 90 kB. Con menos de 100 kB libres,
  el envío a la web se deja para el siguiente intento.

## Pines

| Señal | GPIO | Nota |
|---|---|---|
| Microswitch | 19 | `INPUT_PULLUP`: LOW = llaves dentro |
| LED verde | 25 | HIGH = encendido |
| LED rojo | 26 | HIGH = encendido |
