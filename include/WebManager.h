/**
 * @file WebManager.h
 * @brief Publica el estado de las llaves en la cabecera de ieeesbuz.es.
 * @note Es opcional: sin WEB_URL y WEB_CLAVE en secrets.h no hace nada. Va en su propia tarea, así que un fallo
 *       de la web no afecta ni a Telegram ni a la máquina de estados.
 */
#ifndef WEB_MANAGER_H
#define WEB_MANAGER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/**
 * @brief Arranca la tarea que envía el estado.
 */
void WebManager_init(void);

/**
 * @brief Informa del estado del sensor. No bloquea: se puede llamar en cada vuelta del loop.
 * @param estado 1U con las llaves puestas, 0U sin ellas (ya filtrado por SensorManager).
 */
void WebManager_set_state(uint8_t estado);

#ifdef __cplusplus
}
#endif

#endif //WEB_MANAGER_H
