# Compilar y flashear

Hace falta [PlatformIO](https://platformio.org/): la extensión de VS Code o la
CLI. Las librerías (UniversalTelegramBot y ArduinoJson) las baja solo la
primera vez.

```bash
pio run                 # compila
pio run -t upload       # compila y flashea por USB
pio device monitor      # abre el puerto serie
```

Desde VS Code: el icono de la hormiga → `esp32dev` → *Upload*.

## Actualizar sin cable (OTA)

Con el firmware ya cargado una vez por USB, el ESP32 acepta nuevas versiones por
wifi. Tu ordenador tiene que estar en la misma red que él.

1. En `include/secrets.h` define `OTA_HOSTNAME` y `OTA_PASSWORD` (ver
   `secrets.h.example`).
2. Copia `ota.ini.example` a `ota.ini` y pon la misma contraseña. Si
   `keeei.local` no resuelve en tu red, pon en `host` la IP del ESP32.
3. Sube con:

```bash
pio run -e esp32dev_ota -t upload
```

Mientras se sube, los dos LED se quedan fijos encendidos; al terminar se
reinicia solo. Si el router aísla a los clientes entre sí (pasa en algunas
redes de invitados o eduroam), la OTA no llega y hay que usar el USB.

### Quién puede actualizarlo y cómo de seguro es

- **Por wifi** hacen falta dos cosas: estar en la **misma red** que el ESP32 y
  saber la **contraseña OTA**. La contraseña no viaja en claro: el ESP32 manda
  un reto aleatorio y el ordenador responde con un MD5 de la contraseña y ese
  reto. Con una contraseña larga y aleatoria, adivinarla no es práctico.
- **El firmware viaja sin cifrar ni firmar.** El ESP32 comprueba que ha llegado
  entero, pero no quién lo ha hecho. Por eso la contraseña es lo único que
  protege la OTA: no la subas al repo ni la compartas por el canal.
- **Por USB no hay contraseña.** Quien desenchufe el cable y conecte un
  portátil puede cargar otro firmware o leer la flash, incluidos el wifi y el
  token del bot. Protegerlo de verdad exige *secure boot* y *flash
  encryption*, que queman eFuses y no tienen vuelta atrás; para un llavero no
  compensa. La defensa real es que esté en un sitio vigilado.
- **Para que otra persona lo mantenga** necesita el repositorio, su propio
  `include/secrets.h` con los mismos valores (wifi, token, `chat_id` y
  contraseña OTA y clave de la web, porque todo va dentro del firmware) y su `ota.ini`. Pásaselos
  en privado, nunca por el canal ni por GitHub.

## Mostrar el estado en la web (opcional)

Quita las barras de `WEB_URL` y `WEB_CLAVE` en `include/secrets.h` y pon la clave
que te pase quien lleva Cloudflare. Quien tenga esa clave solo puede cambiar el
cartel de la web; si se filtra, se cambia en Cloudflare y aquí. Sin esas dos
líneas, el firmware se comporta como antes.

## Si algo va mal

| Síntoma | Lo más probable |
|---|---|
| `secrets.h: No such file` | No has copiado `include/secrets.h.example` a `include/secrets.h` |
| Los dos LED parpadean lento y luego rápido | No llega al wifi: revisa el SSID y la contraseña, y que la red sea de 2,4 GHz |
| Los dos LED parpadean rápido justo después de meter las llaves | El wifi va pero Telegram no responde: token, `chat_id`, permisos del bot o el certificado ([telegram.md](telegram.md)) |
| La web pone «Taller» a secas | No le llegan avisos. Mira el puerto serie: `KEEEI web: … (401)` es que la clave no coincide y un número negativo, que no conecta |
| No detecta las llaves | Mira el cableado del microswitch ([hardware.md](hardware.md)) y que el empujador del cartucho llegue a pulsarlo |
| No se ve el puerto COM | Falta el driver USB-serie de la placa o el cable solo sirve para cargar |

Referencia de memoria con la versión actual: unos 49 kB de RAM (15 %) y 918 kB
de flash (70 % de cada ranura OTA). Con el envío a la web, unos
51 kB y 992 kB (76 %).
