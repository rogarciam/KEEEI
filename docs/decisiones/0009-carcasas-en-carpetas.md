# 0009. Las carcasas en carpetas de `main`, sin ramas

- Estado: Aceptada
- Fecha: 2026-11-28
- Sustituye a: [0003](0003-ramas-para-opciones-de-carcasa.md) y a la parte de
  git de [0006](0006-ramas-git-y-onshape.md)

## Contexto
Con una rama por carcasa (ADR 0003), `main` se quedó sin README ni carcasas, y
el firmware era idéntico en las tres ramas. Quien llegaba al repositorio no
veía el proyecto, y cada cambio común había que fusionarlo tres veces. La
carcasa A ya está instalada en el cubo.

## Decisión
- Todo vive en `main`: el firmware en la raíz y cada carcasa en
  `modelos-3d/<opción>/`.
- El README principal enseña la A como la instalada y la B y la C como
  alternativas sin imprimir.
- Las ramas `carcasa/*` y `puesta-al-dia` se fusionan en `main` y se borran.
  Su último estado queda en las etiquetas `archivo/<rama>`.
- En Onshape no cambia nada: cada carcasa sigue en su rama del documento.

## Consecuencias
- Un cambio común (el cartucho, las holguras) se hace una vez y se copia a las
  carpetas que lo usan, sin `git merge` entre ramas.
- Las ramas vuelven a ser lo normal: cortas, para un cambio, y se borran al
  fusionarlas.
