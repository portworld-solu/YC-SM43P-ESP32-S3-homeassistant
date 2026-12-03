#pragma once

/**
 * @file wifi_ha_mqtt_client.h
 * @brief Local Home Assistant MQTT bridge for LVGL Hub panel.
 *
 * This is the display-capable path: HA → MQTT → hub_model → hub_ui (screen).
 * ESPHome on SM43P cannot drive the RGB/LVGL panel; use this firmware instead.
 */

#include <stddef.h>
#include <stdbool.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Start after STA/ETH got IP. Idempotent if already running. */
esp_err_t wifi_ha_mqtt_client_start(void);

/**
 * Call on every Wi-Fi/ETH GOT_IP so broker is re-resolved (mDNS) on the new LAN.
 * Prefer this over start() when the netif address may have changed.
 */
esp_err_t wifi_ha_mqtt_client_on_netif_got_ip(void);

/** Stop client (Wi-Fi drop / teardown). */
void wifi_ha_mqtt_client_stop(void);

/** Publish coalesced widget + sensor snapshot (any task; publish on MQTT task). */
void wifi_ha_mqtt_client_schedule_sync(void);

/**
 * Persist broker settings to NVS (survives reboot; no firmware rebuild).
 * Pass NULL to leave a field unchanged. Empty string clears that NVS key
 * (falls back to Kconfig / mDNS default for URI).
 * Call wifi_ha_mqtt_client_apply_config_and_restart() to take effect.
 */
esp_err_t wifi_ha_mqtt_config_set(const char *uri, const char *user, const char *password);

/** Optional stable device_id override (otherwise base id + MAC suffix, stored in NVS). */
esp_err_t wifi_ha_mqtt_config_set_device_id(const char *device_id);

/** Read effective URI template (NVS or Kconfig), before mDNS rewrite. */
esp_err_t wifi_ha_mqtt_config_get_uri(char *buf, size_t buf_len);

/** Read effective MQTT username / password (NVS overrides Kconfig). */
esp_err_t wifi_ha_mqtt_config_get_auth(char *user, size_t user_len, char *pass, size_t pass_len);

/** Stop + start so NVS / network changes apply. */
esp_err_t wifi_ha_mqtt_client_apply_config_and_restart(void);

/**
 * Snapshot for Network UI / diagnostics.
 * uri_eff is the broker string after mDNS rewrite (may be mqtt://IP:1883).
 */
typedef struct {
    bool started;
    bool online;
    char uri_eff[160];
    char device_id[40];
} wifi_ha_mqtt_status_t;

esp_err_t wifi_ha_mqtt_client_get_status(wifi_ha_mqtt_status_t *out);

#ifdef __cplusplus
}
#endif
