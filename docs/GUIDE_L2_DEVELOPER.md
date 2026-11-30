# L2 — Developer guide (full stack ownership)

**Audience:** firmware engineers and product teams customizing YC-SM43P + Home Assistant.  
**Goal:** own UI, MQTT Discovery, Modbus, and SKU variants.

Overview: [CUSTOMER_PATHS.md](./CUSTOMER_PATHS.md) · Design: [ANALYSIS_AND_DESIGN.md](./ANALYSIS_AND_DESIGN.md) · Roadmap: [OPTIMIZATION_ROADMAP.md](./OPTIMIZATION_ROADMAP.md)

---

## 1. This repository

```text
YC-SM43P-ESP32-S3-homeassistant/   ← standalone HA product firmware
├── config/sdkconfig.ha_panel.defaults   # HA ON, Bemfa OFF, device_id
├── components/cloud_wifi/src/wifi_ha_mqtt_client.c
├── components/board_bsp/ …
├── main/  ui/  spiffs_image/
└── docs/   # L0–L2 customer guides
```

Sister SDK (general / Bemfa optional):  
https://github.com/portworld-solu/YC-SM43P-ESP32-S3

---

## 2. Build & flash

```powershell
cd YC-SM43P-ESP32-S3-homeassistant
# ESP-IDF 5.5.x, target esp32s3
idf.py set-target esp32s3
idf.py reconfigure build
idf.py -p COMx flash monitor
```

Acceptance logs:

```text
ha_mqtt: started uri=mqtt://... device=sm43p-ha
ha_mqtt: connected to HA broker
ha_mqtt: discovery published hub=sm43p-ha rooms=4
```

Kconfig (`main/Kconfig.projbuild`):

- `APP_FEATURE_HA_MQTT` / `APP_HA_MQTT_URI` / `USER` / `PASSWORD` / `DEVICE_ID`
- Keep `APP_FEATURE_MQTT` (Bemfa) **off** to avoid dual clouds

Product overlay: `config/sdkconfig.ha_panel.defaults`.

---

## 3. Customization map

| Goal | Entry |
|------|-------|
| MQTT Discovery / commands | `components/cloud_wifi/src/wifi_ha_mqtt_client.c` |
| Room names ZH/EN | `components/hub_core` → `hub_model` |
| Widgets / rooms UI | `main/hub_ui/` + `ui/themes/*` |
| Modbus seed map | `main/app/app_modbus_map_config.h` |
| Wi‑Fi | `components/cloud_wifi/src/wifi_management.c` |
| Ethernet CH390 | `components/board_bsp` (`GOT_IP` also starts HA MQTT) |
| Theme pack | `ui/themes/*` / `main/app_ui_theme_select.h` |

Entities: [HA_UI_ENTITIES.md](./HA_UI_ENTITIES.md).

---

## 4. MQTT contract

- Discovery: Home Assistant MQTT Discovery (retain)
- Availability: `{device_id}/status` = `online` / `offline`
- Widget commands: `{device_id}/widget/+/+/set`
- Toast: `{device_id}/display/toast/set`
- Scene: `{device_id}/display/scene/set`
- Room: `{device_id}/display/room/set`

When changing `object_id` / topic prefixes: clear old retained Discovery and bump docs.

Runtime broker override (no reflash):

```c
wifi_ha_mqtt_config_set("mqtt://192.168.1.50:1883", "panel", "secret");
wifi_ha_mqtt_client_apply_config_and_restart();
```

Details: [HA_MQTT_DYNAMIC_BROKER.md](./HA_MQTT_DYNAMIC_BROKER.md).

---

## 5. Multi-SKU tips

- Stable single-panel demo: keep `CONFIG_APP_HA_MQTT_DEVICE_ID="sm43p-ha"`.
- Fleet: enable `CONFIG_APP_HA_MQTT_DEVICE_ID_MAC_SUFFIX` or set unique IDs per flash.
- Do not hard-code customer LAN IPs in git defaults — use `homeassistant.local` or NVS.

---

## 6. Related docs

- [TROUBLESHOOTING_HA_MQTT.md](./TROUBLESHOOTING_HA_MQTT.md)
- [BOARD_PINOUT.md](./BOARD_PINOUT.md)
- [ARCHITECTURE_EN.md](./ARCHITECTURE_EN.md)
- API deep dive: `docs/api_guide/`
