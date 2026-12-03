# YC-SM43P ESP32-S3 · Home Assistant Panel

**Organization:** [portworld-solu](https://github.com/portworld-solu)  
**Product:** YC-SM43P · ESP32-S3 · 480×480 RGB Hub panel  
**Integration:** **Home Assistant** via **MQTT Discovery** (not ESPHome)

Open-source panel firmware pre-tuned for Home Assistant: Hub LVGL UI on the glass, Mosquitto on the LAN, entities appear automatically in HA.

| Related repo | Role |
|--------------|------|
| **This repo** | HA-first product firmware (`device_id=sm43p-ha`, Bemfa off) |
| [YC-SM43P-ESP32-S3](https://github.com/portworld-solu/YC-SM43P-ESP32-S3) | General Hub UI SDK (Bemfa / BLE optional) |

---

## Highlights

| Item | Detail |
|------|--------|
| MCU | ESP32-S3-WROOM-1-N16R8 (16 MB Flash · 8 MB PSRAM) |
| Display | ST7701S RGB565 · **480×480** · GT911 touch |
| IO expander | **NCA9555** (LCD / TP / ETH / GPIO_OUT) |
| Optional ETH | CH390D (SPI) |
| UI | Ten Hub themes + SPIFFS icons · **Settings → System info** |
| Smart home | **Home Assistant MQTT Discovery** + command topics |
| Default broker | `mqtt://homeassistant.local:1883` (mDNS; overridable on-device / NVS) |
| Field bus | RS485 / Modbus helpers (`main/app`) |

> Peripheral sensors that speak native HA **API** should still use ESPHome.  
> This panel is an **MQTT device** so the 480×480 Hub UI stays on the ESP-IDF / LVGL stack.

---

## Customer documentation (start here)

| You are… | Read |
|----------|------|
| End user (no coding) | [docs/GUIDE_L0_END_USER.md](docs/GUIDE_L0_END_USER.md) |
| Integrator / installer | [docs/GUIDE_L1_INTEGRATOR.md](docs/GUIDE_L1_INTEGRATOR.md) |
| Firmware developer | [docs/GUIDE_L2_DEVELOPER.md](docs/GUIDE_L2_DEVELOPER.md) |
| Path chooser | [docs/CUSTOMER_PATHS.md](docs/CUSTOMER_PATHS.md) |
| MQTT / Discovery entities | [docs/HA_UI_ENTITIES.md](docs/HA_UI_ENTITIES.md) |
| Dynamic broker (no hard-coded IP) | [docs/HA_MQTT_DYNAMIC_BROKER.md](docs/HA_MQTT_DYNAMIC_BROKER.md) |
| Connection troubleshooting | [docs/TROUBLESHOOTING_HA_MQTT.md](docs/TROUBLESHOOTING_HA_MQTT.md) |
| Sample Lovelace dashboard | [docs/samples/ha_dashboard_sm43p.yaml](docs/samples/ha_dashboard_sm43p.yaml) |
| Board pinout / schematics | [docs/BOARD_PINOUT.md](docs/BOARD_PINOUT.md) |
| Settings → System info | [main/app/app_system_profile.h](main/app/app_system_profile.h) · [docs/SYSTEM_CONFIG_TABLE.md](docs/SYSTEM_CONFIG_TABLE.md) |
| Add settings sub-pages | [docs/HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md](docs/HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md) |
| Optimization roadmap | [docs/OPTIMIZATION_ROADMAP.md](docs/OPTIMIZATION_ROADMAP.md) |

Anonymous Mosquitto template: [config/sdkconfig.ha_panel.defaults.example](config/sdkconfig.ha_panel.defaults.example)

---

## Architecture

```text
Home Assistant  +  Mosquitto (:1883)
        │  MQTT Discovery / set / state
        ▼
YC-SM43P panel (this firmware)
  · Hub LVGL UI (rooms / widgets / scenes / toast)
  · wifi_ha_mqtt_client (Discovery + commands)
  · Wi-Fi STA and/or CH390 Ethernet
```

Default `device_id`: **`sm43p-ha`**.

---

## Quick start (developers / integrators)

**Requirements:** [ESP-IDF 5.5.x](https://docs.espressif.com/projects/esp-idf/en/v5.5.1/esp32s3/), target **esp32s3**.

```powershell
git clone https://github.com/portworld-solu/YC-SM43P-ESP32-S3-homeassistant.git
cd YC-SM43P-ESP32-S3-homeassistant

idf.py set-target esp32s3
idf.py build
idf.py -p COMx flash monitor
```

1. Install **Mosquitto** add-on + **MQTT** integration in Home Assistant.  
2. Put the panel on the **same LAN** as HA (Wi‑Fi or Ethernet).  
3. On the panel **Network** page, connect Wi‑Fi; leave broker as `homeassistant.local` or enter the HA IPv4; fill Mosquitto user/password if required.  
4. Expect logs such as:

```text
ha_mqtt: started uri=mqtt://homeassistant.local:1883 device=sm43p-ha
ha_mqtt: connected to HA broker
ha_mqtt: discovery published hub=sm43p-ha rooms=4
```

5. In HA → **Settings → Devices & services → MQTT**, accept the new devices / entities.

Product overlay defaults live in `config/sdkconfig.ha_panel.defaults` (HA MQTT **on**, Bemfa **off**).

---

## Hardware reference

Firmware pin defaults: `config/sdkconfig.board.395hsd.defaults` and [docs/BOARD_PINOUT.md](docs/BOARD_PINOUT.md).

### MCU · ESP32-S3

![ESP32-S3 MCU pinout](docs/images/mcu_esp32s3_pinout.png)

### NCA9555 expander

![NCA9555 I/O expander](docs/images/nca9555_expander.png)

### LCD · RGB565

![LCD RGB565 connector](docs/images/lcd_rgb565_connector.png)

### UART / GPIO · RS485 · T/H FPC

See [docs/BOARD_PINOUT.md](docs/BOARD_PINOUT.md) and images under `docs/images/`.

---

## Repository map

```text
YC-SM43P-ESP32-S3-homeassistant/
├── components/
│   ├── board_bsp/      # RGB / GT911 / NCA9555 / CH390
│   ├── hub_core/       # hub_model
│   ├── cloud_wifi/     # Wi-Fi + Home Assistant MQTT client
│   └── …
├── main/               # boot, hub_ui, RS485/Modbus
├── ui/themes/          # Hub theme packs
├── spiffs_image/       # Icons (flash storage partition)
├── config/
│   ├── sdkconfig.ha_panel.defaults          # ★ HA product overlay
│   └── sdkconfig.ha_panel.defaults.example
└── docs/               # Customer HA guides + pinout
```

---

## License

See [LICENSE](LICENSE).

- This repo: https://github.com/portworld-solu/YC-SM43P-ESP32-S3-homeassistant  
- General SDK: https://github.com/portworld-solu/YC-SM43P-ESP32-S3  
