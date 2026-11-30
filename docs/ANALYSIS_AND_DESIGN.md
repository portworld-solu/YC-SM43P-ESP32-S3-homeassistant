# Analysis & design — YC-SM43P Home Assistant panel

## 1. Why a dedicated HA product repo

The general SDK ([YC-SM43P-ESP32-S3](https://github.com/portworld-solu/YC-SM43P-ESP32-S3)) can enable Bemfa, BLE, or HA optionally. Customer delivery of a **Home Assistant–first** panel needs:

- Defaults aimed at Mosquitto (not buried menu options)
- Product name / `device_id` distinct from SDK bench units (`sm43p-ha`)
- Clear docs: glass panel → this firmware; peripherals → ESPHome
- A **self-contained** GitHub tree customers can clone and build

This repository is that product cut: same display / Hub UI / board stack, defaults and documentation oriented to HA.

---

## 2. Requirements → decisions

| Need | Decision |
|------|----------|
| Stable 480×480 UI | ESP-IDF + LVGL Hub themes (not ESPHome `mipi_rgb` on this SKU) |
| Appear in HA | `wifi_ha_mqtt_client` — MQTT Discovery + command topics |
| ESPHome ecosystem | Use for **peripheral** nodes; panel stays MQTT |
| Maintainability | Full sources in one repo (no junction to a private monorepo) |
| No hard-coded house IP | Default `mqtt://homeassistant.local:1883` + mDNS / NVS override |

---

## 3. Architecture

```text
                    ┌─────────────────────────┐
                    │   Home Assistant        │
                    │   + Mosquitto           │
                    └───────────┬─────────────┘
                                │ MQTT Discovery / cmd
                                ▼
              ┌─────────────────────────────────┐
              │  YC-SM43P-ESP32-S3-homeassistant│
              │  · Hub LVGL UI                  │
              │  · board_bsp (RGB / GT911 / …)  │
              │  · wifi_ha_mqtt_client          │
              └─────────────────────────────────┘

  Peripherals: ESPHome nodes ──api:6053──► same HA
```

### Boot / data path

1. NVS → display → network  
2. Wi‑Fi / Ethernet ready → `wifi_ha_mqtt_client_start()`  
3. Publish Discovery; subscribe widget / toast / scene / room topics  
4. `hub_model` changes → UI refresh + state sync to HA  

Default `device_id`: **`sm43p-ha`** (`config/sdkconfig.ha_panel.defaults`).

---

## 4. Acceptance checklist

- [ ] `idf.py build` project name `yc_sm43p_ha`
- [ ] Log: `ha_mqtt: started uri=... device=sm43p-ha`
- [ ] HA → MQTT devices; switch / scene / toast usable
- [ ] Hub UI stable (tear-free RGB path)
- [ ] Bemfa not connected (`APP_FEATURE_MQTT` off)
