# 为什么觉得「esphome_ha 可以、融合原生反而不行」

> 总手册：[TROUBLESHOOTING_HA_MQTT.md](./TROUBLESHOOTING_HA_MQTT.md)（§3.6）

## 2026-11-05 17:33 更正（必读）

`ha core info` → **`port: 80`**。本机实测 **`:80` HTTP 200（Home Assistant）**，`:8123` REFUSED **是正常现象**。

此前 Watch 只盯 `:8123`，把「端口改过」误判成「Core 挂了」。  
**融合 SDK 没有弄坏 HA；浏览器应打开 `http://192.168.35.46/`，不要加 `:8123`。**

旧 Watch（16:58–17:08）真实含义更新为：

```text
:8123  REFUSED   ← Core 未监听 8123（因 port=80）
:80    OPEN      ← 当时未测；现已确认 UI 在这里
:4357  OPEN      ← Supervisor
:1883  OPEN      ← Mosquitto；panel 依赖此端口
```

---

## 1. 两条进 HA 的路，根本不是同一根线

```text
  【路径 C：esphome_ha】     浏览器 ──:80──► HA Core ◄──api:6053── 设备
  【路径 A：ha_panel】       浏览器 ──:80──► HA Core ◄──MQTT── :1883 ◄── 面板
```

（本机 `ha core info` → **port: 80**；经典文档写的 :8123 以 info 为准。）

| | esphome_ha | this repository |
|--|------------|-------------------|
| 协议 | `api:` / :6053 | MQTT Discovery / :1883 |
| HA 设备类型 | ESPHome 集成 | MQTT 集成 |
| 依赖 Core UI | **要**（现为 **:80**） | **要**（**:80**） |
| 依赖 Mosquitto | 通常不要 | **要**（已 OPEN） |
| 融合 SDK | 无关 | 只换大屏固件，不改 HA 端口 |

融合工程做了什么：Junction + `EXTRA_COMPONENT_DIRS` 指向 `customer_sdk`，默认打开 `APP_FEATURE_HA_MQTT`。  
**没有任何一步会去停 HA Core、改 VMware 网卡、或占用 :8123。**

---

## 2. 用你自己的日志证明「因果不在融合」

| 证据 | 说明 |
|------|------|
| `ha core info` → **port: 80** | UI 不在 8123 |
| 本机 `:80` HTTP 200 + 标题 Home Assistant | Core **一直可用** |
| Watch 只测 `:8123` → 长期 REFUSED | **测错端口**，不是融合搞挂 Core |
| `:1883` 一直 OPEN | panel MQTT 侧就绪 |
| 改的是 ESP 工程 | **碰不到** HA 的 `server_port` |

「融合后浏览器不行」≈ 仍用书签/`…:8123`，而当前实例是 **`http://192.168.35.46/`**。  
改回刷 esphome **不会**让 :8123 突然可用；要用对端口，两条路径的 UI 都在 **:80**。

---

## 3. 为何体感上「ESPHome 顺、面板难」

即便 Core 恢复后，两条路径体验也不同（这是设计差异，不是融合 bug）：

1. **ESPHome**：装好 ESPHome 集成 → 填 IP → 完事（你已走过 plaintext pairing）。  
2. **Panel MQTT**：要 **Mosquitto 插件 + 用户密码 + HA「MQTT」集成 + Discovery**；少一步就「设备不出现」。  
3. 验收习惯：你一直用 **浏览器**。Core 一挂，所有「进 HA」的验收全灭，容易误判成「换固件换坏了」。

当前端口状态反而说明 **panel 网络侧比之前更近一步**：`:1883` 已通；缺的是 **Core 起来后消费 discovery**。

---

## 4. 优化与正确验收（别再用 :8123 判断 panel）

### A. 浏览器（已通）

打开：**`http://192.168.35.46/`**（不要 `:8123`）。  
`.\ha_lan_probe.ps1` 应显示 `Core UI + MQTT OK`。

### B. 仍可用 MQTT 旁路验收 panel

```powershell
# 若已装 mosquitto 客户端：
mosquitto_sub -h 192.168.35.46 -p 1883 -u yangchenggong -P yangyunfang1234 -t '#' -v
```

面板上线后应看到 `homeassistant/.../config` 与 `sm43p-ha/...` 主题。  
这比盯 `:8123` 更能证明 **融合固件 MQTT 路径是好的**。

### C. 产品分工不要退回「大屏再刷 ESPHome」

| 角色 | 工程 | 协议 |
|------|------|------|
| 大屏中控 | **this repository** | MQTT :1883 |
| 外围节点 | **esphome_ha** | api :6053 |
| 大脑 | HA Core :8123 + Mosquitto | — |

退回整机 ESPHome = 再买撕裂/弱 UI，且 **仍然过不了现在的 :8123**。

### D. 仓库侧已有工具

- `tools/ha_lan_probe.ps1` — 端口分流  
- `docs/HA_CORE_8123_DEEP_ANALYSIS.md` — Core 修复  
- 本文 — 纠正「融合导致不行」的归因  

---

## 5. 一句话

**Core 没挂，UI 在 `:80`；`:8123` 拒绝是改过端口后的正常现象。  
融合没有弄坏 HA。打开 `http://192.168.35.46/`，配好 MQTT 集成，panel 的 `sm43p-ha` 就会出现。**
