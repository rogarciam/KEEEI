#include <secrets.h>
#include "WebManager.h"

#if defined(WEB_URL) && defined(WEB_CLAVE)

#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include "TelegramManager.h"
#include "WebCertificates.h"

// La web da el estado por perdido a los 15 min sin noticias: caben dos envíos fallidos.
#define WEB_PERIODO_MS    300000U
#define WEB_REINTENTO_MS  30000U
#define WEB_TIMEOUT_MS    10000U
// Una conexión TLS ocupa unos 45 kB. Si no sobra memoria para otra a la vez, Telegram va primero.
#define WEB_HEAP_MINIMO   100000U
#define WEB_SIN_ESTADO    0xFFU

static volatile uint8_t s_estado = WEB_SIN_ESTADO;
static TaskHandle_t s_tarea = NULL;

static uint8_t web_enviar(uint8_t estado)
{
    if(TelegramManager_is_wifi_connected() == 0U || ESP.getFreeHeap() < WEB_HEAP_MINIMO){
        return 0U;
    }

    WiFiClientSecure cliente;
    cliente.setCACert(WEB_CERTIFICATE_ROOTS);
    cliente.setHandshakeTimeout(WEB_TIMEOUT_MS / 1000U);

    HTTPClient http;
    http.setConnectTimeout(WEB_TIMEOUT_MS);
    http.setTimeout(WEB_TIMEOUT_MS);
    if(!http.begin(cliente, WEB_URL)){
        return 0U;
    }
    http.addHeader("Authorization", "Bearer " WEB_CLAVE);

    const int codigo = http.POST((estado == 1U) ? "1" : "0");
    http.end();

    if(codigo != HTTP_CODE_NO_CONTENT){
        Serial.printf("KEEEI web: no se pudo enviar el estado (%d)\n", codigo);
        return 0U;
    }
    return 1U;
}

static void Task_Web(void *pvParameters)
{
    (void)pvParameters;

    TickType_t espera = portMAX_DELAY;

    while(1)
    {
        // Despierta con cada cambio del sensor o al cumplirse la espera. Un cambio durante el envío queda
        // pendiente y se manda en la vuelta siguiente.
        (void)ulTaskNotifyTake(pdTRUE, espera);
        espera = pdMS_TO_TICKS((web_enviar(s_estado) == 1U) ? WEB_PERIODO_MS : WEB_REINTENTO_MS);
    }
}

void WebManager_init(void)
{
    // Si no se puede crear la tarea, KEEEI sigue funcionando sin la web.
    if(xTaskCreatePinnedToCore(Task_Web, "WebTask", 8192, NULL, 1, &s_tarea, 0) != pdPASS){
        s_tarea = NULL;
    }
}

void WebManager_set_state(uint8_t estado)
{
    if(s_tarea != NULL && estado != s_estado){
        s_estado = estado;
        xTaskNotifyGive(s_tarea);
    }
}

#else

void WebManager_init(void) {}
void WebManager_set_state(uint8_t estado) { (void)estado; }

#endif
