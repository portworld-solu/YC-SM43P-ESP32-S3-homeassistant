# HA 界面：房间 / 区域 / 完整控制

源码：`customer_sdk/components/cloud_wifi/src/wifi_ha_mqtt_client.c`  
设备 ID（默认）：稳定 **`sm43p-ha`**（`CONFIG_APP_HA_MQTT_DEVICE_ID`）。  
多机部署再打开 `APP_HA_MQTT_DEVICE_ID_MAC_SUFFIX`。  
若 HA 里还有 `sm43p-ha-f68550` 等带 MAC 的旧设备：删掉，保留/等待 `sm43p-ha`。

默认 **不** 给每个实体加 `availability_topic`（避免误显示 Unavailable、select 无法点）。  
链路状态看诊断实体：**SM43P Panel Online**。需要严格上下线时再开 `APP_HA_MQTT_ENTITY_AVAILABILITY`。

烧录并连上 Mosquitto 后，HA 里应出现 **1 个网关 + 4 个房间设备**（名称含新 device_id），并建议区域。

---

## 设备与区域结构

```text
SM43P Hub Panel          ← 网关（温湿度/情景/布防/房间选择）
 ├── SM43P · Living/客厅 ← suggested_area 跟随面板语言
 ├── SM43P · Bedroom/主卧
 ├── SM43P · Kitchen/厨房
 └── SM43P · Study/书房
```

房间名来自 `hub_model_room_name()`（面板 ZH/EN）。  
首次发现后：设置 → 区域 → 确认 Area；设备归入对应区域后按区域做仪表盘。  
客户分层用法见 [CUSTOMER_PATHS.md](./CUSTOMER_PATHS.md)。

房间设备通过 `via_device` 挂在 Hub 下。

---

## 网关实体（SM43P Hub Panel）

| 类型 | 名称 | 作用 |
|------|------|------|
| sensor | 室内温度 / 湿度 / 功率 / 在线点数 | 状态 |
| sensor | 当前情景 / 当前房间 | 只读同步 |
| select | **情景模式** | home/away/sleep/movie/guest/eco/morning/alloff |
| button | **情景·回家** 等 8 个 | 一键下发情景 |
| select | **面板房间** | 客厅/主卧/厨房/书房 → 切面板 UI 房间页 |
| switch | 布防 | armed |
| text | 屏上提示 | Toast |

---

## 各房间控件类型映射（完整控制）

| 面板控件 | HA 平台 | 可操作 |
|----------|---------|--------|
| 主灯等开关灯 | **light** | 开/关 |
| 灯带/调光 | **light** | 开/关 + 亮度 0–100 |
| 窗帘/卷帘 | **cover** | 开/关/停 + 位置 % |
| 空调 | **climate** | off/cool + 设定温度 16–30 + 当前温度 |
| 地暖 | **climate** | off/heat + 设定温度 |
| 风扇 | **fan** | 开/关 |
| 插座 | **switch** | 开/关 |

实体名仅为控件名（如「主灯」），归属在对应房间设备下，不再塞进同一个「Living Room」设备。

---

## 仪表盘建议

1. **按区域**：每个区域一张卡片，自动带上该房 light/cover/climate  
2. **网关卡**：情景按钮一行 + 面板房间 select + 布防  
3. **概览**：温度/湿度/功率 badge  

---

## 验收

1. 监视器：`ha_mqtt: connected` → `discovery published hub=sm43p-ha rooms=4`  
2. 设备与服务 → 设备：看到 Hub + 四个「SM43P · xxx」  
3. 区域中出现客厅/主卧/厨房/书房（或手动确认 suggested_area）  
4. 客厅灯带可调亮度；窗帘可拖位置；空调为 climate 卡片  
5. 「面板房间」选「书房」→ 面板跳到书房页  

若仍残留旧的 `Panel R0 Sx` / 单设备下的 switch：删除旧 MQTT 设备后重启面板（固件会清旧 discovery retain）。

---

## 编译

```powershell
cd YC-SM43P-ESP32-S3-homeassistant
idf.py build flash monitor
```

排障：[TROUBLESHOOTING_HA_MQTT.md](./TROUBLESHOOTING_HA_MQTT.md)
