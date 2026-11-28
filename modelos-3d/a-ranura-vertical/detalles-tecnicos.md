# Carcasa A · Ranura vertical con leva lateral

El llavero entra por arriba en una ranura vertical. Cerca del fondo empuja de lado
un **empujador** con cuña doble que corre en una guía horizontal y acciona el
rodillo del microswitch KW12-3. Un tope en el empujador protege la palanca
(margen de reposo de 1,5 mm sobre el clic y sobrecarrera de 0,8 mm).

- Fuente: [`carcasa_llaves_esp32.fs`](carcasa_llaves_esp32.fs) (FeatureScript, Onshape)
- Medidas exteriores con los valores por defecto: unos **47 × 49 × 90 mm** (ancho × fondo × alto, con el frontal)
- Material de referencia: PETG, boquilla de 0,4 mm, capa de 0,2 mm
- Montaje: dos ojales en la tapa trasera para colgarla en la pared

## Piezas y orientación de impresión (ADR 0005)

| Pieza | Color sugerido | Orientación | ¿Soportes? |
|---|---|---|---|
| Cuerpo | Azul eléctrico | Cara frontal sobre la cama | No |
| Cartucho mecanismo | Azul o blanco | Tumbado sobre su costado izquierdo | Pensado sin (puentes ≤ 6,2 mm); la instalada se imprimió con soportes automáticos |
| Frontal | Blanco | Cara trasera sobre la cama (cara vista arriba) | No |
| Tapa trasera | Azul eléctrico | Cara de pared sobre la cama | Pensada sin; la instalada se imprimió con soportes automáticos |
| Empujador | Cualquiera | De pie, sobre el extremo de la cola (tope con bisel de 45°) | No |

**Montaje:** 1) insertos M3 en el cuerpo; 2) empujador en la guía y switch
atornillado en el cartucho; 3) cartucho dentro del cuerpo por detrás hasta que
apoye en el nervio, pegado; 4) frontal pegado sobre la cara frontal, centrado con 2 pasadores de filamento, y los LED desde dentro;
5) protoboard en la tapa y tapa atornillada.

## Iteración 2, tras la primera impresión (2026-11-22)

Acabados y holguras, bien. Cambios:

| # | Problema | Cambio |
|---|---|---|
| 1 | La franja de techo del cartucho acababa suelta junto a la tapa y flexaba | Lengüeta de 1,05 × 1,9 mm en todo el ancho del extremo de la franja, que entra en un alojamiento del canto superior de la tapa trasera (0,8 mm de tapa por encima y por detrás, holgura de ajuste firme en Z y 0,3 mm en Y para que la cadena de topes no sea hiperestática). Si la pared o la tapa son demasiado finas, la feature avisa y la quita |
| 2 | El empujador se escondía en el cartucho: había hueco hasta el rodillo | Cola de 6,2 mm por detrás del tope (parámetro *Empujador: cola por detras del tope*). El tope sigue a la misma distancia de la punta. Su cara trasera pasa a bisel de 45° para imprimirlo de pie sobre la cola. Que sobraran 6,2 mm indica que el switch real está más atrás que en el modelo (los agujeros de montaje son provisionales) |
| 3 | Agujeros de LED medidos a 2,5 mm (modelo 3,1) y LED de 5 mm | Agujero nominal de 5,8 mm: con la misma contracción sale a unos 5,2 mm, el LED pasa y su pestaña de 5,8 lo para. LED subidos a 41 mm |
| 4 | QR del canal de Telegram en el frontal | QR de 25 × 25 módulos (1,2 mm) en relieve de 0,6 mm, con 2 módulos de margen blanco, sacado de `doc/keei_telegramchannel_qrcode.svg`. Una sola pieza con cambio de filamento en la capa de 1,6 mm. Dos piezas no sirven: las zonas blancas del QR son islas sueltas |
| 5 | Indicación de uso | Pictograma en relieve sobre los LED: flecha hacia abajo y un llavero con su anilla |

## Iteración 3: frontal como antes y flecha aparte (2026-11-24)

| # | Problema | Cambio |
|---|---|---|
| 1 | El pictograma (llavero y flecha) no se entendía y alargaba mucho el frontal | Fuera. En su lugar, pieza nueva **Flecha**: flecha doble vertical (meter / sacar) de 24 × 12 mm y 1,6 mm de grosor, que se pega en la cara frontal entre el frontal y la ranura (centro a 66 mm), centrada con 2 pasadores de filamento a ±8 mm. Al ser otra pieza, va en un color que contraste con el cuerpo |
| 2 | Las medidas del frontal de la iteración 1 eran mejores | El contorno vuelve a ser el de la placa de la pegatina: 33,6 mm de ancho y borde inferior a 2,2 mm. El QR en relieve y su margen blanco de 2 módulos llenan esa zona: módulo de 1,16 mm (QR de 29 mm). El LED de 5,8 mm obliga a subir los LED a 39 mm y el frontal crece 2,4 mm por arriba (llega a 43,5 mm en vez de 41,2) |
| 3 | QR en otro color | Sigue en relieve, con cambio de filamento manual al empezar la capa 9 (z = 1,6 mm). Instrucciones paso a paso en el README |

Los STL de `stl/` son ya de esta iteración (6 piezas, con la flecha).

## Auditoría automática de imprimibilidad (2026-11-14)

Se hizo con FeatureScript en Onshape, pieza a pieza y en su orientación de impresión:
normales de todas las caras, puentes, espesores mínimos, solapes entre piezas y
la inserción del cartucho, simulada en pasos de 0,5 mm.

| Pieza | Resultado |
|---|---|
| Cuerpo | ✅ Ventilación con puente de 1,6 mm; pasadores con puente de 1,9 mm. ⚠️ USB con puente de 13,5 mm, aceptado: un chaflán no deja pasar la clavija |
| Cartucho | ✅ Puentes de 3,5 y 6,2 mm; espesor mínimo 1,2 mm |
| Frontal | ✅ Sin voladizos con la cara vista hacia arriba; 0,8 mm sobre los pasadores |
| Tapa trasera | ✅ Avellanados como puente circular con capa de sacrificio de 0,2 mm, que se perfora al montar |
| Empujador | ✅ Sin voladizos; espesor mínimo 1,9 mm |
| Montaje | ✅ Ningún solape entre las 10 parejas de piezas. El cartucho entra sin chocar, con 0,25 mm de holgura por lado y 0,2 mm hasta la tapa |

Medidas exteriores con los valores por defecto: unos 47 × 48 × 90 mm, con el frontal.
Límite conocido: con la protoboard de 40 mm, el llavero puede medir como mucho
unos 27 mm de ancho.

**STL** (exportados de Onshape el 2026-11-14, versión V3, en mm y colocados
en la posición de montaje): `stl/cuerpo.stl`, `stl/cartucho-mecanismo.stl`,
`stl/frontal.stl`, `stl/tapa-trasera.stl` y `stl/empujador.stl`. Gíralos en el
laminador a la orientación de la tabla de piezas. Los de `stl/pruebas/` son de
la versión anterior, de 3 piezas.

Montaje del frontal: corta 2 trozos de 1,6 mm de filamento de 1,75 mm y úsalos
como pasadores para centrarlo antes de pegarlo.

## Revisión con las reglas de FDM de la versión de 3 piezas (2026-11-14)

Orientación de la carcasa frontal: el eje Y del modelo es vertical en la impresora
y la cavidad queda abierta hacia arriba.

| # | Elemento | Resultado | Valoración |
|---|---|---|---|
| 1 | Paredes, tetones, postes, nervios, baldas | Crecen en vertical desde la cara frontal | ✅ |
| 2 | **Pared trasera de la camisa de la ranura** | **Puente de 22,5 mm** (ancho de la ranura) sobre un hueco de 3,5 mm | ⚠️ Supera la regla (≤ 10 mm; 15 mm en PLA). En PETG, si cae 0,3 mm se come la holgura del llavero (0,25 mm por lado). |
| 3 | Abertura USB en la base | Puente de 13,5 mm (algo menos por los redondeos R1,5) | ⚠️ Aceptable, pero mejor terminarla en chaflán de 45° |
| 4 | Agujeros M2 de las baldas | Horizontales, Ø 1,7 / 2,4 mm | ℹ️ Saldrán un poco ovalados: repasar con broca o hacerlos en gota |
| 5 | Ranuras de ventilación | Puente de 1,6 mm | ✅ |
| 6 | LED, QR, tetones de los insertos | En vertical o sobre la cama | ✅ |
| 7 | Superficie por la que desliza el llavero | Queda en vertical (con escalones de capa) | ⚠️ Roza más que una cara impresa sobre la cama |

**Conclusión:** la carcasa ya se imprime casi sin soportes. Los únicos puntos
débiles están en el **mecanismo** (puntos 2 y 7), que además es lo que más se
recalibra. La solución adoptada se explica en la
[ADR 0005](../../docs/decisiones/0005-carcasa-a-modular.md).
