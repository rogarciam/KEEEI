<div align="center">

<img src="docs/img/carcasa-a.gif" width="320" alt="KEEEI girando y despiezándose">

# KEEEI

**¿Hay alguien en el cubo?** Pregúntaselo a las llaves.

[![Canal de Telegram](https://img.shields.io/badge/canal-Telegram-26A5E4?logo=telegram)](https://t.me/+d0Bn9vQw8NdlMzM0)
[![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP32-orange?logo=platformio)](docs/compilar.md)
[![Impresión 3D](https://img.shields.io/badge/carcasa-sin%20soportes-3A3FD0)](#las-carcasas)

</div>

KEEEI es el llavero conectado del cubo de la IEEE SB Unizar. Quien abre deja
las llaves en la ranura y quien se va se las lleva. Cada vez que entran o salen,
el canal de Telegram se actualiza solo y muestra un único mensaje, el último:

| Llaves dentro | Llaves fuera |
|:---:|:---:|
| 🟢 **Hay alguien en el cubo.** | 🔴 **No hay nadie en el cubo.** |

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

## Las carcasas

Hay tres diseños en estudio, cada uno en su rama. Comparten electrónica y el
mismo **cartucho** con la ranura y el microswitch, que se imprime aparte para
poder recalibrarlo sin reimprimir la caja. Todos se imprimen sin soportes, en
piezas de colores que se pegan.

<table>
<tr>
<td align="center" width="33%"><img src="docs/img/carcasa-a.gif" height="200"><br><b>A · Ranura vertical</b><br>De pared, sobria · 6 piezas<br><a href="https://github.com/rogarciam/KEEEI/tree/carcasa/a-ranura-vertical/modelos-3d/a-ranura-vertical">ver la carcasa</a></td>
<td align="center" width="33%"><img src="docs/img/carcasa-b.gif" height="200"><br><b>B · Canto rodado</b><br>De pared, orgánica · 6 piezas<br><a href="https://github.com/rogarciam/KEEEI/tree/carcasa/b-organica/modelos-3d/b-organica">ver la carcasa</a></td>
<td align="center" width="33%"><img src="docs/img/carcasa-c.gif" height="200"><br><b>C · Keko</b><br>De mesa, un robotito · 9 piezas<br><a href="https://github.com/rogarciam/KEEEI/tree/carcasa/c-mascota/modelos-3d/c-mascota">ver la carcasa</a></td>
</tr>
</table>

Cada carcasa trae su modelo paramétrico de Onshape, los STL y las
instrucciones de impresión y montaje.

## Montar uno

1. **Electrónica:** microswitch al GPIO 19, LED verde al 25 y rojo al 26
   ([hardware](docs/hardware.md)).
2. **Telegram:** añade el bot al canal como administrador y apunta el `chat_id`
   ([telegram](docs/telegram.md)).
3. **Claves:** copia `include/secrets.h.example` a `include/secrets.h` y
   rellénalo. Está en `.gitignore`: no se sube nunca.
4. **Firmware:** `pio run -t upload` ([compilar](docs/compilar.md)).
5. **Carcasa:** elige una de las tres, imprime y monta.

## Más

- [docs/decisiones](docs/decisiones/README.md): por qué está hecho así, una
  ficha por decisión.
- [docs/calibracion.md](docs/calibracion.md): si imprimes una carcasa, apunta
  aquí cómo te ha salido.
- [docs/poster](docs/poster/README.md): pósteres A3 con el QR del canal.
- [CONTRIBUTING.md](CONTRIBUTING.md): cómo proponer cambios.

Licencia pendiente: la propuesta es MIT para el firmware y CC BY-SA 4.0 para
modelos y documentación ([ADR 0004](docs/decisiones/0004-licencias.md)). El
nombre y el logo de IEEE son marcas registradas.

<div align="center"><sub>Hecho en la IEEE Student Branch de la Universidad de Zaragoza.</sub></div>
