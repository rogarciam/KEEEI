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

## Si algo va mal

| Síntoma | Lo más probable |
|---|---|
| `secrets.h: No such file` | No has copiado `include/secrets.h.example` a `include/secrets.h` |
| Los dos LED parpadean lento y luego rápido | No llega al wifi: revisa el SSID y la contraseña, y que la red sea de 2,4 GHz |
| Los dos LED parpadean rápido justo después de meter las llaves | El wifi va pero Telegram no responde: token, `chat_id`, permisos del bot o el certificado ([telegram.md](telegram.md)) |
| No detecta las llaves | Mira el cableado del microswitch ([hardware.md](hardware.md)) y que el empujador del cartucho llegue a pulsarlo |
| No se ve el puerto COM | Falta el driver USB-serie de la placa o el cable solo sirve para cargar |

Referencia de memoria con la versión actual: unos 49 kB de RAM (15 %) y 918 kB
de flash (70 % de cada ranura OTA).
