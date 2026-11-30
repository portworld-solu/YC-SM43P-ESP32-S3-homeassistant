# HA UI 端口分析（更正：Core 在 :80）

> 总手册：[TROUBLESHOOTING_HA_MQTT.md](./TROUBLESHOOTING_HA_MQTT.md)（§1 / §3.1）

## 关键更正（2026-11-05 17:33）

此前把 `:8123 REFUSED` 判成「Core 未启动」——**不完整**。

你在 VMware 执行的 `ha core info` 证明：

| 字段 | 值 | 正确解读 |
|------|-----|----------|
| **port** | **80** | UI 对外（经主机映射后）是 **HTTP :80**，不是 8123 |
| boot | true | 开机拉起 Core |
| watchdog | true | 看门狗开启 |
| version | 2026.10.4 | Core 镜像正常 |
| ip_address | 172.30.32.1 | **hassio Docker 网**，不是 `192.168.35.46`；局域网仍用 `.46` |
| image | qemux86-64-homeassistant | VMware/QEMU HAOS 正常 |

本机复测：

```text
:80   OPEN  → HTTP 200  <title>Home Assistant</title>
:8123 REFUSED           ← 因 port=80，属预期
:1883 OPEN              ← Mosquitto
:4357 OPEN              ← Observer
```

→ **浏览器地址：`http://192.168.35.46/`**  
→ 再执行 `ha core rebuild` **没有必要**（除非 UI :80 也挂了）。

为何变成 80：常见于 `configuration.yaml` 里：

```yaml
http:
  server_port: 80
```

或历史改过 HTTP 端口；以 `ha core info` 的 `port:` 为准。

---

## 曾误判的时间线（保留作教训）

1. 只测 `:8123` → FAIL → 误报 Core DOWN  
2. Observer Healthy + Mosquitto UP → 其实 Supervisor/插件都正常  
3. `ha core start` 「成功」→ Core 本就该在 / 已在 :80  
4. 融合 `customer_ha_panel` **与端口无关**

探测脚本已改为 **同时测 :80 与 :8123**，任一 OPEN 即视为 UI 可用。

---

## 现在该做的验收

```powershell
cd e:\show\lvglframe\customer_ha_panel\tools
.\ha_lan_probe.ps1
# 期望: VERDICT: Core UI + MQTT OK. Browser: http://192.168.35.46/
```

浏览器 → MQTT 集成 → 面板 `sm43p-ha` 出现。  
面板固件 URI 仍为 `mqtt://192.168.35.46:1883`。

归因对照：[WHY_ESPHOME_WORKED_PANEL_BLOCKED.md](./WHY_ESPHOME_WORKED_PANEL_BLOCKED.md)
