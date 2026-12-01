# Lo que he aprendido con KEEEI

KEEEI empezó como un llavero con un microswitch y acabó tocando bastantes
casillas del [Embedded Engineering Roadmap](https://github.com/m3y54m/Embedded-Engineering-Roadmap).
Aquí van, agrupadas con los nombres que usa el roadmap, con dónde están en el
código y qué haría distinto la próxima vez.

| Área del roadmap | Qué he practicado | Dónde |
|---|---|---|
| Programming Languages › **C** | Módulos en C99 con interfaz limpia, mezclados con C++ de Arduino mediante `extern "C"` | `src/*.c`, `include/*.h` |
| Programming Fundamentals › **State Machines** | Máquina de estados no bloqueante en `loop()` | `src/main.cpp` |
| Operating Systems › **FreeRTOS** e **IPC** | Una tarea fijada al núcleo 0 que envía los mensajes y una cola de 5 huecos entre ella y el bucle principal | `Task_Telegram` en `main.cpp` |
| Microcontrollers › **GPIO** | Entrada con pull-up interno y dos salidas para los LED | `SensorManager.c`, `LedManager.c` |
| Microcontrollers › **Timers** | Parpadeos y antirrebote con `millis()`, sin un solo `delay()` en el bucle | `LedManager.c`, `SensorManager.c` |
| Microcontrollers › **Bootloader / DFU** | Actualización por wifi (OTA) con contraseña, usando las dos particiones de aplicación del ESP32 | `ota_atender()` en `main.cpp` |
| Memory Technologies › **Flash Memory** | Guardar el último estado en la NVS y escribir solo cuando cambia, para no gastar la flash | `sensor_manager_nvs_*` |
| Wireless Protocols › **Wi-Fi** | Conexión, reconexión y estados de error | `TelegramManager.cpp` |
| **Network Protocols** | HTTPS contra la API de Telegram, verificando el certificado raíz del servidor | `TelegramManager.cpp` |
| Prototyping Skills › **Soldering** | Perfboard con el ESP32 sobre pines hembra para poder cambiarlo | [hardware.md](hardware.md) |
| Electronics › **Electronics Fundamentals** | Cálculo de la resistencia de cada LED | [hardware.md](hardware.md) |
| Prototyping Skills › **Hardware Design Basics** | Carcasa paramétrica en Onshape (FeatureScript), pensada para imprimirse en FDM | `modelos-3d/` |
| Development Environments › **PlatformIO** | Entornos para subir por USB y por wifi | `platformio.ini` |
| Version Control Systems › **Git** | Ramas por opción, fusionarlas en carpetas y reescribir la historia | [ADR 0009](decisiones/0009-carcasas-en-carpetas.md) |
| **Soft Skills** | Decisiones documentadas (ADR), feedback de los compañeros y un README pensado para quien llega | [decisiones](decisiones/README.md) |

## Las tres lecciones que más me han servido

### 1. Un antirrebote simple está bien; el fallo estaba en otro sitio

El antirrebote es de los más sencillos: un cambio solo cuenta si la lectura se
mantiene igual 80 ms. Con un microswitch de rodillo es suficiente.

Cuando un compañero vio que, metiendo y sacando las llaves muy rápido, el LED se
quedaba verde sin llaves, la culpa no era del antirrebote. Era de la máquina de
estados. Mientras se enviaba el mensaje a Telegram (1-2 s) se ignoraban los
eventos del sensor. Si la llave salía en ese rato, el **flanco** se perdía y el
estado siguiente se quedaba esperándolo para siempre. La solución fue comparar
el **nivel** (cómo está el sensor ahora) en vez de esperar el flanco. La lección:
los eventos se pueden perder, los niveles no.

### 2. Repartir trabajo entre tareas obliga a pensar en cómo se comunican

El envío por HTTPS tarda y bloquea, así que va en su propia tarea de FreeRTOS. El
bucle principal sigue leyendo el sensor y haciendo parpadear los LED. La
petición viaja por una cola, que es segura entre tareas.

La respuesta, en cambio, vuelve por dos variables `volatile` que tocan las dos
tareas. En la práctica funciona, pero `volatile` no garantiza la sincronización
entre tareas. Lo correcto sería una segunda cola o una *task notification*.

### 3. Actualizar sin cable cambia cómo trabajas

Con la caja colgada en la pared, cada cambio por USB era descolgarla y abrirla.
Con la OTA se compila desde VS Code y se sube por wifi. El ESP32 escribe el
firmware nuevo en la otra partición de aplicación y solo arranca desde ella si
ha llegado entera.

Probada en el aparato instalado: subida por wifi, segunda subida para
deshacerla, contraseña incorrecta rechazada y el ESP32 sigue en marcha.

## Lo siguiente, si quisiera seguir

Casillas del roadmap que este proyecto deja a mano:

- **Watchdog:** si la tarea de Telegram se cuelga, que el ESP32 se reinicie solo.
- **Interrupts:** leer el microswitch por interrupción y comparar con el sondeo actual.
- **Power Management:** *light sleep* entre eventos.
- **Testing / CI/CD:** pruebas unitarias de la máquina de estados en `test/` y
  una GitHub Action que compile en cada push.
- **Debugging › JTAG / GDB:** depurar el ESP32 paso a paso en vez de con `Serial`.
- **CoAP & MQTT:** publicar el estado en un broker además de en Telegram.
