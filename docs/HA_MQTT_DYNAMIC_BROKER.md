# 动态 Broker：不写死客户局域网 IP

## 问题

把 `mqtt://192.168.x.x:1883` 烧进固件后：

- 客户家路由器网段不同 → 面板永远连不上 HA  
- HA DHCP 换 IP → 全员「不可用」  
- 多机部署要反复 `reconfigure` / flash  

## 设计（已实现）— 任意同局域网

```text
换 Wi‑Fi / 插网线 / 任意家庭网段
        │
Wi‑Fi 或 ETH  GOT_IP
        │  wifi_ha_mqtt_client_on_netif_got_ip() → 每次重启客户端
        ▼
读配置：NVS ha_mqtt/uri  >  Kconfig（默认 homeassistant.local:1883）
        │
        ▼
*.local → 在本网段 mDNS 解析  |  已是 IP → 直连 :1883
        ▼
连接 Mosquitto → Discovery → HA 可用

屏上「网络」页也可填 HA 的 IP 并「保存并连接」（写入 NVS，免重烧）
```

| 优先级 | 来源 | 用途 |
|--------|------|------|
| 1 | NVS `ha_mqtt/uri` | 集成商/高级用户手动指定 IP（mDNS 失败时） |
| 2 | `CONFIG_APP_HA_MQTT_URI` | 出厂默认 **`mqtt://homeassistant.local:1883`** |
| 3 | mDNS | 把 `.local` 变成当前 LAN 上的真实 IP |

用户名/密码同样：NVS > Kconfig。

## API（L1/L2）

```c
#include "wifi_ha_mqtt_client.h"

/* 仅当 mDNS 不可用时写入，例如： */
wifi_ha_mqtt_config_set("mqtt://192.168.1.50:1883", "mqtt_user", "secret");
wifi_ha_mqtt_client_apply_config_and_restart();

/* 恢复自动发现：清空 NVS uri */
wifi_ha_mqtt_config_set("", NULL, NULL);  /* uri 空串 = erase */
wifi_ha_mqtt_client_apply_config_and_restart();
```

屏上 **网络** 页已提供「HA 主机 / IP + 保存并连接 / 自动发现」，调用同一 API，**无需重烧**。

## 客户侧要求

1. 面板与 HA **同一局域网**（同一 Wi‑Fi 或同一有线网段）  
2. HA 主机名保持默认 **`homeassistant`**（或改 NVS URI）  
3. Mosquitto 加载项运行，端口 **1883**  
4. MQTT 用户与出厂/Kconfig/NVS 一致  

### `ha core info` 的 port 不是 MQTT

| 来源 | 端口 | 用途 |
|------|------|------|
| `ha core info` → `port:` | **80** 或 **8123** | 浏览器打开 `http://IP/` |
| Observer | **4357** | Supervisor 健康页 |
| Mosquitto | **1883** | 面板 `mqtt://…:1883` |

写成 `mqtt://homeassistant.local:80` **无效**：80 是 HTTP。固件若发现 URI 误用 80/8123/4357 会强制改回 **1883**。

## 验收日志

```text
ha_mqtt: mDNS resolved homeassistant.local -> 192.168.x.x (current WiFi/ETH LAN)
ha_mqtt: device_id assigned (NVS): sm43p-ha-a1b2c3
ha_mqtt: started uri=mqtt://192.168.x.x:1883 device=sm43p-ha-a1b2c3 ...
ha_mqtt: connected to HA broker
```

若 mDNS 失败：

```text
ha_mqtt: mDNS query 'homeassistant' failed ...
```

→ 用 NVS 写入 `mqtt://<浏览器能打开的HA的IPv4>:1883`，不必改源码。

## 与固定 IP 文档的关系

旧文 [HA_MQTT_SUBNET_FIX.md](./HA_MQTT_SUBNET_FIX.md) 仍适用于「面板 .35、HA .3」跨网段：  
**动态发现不能跨二层网段**；必须先让面板与 HA 同网，再靠 mDNS/NVS。

## CH390 / Discovery 突发（SPI 以太网）

连上后若出现 `ch390.mac: PACK ERR`、`Writing didn't complete`、随后 `Client has not connected`：

- 原因：MQTT Discovery 在 GOT_IP 后瞬间灌入大量 retain 报文，SPI-ETH 打满掉线  
- 固件已：事件回调只订阅；`ha_mqtt_w` 延时后 **QoS0 + 间隔** 发 Discovery；断线中止  

期望日志：`connected` →（约 0.8s）→ `discovery published`（无中间 disconnect）。
