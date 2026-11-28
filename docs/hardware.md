# Hardware

Todo va soldado en una perfboard de 40 × 50 mm, la que esperan las tres carcasas.

## Lista de materiales

| Cant. | Pieza | Nota |
|---:|---|---|
| 1 | ESP32 NodeMCU-32S (USB-C) | Va pinchado en pines hembra, así se puede cambiar |
| 2 | Tiras de 6 pines hembra (8,5 mm de alto) | Bastan dos, una por lado: ver más abajo |
| 1 | Perfboard de 40 × 50 mm | |
| 1 | Microswitch KW12-3 con rodillo | Se atornilla al cartucho con 2 tornillos M2 × 10 |
| 1 | LED verde de 5 mm + resistencia | 150–220 Ω (47–68 Ω si es de los de 3 V) |
| 1 | LED rojo de 5 mm + resistencia | 150–220 Ω |
| 4 | Insertos térmicos M3 (agujero de Ø 4 mm) | En las esquinas del cuerpo |
| 4 | Tornillos M3 × 6 de cabeza alomada (ISO 7380) | Cierran la tapa; la cabeza cabe en su avellanado |
| — | Filamento blanco, negro y azul violeta | PETG o PLA, boquilla de 0,4 mm |
| — | Un trozo de filamento de 1,75 mm | Pasadores para centrar las piezas pegadas |

Cada carcasa añade su propia tornillería (pletina, tuercas de lastre...). Está
en el README de su carpeta en `modelos-3d/`.

## Conexiones

```
            ESP32
  GPIO19 ───────────── NO  ┐
                           │ microswitch
  GND ──────────────── COM ┘

  GPIO25 ── R ── ▶|── GND   LED verde
  GPIO26 ── R ── ▶|── GND   LED rojo
```

- El microswitch cierra a GND cuando entran las llaves. El firmware usa el
  pull-up interno, así que no hace falta resistencia externa.
- La resistencia de los LED depende del LED que tengas. Con 3,3 V, entre 100 y
  220 Ω suele ir bien. **Apunta la que hayas puesto** en
  [calibracion.md](calibracion.md), para que quede documentada.
- El ESP32 se alimenta por su USB-C. Las carcasas dejan paso para la clavija.

## Dónde va cada cosa (carcasa A)

La perfboard se apoya en la tapa trasera, con la cara de soldaduras hacia la
tapa (quedan unos 4 mm de hueco) y las cuatro esquinas de 6 × 6 mm libres por
los dos lados, que es donde están los tetones de los tornillos.

- **ESP32:** centrado, con el USB-C hacia abajo y a ras del borde inferior de
  la placa, para que la clavija entre por el agujero del cuerpo.
- **Pines hembra:** no hace falta poner la tira entera. Con dos tiras de 6 por
  lado se sujeta de sobra y se saca más fácil. Contando desde el extremo
  opuesto al USB (compruébalo en la serigrafía de tu placa):
  - fila del GPIO 25/26: posiciones 9 a 14 (25, 26, 27, 14, 12, GND);
  - fila del GPIO 19: posiciones 7 a 12 (GND, 19, 18, 5, 17, 16).

  Los pines que no entran en ningún zócalo quedan a unos 2,5 mm de la placa:
  no pongas nada alto debajo del ESP32 y, si pasan cables por ahí, tápalo con
  cinta Kapton. Suelda las tiras con el ESP32 pinchado para que queden rectas.
- **Resistencias y conectores:** en las franjas de los lados del ESP32.
- **LED:** entran desde dentro por los agujeros del frontal y se fijan con una
  gota de cola caliente. Déjales cables de unos 7 cm hasta la placa.
- **Microswitch:** cables de unos 8 cm, pasando por detrás del cartucho.
- Si usas conectores Dupont para los LED y el microswitch, podrás abrir la
  caja sin desoldar nada.
