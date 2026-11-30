# L1 — 集成商 / 轻度技术用户指南

**Audience:** installers, electricians, power users who can edit config and flash firmware, but do not rewrite the product.  
**Goal:** deploy multiple homes, point each panel at the local HA, customize dashboards and MQTT identity.

总览：[CUSTOMER_PATHS.md](./CUSTOMER_PATHS.md) · 实体：[HA_UI_ENTITIES.md](./HA_UI_ENTITIES.md)

---

## 1. 交付模型（推荐）

每户一套：

```text
客户家
├── HA OS / Supervised / Container（你安装或客户已有）
├── Mosquitto + MQTT 集成（固定用户）
└── 1..N 块 SM43P 面板（各有唯一 device_id）
```

你负责：装 HA、建用户、烧对 Broker IP 的固件、演示仪表盘。  
客户负责：日常用 App / 自动化（见 L0）。

---

## 2. 部署检查表（每户）

1. HA 与面板同网段；记下 HA **局域网 IPv4**（勿用 Docker `172.30.x`）  
2. `ha core info` → 确认 UI **`port`**（常见 `80`，未必 `8123`）  
3. 浏览器：`http://<HA-IP>/` 可登录  
4. `Test-NetConnection <HA-IP> -Port 1883` → **Open**  
5. 修改固件 Broker（下一节）→ 烧录  
6. 监视器出现：  
   `ha_mqtt: connected to HA broker`  
   `ha_mqtt: discovery published hub=... rooms=4`  
7. HA → MQTT 设备在线；删掉该户残留的旧「不可用」实体  

---

## 3. Broker / 账号 / 设备 ID（优先不要写死 IP）

**推荐出厂配置**（见 [HA_MQTT_DYNAMIC_BROKER.md](./HA_MQTT_DYNAMIC_BROKER.md)）：

```text
CONFIG_APP_HA_MQTT_URI="mqtt://homeassistant.local:1883"
CONFIG_APP_HA_MQTT_USER="panel"
CONFIG_APP_HA_MQTT_PASSWORD="********"
CONFIG_APP_HA_MQTT_DEVICE_ID="sm43p-ha"
```

面板在 **当前 Wi‑Fi 或以太网** 上用 mDNS 解析 `homeassistant.local`。  
出厂默认 `device_id=sm43p-ha`（稳定、便于样板仪表盘）。多机部署时：

- 打开 `CONFIG_APP_HA_MQTT_DEVICE_ID_MAC_SUFFIX`，或  
- 每台烧录不同的 `CONFIG_APP_HA_MQTT_DEVICE_ID`

仅当客户网络无 mDNS 时，再 NVS 写入固定 IP（**免重烧**）：

```c
wifi_ha_mqtt_config_set("mqtt://192.168.1.50:1883", "panel", "secret");
wifi_ha_mqtt_client_apply_config_and_restart();
```

量产烧录：

```powershell
cd YC-SM43P-ESP32-S3-homeassistant
idf.py reconfigure build
idf.py -p COMx flash monitor
```

**注意：** 面板与 HA 必须同网段；跨网段 mDNS/IP 都救不了（见 `HA_MQTT_SUBNET_FIX.md`）。

---

## 4. 在 HA 侧可做的「自定义」（无需改 C）

| 需求 | 做法 |
|------|------|
| 仪表盘 | 概览编辑；或导入 [ha_dashboard_sm43p.yaml](./samples/ha_dashboard_sm43p.yaml) |
| 自动化 | 用 button/select/light/cover/climate 实体 |
| 改显示名 | 实体「名称」；或 MQTT 设备「名称」 |
| 区域 | 接受 `suggested_area` 或手动划区 |
| 外围传感器 | 另内部署 ESPHome 节点（`esphome_ha`），与面板共用同一 HA |
| 语音 / 远程 | Assist、Nabu Casa、或你方 VPN |

面板控件类型 ↔ HA 平台映射见 [HA_UI_ENTITIES.md](./HA_UI_ENTITIES.md)。

---

## 5. 轻度固件定制（仍属 L1）

在 **不深入改架构** 的前提下可做：

| 项 | 文件 / 开关 |
|----|-------------|
| 关 BLE 省内存 | `# CONFIG_APP_FEATURE_BLE is not set`（本工程默认建议关） |
| 主题 | Hub theme pack（出厂 slate 等） |
| Modbus 点表种子 | `main/app/app_modbus_map_config.h`（改完重编译） |
| 工程师点位 UI | `HUB_UI_ENGINEER_EDIT`（仅调试机打开） |

改完仍走 `idf.py reconfigure build flash`。

---

## 6. 多户 / 库存建议

1. 维护一张表：`客户 | HA_IP | MQTT用户 | device_id | 面板MAC`  
2. 每户独立 `defaults` 或脚本生成 `DEVICE_ID=sm43p-<mac后4位>`  
3. 出货前用同一台测试 HA 验证 Discovery，再改成客户 IP 重烧  
4. 说明书给客户只发 **L0**；本页留给你方工程师  

---

## 7. 常见故障（集成商版）

| 现象 | 原因 | 处理 |
|------|------|------|
| HA 网页通，实体全不可用 | 固件未开 HA MQTT 或 Broker IP 旧 | 查日志有无 `ha_mqtt:`；改 URI 重烧 |
| `select() timeout` | 跨网段 / 1883 未开 | 同网段；测 1883 |
| 旧实体名残留 | retain Discovery | HA 删旧 MQTT 设备 → 面板重启 |
| `.local` 打不开 | mDNS/Windows | 用 IPv4 |

详表：[TROUBLESHOOTING_HA_MQTT.md](./TROUBLESHOOTING_HA_MQTT.md)
