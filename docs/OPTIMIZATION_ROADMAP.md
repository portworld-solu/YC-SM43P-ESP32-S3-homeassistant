# 项目分析与优化路线图

基于当前本仓库 + HA MQTT 实测结论（2026-11）。

---

## 1. 现状结论

| 维度 | 状态 |
|------|------|
| 显示 / Hub UI | 成熟（本树自包含；可与 SDK 单向同步） |
| HA MQTT Discovery | 可用（Hub + 4 房间 + light/cover/climate…） |
| 量产可交付性 | **弱**：Broker IP 烧进固件，HA IP 一变实体全「不可用」 |
| L0 客户自助 | **不足**：无法自己改服务器地址 |
| L1 集成商 | 可行但靠 `reconfigure`/`flash`，人力成本高 |
| L2 开发者 | 源码路径清晰，缺产品化配置层 |
| 国际化 | UI 有 ZH/EN；Discovery 曾写死中文房间名（已改为跟随 `hub_model_room_name`） |

---

## 2. 已完成的关键修复

1. `Kconfig` 补齐 `APP_FEATURE_HA_MQTT` 及 URI/账号/`device_id`  
2. `sdkconfig` 写入 HA MQTT，烧录后日志：`connected` + `discovery published`  
3. 客户分层文档：`CUSTOMER_PATHS` + L0/L1/L2  
4. Discovery 房间名跟随面板语言（利于海外 Area）

---

## 3. 优化优先级

### P0 — 不完成则难以卖给普通客户

| 项 | 状态 | 说明 | 受益 |
|----|------|------|------|
| 默认 `homeassistant.local` + **mDNS**（随当前 Wi‑Fi/ETH 网段） | **已做** | 见 [HA_MQTT_DYNAMIC_BROKER.md](./HA_MQTT_DYNAMIC_BROKER.md) | L0/L1 |
| MQTT URI/用户/密码 → **NVS API** | **已做** | `wifi_ha_mqtt_config_set` | L1 |
| `device_id` + MAC 后缀写入 NVS | **已做** | 多机再开 `MAC_SUFFIX`；默认稳定 `sm43p-ha` | L1 |
| 屏上 Broker（网络页） | **已做** | Host/IP + 保存并连接 / 自动发现 + 状态行 | L0 |
| GOT_IP 重解析 | **已做** | 换 Wi‑Fi/ETH 后 `on_netif_got_ip` → RESTART | L0 |
| 配网引导强化 | 待做 | 首次开机强制 Wi‑Fi；失败可重试 | L0 |
| 出厂 defaults **无真实密码** | **已做** | defaults/example 空账号；屏上填写 | 安全 |
| 设置 → **系统信息**（最后一项） | **已做** | 见 [SYSTEM_CONFIG_TABLE.md](./SYSTEM_CONFIG_TABLE.md)、仿写参照 [HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md](./HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md) | L0/L1 |

### P1 — 体验与售后

| 项 | 说明 |
|----|------|
| 屏上状态条 | 网络页 + 系统页已有 HA/设备快照；可再扩首页总览 |
| 英文用户包 | L0 PDF + 实体一页表 + Dashboard YAML |
| 旧 Discovery 清理策略文档化 + 一键「重新发布」 | 减少「不可用」投诉 |
| `ha_lan_probe` 脚本随交付给 L1 | 测 :80/:1883 |

### P2 — 进阶

| 项 | 说明 |
|----|------|
| `mqtts://` + 证书 | 企业/公网场景 |
| SoftAP / 配网页填 Broker | 更接近消费电子 |
| HA Blueprint / 官方卡片 | 一键仪表盘 |
| 房间数 / 名称可配置表 | 不必改 `hub_model` 硬编码 |

---

## 4. 按客户档位的「该优化什么」

```text
L0 用户感知：配网是否顺、设备是否自动出现、名字是否英语、坏了找谁
     ↑ 依赖 P0 NVS Broker + 状态提示 + 英文 Discovery

L1 集成商感知：每户重烧是否痛苦、多机 ID、排障是否有脚本
     ↑ 依赖 P0 device_id + P1 探针/文档

L2 开发者感知：配置层是否干净、SDK 与产品边界、可测试契约
     ↑ 依赖 NVS API、Kconfig 清晰、MQTT 契约稳定
```

---

## 5. 建议迭代顺序（工程）

1. **NVS schema**：`ha_mqtt_uri/user/pass/device_id`，启动时覆盖 Kconfig 默认值  
2. **设置页**最小表单（或复用现有 Wi‑Fi 设置页扩展一页）  
3. MAC 后缀 `device_id`  
4. 状态 UI  
5. 英文包装与 Blueprint  

每完成一项：更新 L0/L1/L2 文档中「做得到 / 做不到」表格。

---

## 6. 非目标（避免分心）

- 把大屏改成 ESPHome 驱动 RGB（已否决，显示栈走本固件）  
- 巴法与 HA 双开（内存与认知混乱）  
- 用厂家云替代客户家 HA（与产品定位不符）  
