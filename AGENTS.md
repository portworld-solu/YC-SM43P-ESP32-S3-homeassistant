# Agent notes

Public **Home Assistant** Hub panel firmware for **YC-SM43P** ([portworld-solu](https://github.com/portworld-solu)).

- Customer paths: [docs/CUSTOMER_PATHS.md](docs/CUSTOMER_PATHS.md)
- HA MQTT client: `components/cloud_wifi/src/wifi_ha_mqtt_client.c`
- Product defaults: `config/sdkconfig.ha_panel.defaults`
- System info / SKU labels: `main/app/app_system_profile.h` · [docs/HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md](docs/HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md)
- Pins / schematics: [docs/BOARD_PINOUT.md](docs/BOARD_PINOUT.md)

Keep Bemfa (`APP_FEATURE_MQTT`) off in this product tree. Do not block RS485/Modbus inside LVGL callbacks. Prefer `ui/themes/` and `main/app` for product UI/field-bus changes. CMake project name: `yc_sm43p_ha`.
