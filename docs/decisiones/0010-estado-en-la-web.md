# 0010. Estado del taller en la cabecera de ieeesbuz.es

- Estado: Propuesta
- Fecha: 2026-12-17

## Contexto
La web de la Rama quiere mostrar junto al logo si el taller está abierto. Ese
dato ya lo tiene KEEEI y hoy solo sale por el canal de Telegram.

## Decisión
KEEEI envía el estado a un servicio pequeño en Cloudflare y la web lo lee de ahí.
El envío es por HTTPS, comprueba el certificado del servidor y lleva una clave
propia. Va en una tarea aparte (`WebManager`) y es opcional.

El servicio guarda solo el último estado, sin historial. Si pasa 15 minutos sin
noticias, la web deja de afirmar nada.

## Alternativas descartadas
- Que la web lea el canal de Telegram: habría que publicar el canal o guardar el
  token del bot en otro sitio.
- Que la web pregunte a KEEEI: obligaría a abrirlo a internet.

## Consecuencias
- Cualquiera puede ver en la web si el taller está abierto en ese momento.
- `secrets.h` lleva una clave más. Solo sirve para enviar el estado y se puede
  cambiar sin tocar Telegram.
- Las raíces de `WebCertificates.h` caducan o cambian con los años. Si dejan de
  valer, la web se queda sin dato y el resto sigue igual.
