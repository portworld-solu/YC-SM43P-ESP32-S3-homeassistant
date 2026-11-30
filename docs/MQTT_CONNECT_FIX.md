# MQTT / 浏览器（历史探测笔记）

> **请优先使用排障总手册：** [TROUBLESHOOTING_HA_MQTT.md](./TROUBLESHOOTING_HA_MQTT.md)

## 要点摘要

- UI 端口以 `ha core info` → **`port:`** 为准（常见 **80**，不一定是 8123）
- 面板只依赖 **MQTT :1883**；URI 必须是**当前**可达的 HA 局域网 IP
- 探测：`tools/ha_lan_probe.ps1 -HaHost <IP>`

## 当前常用（会随 DHCP 变化，以探测为准）

```text
浏览器: http://192.168.35.57/
MQTT:   mqtt://192.168.35.57:1883
```
