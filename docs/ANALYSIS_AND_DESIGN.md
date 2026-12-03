# 分析与创造：YC-SM43P-ESP32-S3-homeassistant

## 1. 为什么要再做一个工程

`customer_sdk` 是通用中控 SDK（Bemfa / BLE / HA 均可选）。客户交付「**专吃 Home Assistant**」时，需要：

- 默认配置就对准 Mosquitto，而不是菜单里再找开关  
- 产品名 / device id 与 SDK 试验机区分（`sm43p-ha`）  
- 文档与仓库边界清晰：大屏走本工程，外围走 ESPHome  
- **可独立维护**：源码在本目录，不依赖 junction / `EXTRA_COMPONENT_DIRS`

因此创造 **本仓库（HA 专供固件）**：同一套显示与 UI 能力，**产品默认值与交付口径**面向 HA，并已与 `customer_sdk` **代码解耦**。

---

## 2. 需求分析（创造依据）

| 需求 | 决策 |
|------|------|
| 屏要稳、像 SDK | 复用 board_bsp + LVGL port 防撕裂（本树内实拷） |
| 要进 HA | 主路径 = `wifi_ha_mqtt_client`（Discovery + 命令主题） |
| 还要「ESPHome 生态」 | **外围**用 `esphome_ha`；大屏不刷 ESPHome |
| 工程「类似 customer_sdk」 | 同构目录：`main` / `ui` / `components` / `config` / `docs` |
| 可维护 | **自包含源码**；可选 `sync_from_customer_sdk.ps1` 单向拉取 |

---

## 3. 架构

```text
                    ┌─────────────────────────┐
                    │   Home Assistant        │
                    │   + Mosquitto           │
                    └───────────┬─────────────┘
                                │ MQTT Discovery / cmd
                                ▼
              ┌─────────────────────────────────┐
              │  YC-SM43P-ESP32-S3-homeassistant │
              │  · Hub LVGL UI (local main/)    │
              │  · board_bsp (local components) │
              │  · wifi_ha_mqtt_client          │
              └─────────────────────────────────┘

  外围：esphome_ha 节点 ──api:6053──► 同一 HA
```

### 启动与 HA 数据流

1. `main.c`：NVS → 显示 → 网络  
2. Wi‑Fi / 以太网就绪后 `wifi_ha_mqtt_client_start()`  
3. Discovery 发布实体；订阅 widget / toast / scene / room  
4. `hub_model` 变更 → UI refresh + 状态回传  

默认 `device_id`：**`sm43p-ha`**（见 `config/sdkconfig.ha_panel.defaults`）。

---

## 4. 工程布局

| 路径 | 说明 |
|------|------|
| `CMakeLists.txt` | 自包含；无 `CUSTOMER_SDK_ROOT` |
| `components/*` | board / wifi / hub / bt … 实拷 |
| `main` `ui` `spiffs_image` `cmake` `tools` | 实拷 |
| `config/sdkconfig.ha_panel.defaults` | HA 产品叠加（本工程所有） |
| `scripts/sync_from_customer_sdk.ps1` | 可选从 SDK 单向同步 |

公开交付镜像：https://github.com/portworld-solu/YC-SM43P-ESP32-S3-homeassistant

---

## 5. 与其它路径对比

| | this repo | customer_sdk | openHASP | ESPHome YAML |
|--|-------------------|--------------|----------|--------------|
| 定位 | **HA 产品固件** | 通用 SDK | MQTT 可配面板 | 外围/联调 |
| UI | Hub 主题 | Hub 主题 | JSON 页面 | 弱 |
| 默认云 | HA MQTT | 可选 | MQTT | api |
| 源码 | **独立树** | 本体 | 独立 PIO | YAML |

---

## 6. 使用与扩展

1. 改 `CONFIG_APP_HA_MQTT_*` 后 `idf.py reconfigure build flash`  
2. 改 UI/板级/MQTT：**改本工程对应文件**  
3. 需要对齐通用 SDK 时：`scripts/sync_from_customer_sdk.ps1`（注意审 diff）  
4. 加密 MQTT：URI 用 `mqtts://` 并配证书（可在 `wifi_ha_mqtt_client` 增强）

---

## 7. 验收清单

- [ ] `idf.py build` 工程名日志为 `yc_sm43p_ha`  
- [ ] 无 `../customer_sdk` 也能配置/编译  
- [ ] 日志：`ha_mqtt: started uri=... device=sm43p-ha`  
- [ ] HA → MQTT 设备出现，开关/场景/Toast 可用  
- [ ] 屏上 Hub UI 正常、无明显撕裂  
- [ ] Bemfa 未同时连接（`APP_FEATURE_MQTT` 关闭）  
