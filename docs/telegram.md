# Telegram

KEEEI publica en un **canal** con un bot. No responde a comandos: solo escribe
(ver [ADR 0002](decisiones/0002-canal-sin-bot-con-mensaje-fijado.md)).

## Prepararlo

1. Habla con [@BotFather](https://t.me/BotFather), usa `/newbot` y guarda el
   **token**.
2. Crea el canal (o usa el de la rama) y añade el bot como **administrador**,
   con permiso para publicar y borrar mensajes. Lo de borrar no es opcional: el
   firmware elimina el aviso anterior antes de enviar el nuevo.
3. Saca el `chat_id`: publica algo en el canal y abre
   `https://api.telegram.org/bot<TOKEN>/getUpdates`. El número que empieza por
   `-100` es el que buscas.
4. Ponlos en `include/secrets.h` (copia de `secrets.h.example`).

## Qué escribe

| Evento | Mensaje |
|---|---|
| Entran las llaves | 🟢 **Hay alguien en el cubo.** |
| Salen las llaves | 🔴 **No hay nadie en el cubo.** |

Usa el formato HTML de Telegram (`<b>`) y cada mensaje cabe en 64 bytes.

## Mensaje fijado

El texto para fijar en el canal, con instrucciones y contacto, está en
[telegram/mensaje-fijado.md](telegram/mensaje-fijado.md). El firmware solo
borra sus propios mensajes, así que el fijado no se toca.

## Que solo escriba el bot

El ESP32 no lee el canal: solo publica y borra su propio mensaje anterior,
cuyo id guarda en la NVS. Lo que escriba otra persona no le afecta, pero
ensucia el canal. Para que nadie más pueda escribir:

- Tiene que ser un **canal**, no un grupo. En un canal solo publican los
  administradores; en un grupo escribe cualquiera.
- **Sin comentarios:** *Editar canal → Comentarios* desactivado (o sin grupo
  de discusión vinculado). Si los dejas activos, la gente puede responder a
  cada aviso.
- **Administradores, los justos:** tú y el bot. Al bot dale solo *Publicar
  mensajes* y *Eliminar mensajes de otros*; nada de *Añadir administradores*.
- **El token del bot es la llave:** quien lo tenga puede publicar como el bot.
  Está en `include/secrets.h` (que no se sube) y dentro del firmware del
  ESP32. Si se filtra, revócalo en @BotFather con `/revoke` y vuelve a
  flashear con el nuevo.

## Certificado

El certificado raíz de `api.telegram.org` lo pone la librería
UniversalTelegramBot (`TelegramCertificate.h`). Si un día Telegram cambia de
autoridad y la conexión HTTPS empieza a fallar, actualiza la librería
(`pio pkg update`) y vuelve a compilar.
