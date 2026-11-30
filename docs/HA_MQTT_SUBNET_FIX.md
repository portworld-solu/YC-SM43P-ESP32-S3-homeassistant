# HA MQTT `select() timeout` — 网段不一致（2026-11-06）

> 总手册：[TROUBLESHOOTING_HA_MQTT.md](./TROUBLESHOOTING_HA_MQTT.md)（§3.2 / §6）

## 日志含义

```text
E esp-tls: select() timeout
E mqtt_client: Error transport connect
W ha_mqtt: disconnected
```

对 `mqtt://…:1883` 而言，这通常是 **TCP 连不上 Broker**（不是帐号密码）。  
密码错一般会先连上再 CONNACK 拒绝。

## 本机实测拓扑

| 节点 | 地址 | 状态 |
|------|------|------|
| 面板 Wi‑Fi（日志） | `192.168.35.41`（SSID HW） | 只能直接访问 **192.168.35.0/24** |
| 固件 URI（旧） | `mqtt://192.168.35.46:1883` | **.46 已超时，无人应答** |
| HA OS（现） | `192.168.3.136`（VMware MAC `00-0c-29-…`） | `:80` `:1883` `:4357` 在 **.3 网段** 正常 |
| PC | 同时有 `.35.12`(WLAN) + `.3.113`(以太网) | PC 两边都能到，**面板不能** |

→ 面板在 `.35`，HA 在 `.3`：**改 URI 成 `.3.136` 面板照样 timeout**（除非中间路由打通）。

## 正确修法（二选一）

### 方案 A（推荐）：HA 桥回 Wi‑Fi 网段

VMware → HA 虚拟机 → 设置 → 网络适配器 → **桥接模式** → 选 **WLAN / 无线网卡**（与面板同一物理网）。

重启 HA 后应拿到 `192.168.35.x`。然后：

```powershell
cd YC-SM43P-ESP32-S3-homeassistant\tools
.\ha_lan_probe.ps1 -HaHost 192.168.35.<新IP>
```

`:1883 OPEN` 后改固件：

```text
CONFIG_APP_HA_MQTT_URI="mqtt://192.168.35.<新IP>:1883"
```

`idf.py reconfigure build flash monitor`，日志应出现：

```text
ha_mqtt: started uri=mqtt://192.168.35.…
ha_mqtt: connected to HA broker
ha_mqtt: discovery published
```

### 方案 B：面板有线进 `.3` 网

网线接到与 HA 同一交换机/路由器（`192.168.3.0/24`），用以太网拿 IP，URI 设：

```text
CONFIG_APP_HA_MQTT_URI="mqtt://192.168.3.136:1883"
```

## 固件开关（已改）

| 工程 | Bemfa | HA MQTT |
|------|-------|---------|
| `sdkconfig` | 关 | 开 |
| `customer_sdk/sdkconfig` | **已改为关** | **已改为开** |

请从 **`this repository`** 编译烧录，确认无 `bemfa_mqtt` 日志。

## 浏览器

HA UI：`http://192.168.3.136/`（当前）；桥回 `.35` 后改用新 IP 的 `http://…/`（`ha core info` → `port:`）。
