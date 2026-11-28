<div align="center">

<img src="img/carcasa-a.gif" width="420" alt="Carcasa A girando y despiezándose">

# Carcasa A · Ranura vertical

*La de toda la vida: se cuelga en la pared y no molesta.*

`6 piezas` · `47 × 49 × 90 mm` · `instalada en el cubo` · `pared`

</div>

---

Es el diseño de partida y el más sobrio. Una caja de esquinas redondeadas con una
ranura en el techo: dejas caer el llavero, oyes el clic del microswitch y el LED
verde se pone a parpadear hasta que Telegram confirma el aviso.

Lo interesante está dentro. El mecanismo va en un **cartucho** que se imprime
aparte, tumbado, para que la ranura salga lisa y no haya que tender un puente de
22 mm sobre ella. Si el llavero no hace clic, reimprimes el cartucho (unos
10 g) y no la caja entera. B y C usan este mismo cartucho.

## Las piezas

| | Pieza | Color | Cómo se imprime |
|:-:|---|---|---|
| 1 | Cuerpo | azul violeta | cara frontal sobre la cama |
| 2 | Cartucho del mecanismo | negro | tumbado de lado, **con soportes** |
| 3 | Frontal con el QR y los LED | blanco + negro | cara trasera sobre la cama; cambio a negro en la capa del QR |
| 4 | Tapa trasera | negro | cara de la pared sobre la cama, **con soportes** |
| 5 | Empujador | blanco | de pie, sobre el extremo de la cola |
| 6 | Flecha doble (meter / sacar) | blanco | plana |

El modelo está pensado para no necesitar soportes: ninguna cara baja de 45° y
ningún puente pasa de 10 mm, salvo el agujero del USB (13,5 mm). Aun así, la que
está en el cubo se imprimió con el **cartucho** y la **tapa trasera** con los
soportes automáticos del laminador activados, y salieron bien. Si es tu primera
vez, haz lo mismo; las otras cuatro piezas no los necesitan.

## Montarla

1. Mete los 4 insertos M3 en el cuerpo con el soldador.
2. Pon el empujador en su guía y atornilla el microswitch al cartucho. La
   cola del empujador queda apoyada en el rodillo.
3. Desliza el cartucho por detrás hasta que apoye en su nervio y pégalo.
4. Centra el frontal con dos trocitos de filamento de 1,75 mm y pégalo. Los
   LED de 5 mm se meten desde dentro: pasan por el agujero y la pestaña los
   para.
5. Pega la flecha encima del frontal, entre él y la ranura, centrada igual:
   dos trocitos de filamento en sus agujeros.
6. Coloca la protoboard en la tapa y ciérrala encajando antes la lengüeta del
   techo del cartucho en el alojamiento del canto superior de la tapa. Aprieta
   los 4 tornillos M3 y cuélgala por los dos ojales.

### El QR en dos colores con un solo extrusor

El frontal es una placa blanca de 1,6 mm y el QR sale encima en relieve de
0,6 mm. Basta con cambiar el filamento a mano una vez, cuando la placa ya está
hecha. Con capas de 0,2 mm:

| Capas | Altura | Qué se imprime | Filamento |
|---|---|---|---|
| 1 a 8 | 0 – 1,6 mm | la placa | blanco |
| 9 a 11 | 1,6 – 2,2 mm | los cuadraditos del QR | negro |

1. Lamina el frontal con la cara trasera sobre la cama y capas de 0,2 mm.
2. Pon la pausa al principio de la **capa 9** (la que termina a **1,8 mm**):
   - **PrusaSlicer, OrcaSlicer o Bambu Studio:** en la vista previa sube el
     deslizador vertical hasta 1,80 mm y pulsa el **+** (cambio de color,
     `M600`). Si tu impresora no entiende `M600`, clic derecho sobre el **+** y
     elige *Añadir pausa* (`M601`).
   - **Cura:** *Extensiones → Post-procesado → Modificar G-code → Añadir
     script → Pausa a altura*, en modo *capa* y capa **9** (o altura 1,8 mm).
3. Cuando la impresora se pare y aparque el cabezal, saca el blanco con la
   boquilla caliente, mete el negro y empuja hasta que salga negro limpio.
   Quita el hilo que cuelga de la boquilla con unas pinzas y reanuda.
4. Antes de pegarlo, prueba el QR con el móvil.

Mejor negro que azul galaxia: con la purpurina el contraste baja y al móvil le
cuesta más leerlo. Si prefieres pegatina, desactiva *QR del canal en relieve*
en Onshape y la placa vuelve a llevar el rebaje de 30 mm.

La flecha es otra pieza, así que puede ir del color que quieras sin pausas.
Sobre el cuerpo azul violeta, en blanco se ve de lejos.

## Archivos

- [`carcasa_llaves_esp32.fs`](carcasa_llaves_esp32.fs): el modelo paramétrico
  (FeatureScript de Onshape). Todas las holguras son parámetros.
- [`stl/`](stl): las 6 piezas listas para laminar, en posición de montaje
  (gíralas en el laminador).
- [`detalles-tecnicos.md`](detalles-tecnicos.md): cotas, auditoría completa y
  el porqué de cada cambio.

> Las holguras siguen siendo las supuestas. Si la imprimes, apunta cómo te ha
> salido en [docs/calibracion.md](../../docs/calibracion.md): nos sirve para las
> tres carcasas.

<p align="center"><sub><a href="../../README.md">← KEEEI</a> · Otras opciones: <a href="../b-organica">B · canto rodado</a> · <a href="../c-mascota">C · Keko</a></sub></p>
