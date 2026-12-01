<div align="center">

<img src="modelos-3d/a-ranura-vertical/img/carcasa-a.gif" width="320" alt="Carcasa de KEEEI girando y despiezándose">

# KEEEI

**¿Hay alguien en el cubo?** Pregúntaselo a las llaves.

[![Canal de Telegram](https://img.shields.io/badge/canal-Telegram-26A5E4?logo=telegram)](https://t.me/+d0Bn9vQw8NdlMzM0)
[![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP32-orange?logo=platformio)](docs/compilar.md)

[English](README.md) · **Español**

</div>

KEEEI es el llavero conectado del cubo de la IEEE SB Unizar. Quien abre deja
las llaves en la ranura y quien se va se las lleva. Cada vez que entran o salen,
el canal de Telegram se actualiza solo y muestra un único mensaje, el último:

| Llaves dentro | Llaves fuera |
|:---:|:---:|
| 🟢 **Hay alguien en el cubo.** | 🔴 **No hay nadie en el cubo.** |

<p align="center"><img src="docs/img/instalado.jpg" width="420" alt="KEEEI colgado en la pared del cubo, con las llaves dentro y el LED verde encendido"><br><sub>El de verdad, en el cubo (QR tapado).</sub></p>

## Cómo funciona

Un ESP32 lee un microswitch que pisa el llavero y publica el estado en el canal.
Guarda el último estado en flash, así que tras un corte de luz o de wifi solo
avisa si algo ha cambiado de verdad.

| LED | Significa |
|---|---|
| Verde o rojo fijo | Llaves dentro o fuera, aviso enviado |
| Verde o rojo parpadeando rápido | Enviando el aviso |
| Los dos parpadeando rápido | Sin wifi o sin Telegram, reintentando |
| Los dos parpadeando lento | Arrancando |
| Los dos encendidos fijos | Recibiendo firmware nuevo por wifi |

## La carcasa

La que está colgada en el cubo es la **A · Ranura vertical**: una caja de pared
de 47 × 49 × 90 mm en 6 piezas. El mecanismo va en un cartucho aparte, así que
si el llavero no hace clic reimprimes solo esa pieza.

➡️ [Piezas, impresión y montaje de la carcasa A](modelos-3d/a-ranura-vertical)

### Otras dos opciones

Durante el diseño salieron otras dos. Usan la misma electrónica y el mismo
cartucho, pero **no se han impreso todavía**.

<table>
<tr>
<td align="center" width="50%"><img src="modelos-3d/b-organica/img/carcasa-b.gif" height="200" alt="Carcasa B"><br><b>B · Canto rodado</b><br>De pared, con forma de piedra de río · 6 piezas<br><a href="modelos-3d/b-organica">ver la carcasa</a></td>
<td align="center" width="50%"><img src="modelos-3d/c-mascota/img/carcasa-c.gif" height="200" alt="Carcasa C"><br><b>C · Keko</b><br>De mesa, un robotito que se come las llaves · 9 piezas<br><a href="modelos-3d/c-mascota">ver la carcasa</a></td>
</tr>
</table>

## Hazte uno

¿Quieres uno para tu asociación, tu piso o tu taller? Esto es todo lo que hace
falta, en orden:

1. **Compra el material.** Un ESP32, un microswitch de rodillo, dos LED, una
   perfboard pequeña y unos tornillos. La lista completa está en
   [hardware](docs/hardware.md).
2. **Imprime la carcasa.** Elige una de las tres. Cada una trae los STL, cómo
   orientar cada pieza y si necesita soportes.
3. **Suelda la electrónica.** Microswitch al GPIO 19, LED verde al 25 y rojo
   al 26. Dónde va cada cosa dentro de la caja: [hardware](docs/hardware.md).
4. **Crea el canal de Telegram** y añade tu bot como administrador
   ([telegram](docs/telegram.md)).
5. **Pon tus claves.** Copia `include/secrets.h.example` a `include/secrets.h`
   y rellena el wifi, el token y el `chat_id`. Está en `.gitignore`, así que no
   se sube nunca.
6. **Carga el firmware.** La primera vez por USB; después ya puedes
   actualizarlo por wifi ([compilar](docs/compilar.md)).
7. **Móntalo y cuélgalo.** Mete y saca las llaves un par de veces y comprueba
   que el canal cambia.

Si te atascas, la tabla de [*Si algo va mal*](docs/compilar.md#si-algo-va-mal)
cubre los fallos típicos. Y si lo montas, cuéntanos cómo te salieron las piezas
en [calibracion.md](docs/calibracion.md): nos ayuda a ajustar las holguras.

## El repositorio

| Carpeta | Qué hay |
|---|---|
| `src/`, `include/`, `platformio.ini` | El firmware ([cómo está hecho](docs/firmware.md)) |
| `modelos-3d/` | Las tres carcasas (modelo de Onshape, STL e instrucciones) y los scripts de render |
| `docs/` | Hardware, Telegram, compilar, [decisiones](docs/decisiones/README.md) y [pósteres](docs/poster/README.md) |

## Lo que he aprendido

RTOS, máquinas de estados, OTA, NVS, HTTPS, soldadura y diseño para impresión
3D, ordenado según el [Embedded Engineering Roadmap](https://github.com/m3y54m/Embedded-Engineering-Roadmap):
[docs/aprendizajes.md](docs/aprendizajes.md).

¿Quieres proponer un cambio? Mira [CONTRIBUTING.md](CONTRIBUTING.md).

## Licencia

El firmware está bajo [MIT](LICENSE). Los modelos 3D, pósteres y
documentación, bajo [CC BY-SA 4.0](LICENSE-CC-BY-SA.md). El nombre y el logo
de IEEE son marcas registradas de IEEE y ninguna de las dos licencias los
cubre.

<div align="center"><sub>Hecho en la IEEE Student Branch de la Universidad de Zaragoza.</sub></div>
