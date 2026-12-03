# L2 — 开发者指南（可完全自制）

**Audience:** firmware engineers, product teams customizing SM43P + HA.  
**Goal:** own the stack — UI, MQTT Discovery, Modbus, product SKUs.

总览：[CUSTOMER_PATHS.md](./CUSTOMER_PATHS.md) · 设计：[ANALYSIS_AND_DESIGN.md](./ANALYSIS_AND_DESIGN.md) · 优化：[OPTIMIZATION_ROADMAP.md](./OPTIMIZATION_ROADMAP.md)

---

## 1. 仓库关系（已解耦）

```text
YC-SM43P-ESP32-S3-homeassistant/   ← 自包含 HA 产品工程
├── config/sdkconfig.ha_panel.defaults
├── components/board_bsp|cloud_wifi|hub_core|…
├── main/  ui/  spiffs_image/  cmake/  tools/
└── scripts/sync_from_customer_sdk.ps1   # 可选单向同步

customer_sdk/                      ← 通用 SDK（独立产品线，非构建依赖）
```

- **日常改动**直接改本仓库。  
- 需要吸收通用 SDK 修复时，再跑 `scripts/sync_from_customer_sdk.ps1`（会覆盖本地副本；`sdkconfig.ha_panel.defaults` 不会被覆盖）。

---

## 2. 构建

```powershell
cd YC-SM43P-ESP32-S3-homeassistant
# 需 ESP-IDF 5.5.x，目标 esp32s3
idf.py set-target esp32s3
idf.py reconfigure build
idf.py -p COMx flash monitor
```

验收日志：

```text
ha_mqtt: started uri=mqtt://... device=sm43p-ha
ha_mqtt: connected to HA broker
ha_mqtt: discovery published hub=sm43p-ha rooms=4
```

Kconfig 关键符号（`main/Kconfig.projbuild`）：

- `APP_FEATURE_HA_MQTT` / `APP_HA_MQTT_URI` / `USER` / `PASSWORD` / `DEVICE_ID`  
- 关闭 `APP_FEATURE_MQTT`（巴法），避免双云  

---

## 3. 自定义地图

| 目标 | 入口 |
|------|------|
| MQTT Discovery / 命令 | `components/cloud_wifi/src/wifi_ha_mqtt_client.c` |
| 房间名 ZH/EN | `components/hub_core` → `hub_model` |
| 控件模型 | `hub_model` + `main/hub_ui/` / `ui/themes/*` |
| Modbus 种子点表 | `main/app/app_modbus_map_config.h` |
| 运行时点表 | `main/app/app_modbus_map.c` |
| Wi‑Fi | `components/cloud_wifi/src/wifi_management.c` |
| 以太网 CH390 | `components/board_bsp` |
| 主题包 | `ui/themes/*`，`main/app_ui_theme_select.h` |

实体与平台映射：[HA_UI_ENTITIES.md](./HA_UI_ENTITIES.md)。

---

## 4. MQTT 契约（二次开发必读）

- Discovery：Home Assistant MQTT Discovery（retain）  
- 可用性：`{device_id}/status` = `online`/`offline`  
- 控件命令：`{device_id}/widget/+/+/set`  
- Toast：`{device_id}/display/toast/set`  
- 情景：`{device_id}/display/scene/set`  
- 切房间：`{device_id}/display/room/set`  

改 `object_id` / topic 前缀时：清理旧 retain，并在文档中 bump 兼容说明。

---

## 5. 产品线建议

1. **HA 专供**：本仓库 / GitHub `YC-SM43P-ESP32-S3-homeassistant`  
2. **Bemfa / 国内云**：`customer_sdk` + `APP_FEATURE_MQTT`（勿与 HA 双开）  
3. 多机：`CONFIG_APP_HA_MQTT_DEVICE_ID_MAC_SUFFIX` 或每台不同 `DEVICE_ID`  
