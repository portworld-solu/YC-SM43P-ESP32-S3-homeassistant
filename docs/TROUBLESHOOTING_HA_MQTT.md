# HA / MQTT 排障手册（YC-SM43P Home Assistant）

以后再出现「浏览器打不开 / 面板连不上 HA / 超时重连」，按本文顺序查。  
相关短文可作附录，**以本文为准**。

---

## 0. 30 秒结论口诀

```text
浏览器  ←→  HA Core HTTP 端口（看 ha core info → port，常见 80，不一定是 8123）
面板    ←→  Mosquitto :1883（固件 CONFIG_APP_HA_MQTT_URI）
Observer:4357 只能证明 Supervisor，不能代替 UI，也不能代替 MQTT
面板与 Broker 必须同一可达网段（同 /24 或有路由）
不要用 homeassistant.local 写进固件；浏览器也优先用 IP
巴法云与 HA MQTT 不要同时开
```

---

## 1. 端口对照（最容易混）

| 端口 | 服务 | 谁用 | 常见误判 |
|------|------|------|----------|
| **80** 或 **8123** | HA Core 网页 | 浏览器 | 只测 8123 → 误报「Core 挂了」；以 `ha core info` 的 **`port:`** 为准 |
| **1883** | Mosquitto MQTT | **面板固件** | 浏览器能开 ≠ MQTT 通；MQTT 通 ≠ 浏览器能开 |
| **4357** | Observer | 运维页 | Healthy 只说明 Supervisor |
| **8883** | MQTT TLS | 可选 | 未配证书时 FAIL 正常 |
| **6053** | ESPHome API | `esphome_ha` 外围 | **本面板不用** |

VMware HA 控制台：

```bash
ha core info          # 看 port / boot / version；ip_address=172.30.x 是 Docker 内网，不是局域网 IP
ha
```

浏览器地址示例：

```text
http://192.168.35.57/          # 若 port: 80
http://192.168.35.57:8123/     # 仅当 port: 8123
```

---

## 2. 本机一键探测

```powershell
cd YC-SM43P-ESP32-S3-homeassistant\tools
.\ha_lan_probe.ps1
# 或指定主机：
.\ha_lan_probe.ps1 -HaHost 192.168.35.57
.\ha_lan_probe.ps1 -Watch
```

期望：`:80` 或 `:8123` 其一 OPEN，且 **`:1883 OPEN`**。  
`mDNS A` 可提示 HA 当前 IP；若与固件 URI 不一致 → 改 URI 重烧。

辅助：

```powershell
Resolve-DnsName homeassistant.local -Type A
ping 192.168.35.xx
Test-NetConnection 192.168.35.xx -Port 1883
Test-NetConnection 192.168.35.xx -Port 80
```

---

## 3. 症状 → 原因 → 处理

### 3.1 浏览器打不开，测 8123 失败

| 可能原因 | 怎么确认 | 处理 |
|----------|----------|------|
| UI 实际在 **:80** | `ha core info` → `port: 80`；`:80` OPEN、`:8123` REFUSED | 打开 `http://<IP>/`，不要加 `:8123` |
| Core 真挂了 | `:80` 与 `:8123` 都 FAIL；Observer 可能仍 Healthy | `ha core logs` → `ha core restart` / `rebuild` |
| 用了 `.local` + IPv6 `fe80::` | 浏览器卡住；A 记录正常 | 改用 IPv4：`http://192.168.x.x/` |
| HA 换了网段/IP | ping 旧 IP 超时；mDNS 指向新 IP | 更新书签；固件 URI 一并改 |

### 3.2 面板日志：`select() timeout` / `Error transport connect` / `ha_mqtt: disconnected`

```text
E esp-tls: select() timeout
E mqtt_client: Error transport connect
E ha_mqtt: mqtt error uri=mqtt://192.168.35.46:1883 — TCP/TLS ...
```

| 含义 | 说明 |
|------|------|
| 对 **明文 mqtt://** | 多半是 **TCP 到不了 Broker**（IP 错、跨网段、Mosquitto 未监听），不是密码错 |
| 密码错时 | 通常能建连，再 CONNACK 拒绝（日志不同） |

| 可能原因 | 处理 |
|----------|------|
| URI 仍是旧 IP（如 `.46`，HA 已是 `.57`） | 改 `CONFIG_APP_HA_MQTT_URI` → `reconfigure build flash` |
| HA 在 `192.168.3.x`，面板 Wi‑Fi 在 `192.168.35.x` | **同网段**：HA 桥接 WLAN，或面板网线进 HA 网段（见 [HA_MQTT_SUBNET_FIX.md](./HA_MQTT_SUBNET_FIX.md)） |
| Mosquitto 未装/未映射 1883 | 加载项启动 Mosquitto；PC 上 `:1883` 必须 OPEN |
| 烧了巴法固件 / 双开 | 关 `APP_FEATURE_MQTT`，开 `APP_FEATURE_HA_MQTT`；日志应无 `bemfa_mqtt` |

### 3.3 日志是 `bemfa_mqtt` 而不是 `ha_mqtt`

| 原因 | 处理 |
|------|------|
| 烧的是 `customer_sdk` 且 Bemfa 开着 | 改用 **`this repository`** 编译烧录 |
| sdkconfig 未关巴法 | `# CONFIG_APP_FEATURE_MQTT is not set` + `CONFIG_APP_FEATURE_HA_MQTT=y` |

正确启动日志应类似：

```text
I ha_mqtt: started uri=mqtt://192.168.35.57:1883 device=sm43p-ha ...
I ha_mqtt: connected to HA broker
I ha_mqtt: discovery published for device=sm43p-ha
```

### 3.4 MQTT 已通，HA 里没有设备 / 仍是旧实体名

1. HA → 设置 → 设备与服务 → **MQTT** 集成已添加（用户密码与固件一致）  
2. 设备名：**SM43P Hub Panel**（`device_id=sm43p-ha`）  
3. 仍见 `Panel R0 S0`：删旧 MQTT 设备后重启面板（Discovery retain 更新）  
4. 实体说明：[HA_UI_ENTITIES.md](./HA_UI_ENTITIES.md)

### 3.5 `wifi:m f null` + internal heap 极低

内部 SRAM 耗尽 → Wi‑Fi/MQTT 分配失败。  
HA 工程已默认关 BLE；避免巴法+HA 双 MQTT；必要时减 UI/功能。  
堆恢复后仍 timeout → 回到 **3.2 网段/IP**。

### 3.6 「以前 esphome_ha 可以，融合面板反而不行」

两条协议不同（`api:6053` vs MQTT `:1883`），但都依赖 **Core 在跑 + 网络可达**。  
融合 SDK **不会**关掉 HA 的 80/1883。常见是：测错端口、URI 过期、或验收只盯浏览器。  
详见 [WHY_ESPHOME_WORKED_PANEL_BLOCKED.md](./WHY_ESPHOME_WORKED_PANEL_BLOCKED.md)。

### 3.7 AHT20 / standby 日志

```text
W ui_bg: AHT20 not present ...
I hub_standby: enter low-power standby
```

与 MQTT **无关**（无传感器 / 息屏）。可忽略或按提示关 `AHT20_ENABLE`。

---

## 4. 改 Broker IP 后必做

编辑（至少一处，建议 defaults + 当前 sdkconfig 一致）：

```text
config/sdkconfig.ha_panel.defaults
sdkconfig
# 若误用 SDK 工程烧录，同步：
customer_sdk/sdkconfig
```

```text
CONFIG_APP_FEATURE_HA_MQTT=y
# CONFIG_APP_FEATURE_MQTT is not set
CONFIG_APP_HA_MQTT_URI="mqtt://<当前HA局域网IP>:1883"
CONFIG_APP_HA_MQTT_USER="..."
CONFIG_APP_HA_MQTT_PASSWORD="..."
CONFIG_APP_HA_MQTT_DEVICE_ID="sm43p-ha"
```

```powershell
cd YC-SM43P-ESP32-S3-homeassistant
idf.py reconfigure build flash monitor
```

**只改 defaults 不 `reconfigure`，旧 sdkconfig 里的 URI 仍会进固件。**

---

## 5. 标准验收清单

- [ ] PC：`.\tools\ha_lan_probe.ps1 -HaHost <HA-IP>` → UI 端口 + **1883** OK  
- [ ] 浏览器：`http://<HA-IP>/` 或带正确 port 能进 HA  
- [ ] 监视器：`ha_mqtt: connected`，无 `bemfa_mqtt`，无持续 `select() timeout`  
- [ ] HA → MQTT 设备 **SM43P Hub Panel** 在线，温湿度/开关等实体可见  
- [ ] 面板与 HA 同网段（例如都是 `192.168.35.x`）

---

## 6. 历史案例（便于对号入座）

| 日期 | 现象 | 根因 | 解决 |
|------|------|------|------|
| 2026-11-05 | 浏览器打不开；8123 FAIL；1883 后通 | UI 在 **:80**，误测 8123 | 用 `http://IP/`；`ha core info` → port |
| 2026-11-05 | Observer Healthy，以为 MQTT 好了 | 4357 ≠ 1883 | 装/开 Mosquitto，测 1883 |
| 2026-11-06 | `bemfa_mqtt` + heap 耗尽 | 烧了巴法工程 | 改 `this repository`，关 Bemfa |
| 2026-11-06 | `ha_mqtt` timeout → `.46` | HA 迁到 `192.168.3.136`，面板在 `.35` | 同网段；后 HA 回到 `.57`，URI 改为 `.57` |
| 2026-11-06 | 日志已提示 URI=`.46` 仍超时 | 固件未改 IP / 未重烧 | URI=`mqtt://192.168.35.57:1883` 后 flash |

---

## 7. 文档索引

| 文档 | 用途 |
|------|------|
| **本文** | 排障总手册 |
| [HA_MQTT_SUBNET_FIX.md](./HA_MQTT_SUBNET_FIX.md) | 跨网段专题 |
| [HA_UI_ENTITIES.md](./HA_UI_ENTITIES.md) | Discovery 实体列表 |
| [MQTT_CONNECT_FIX.md](./MQTT_CONNECT_FIX.md) | 早期探测笔记 |
| [HA_CORE_8123_DEEP_ANALYSIS.md](./HA_CORE_8123_DEEP_ANALYSIS.md) | port 80 更正过程 |
| [WHY_ESPHOME_WORKED_PANEL_BLOCKED.md](./WHY_ESPHOME_WORKED_PANEL_BLOCKED.md) | 与 ESPHome 路径对比 |
| [ANALYSIS_AND_DESIGN.md](./ANALYSIS_AND_DESIGN.md) | 工程设计 |

工具：`tools/ha_lan_probe.ps1` · `tools/mqtt_smoke_sub.ps1`
