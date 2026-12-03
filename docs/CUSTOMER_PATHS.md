# 客户路径总览 / Customer Paths

本页帮助你选择正确文档。面板固件是 **Home Assistant MQTT 设备**（不是 ESPHome）。

This page helps you pick the right guide. The panel is an **HA MQTT device** (not ESPHome).

---

## 选哪条路？

| 你是谁 | 能力 | 读这份 | 典型动作 |
|--------|------|--------|----------|
| 家庭用户 / 零售买家 | 不会编程 | [GUIDE_L0_END_USER.md](./GUIDE_L0_END_USER.md) | 装 HA → 配 Wi‑Fi → 等设备出现 → 做仪表盘 |
| 集成商 / 电工 / 轻度折腾 | 会改配置、YAML、烧录工具 | [GUIDE_L1_INTEGRATOR.md](./GUIDE_L1_INTEGRATOR.md) | 改 Broker IP、device_id、Dashboard、多机部署 |
| 固件 / 产品开发者 | ESP-IDF、C、可改源码 | [GUIDE_L2_DEVELOPER.md](./GUIDE_L2_DEVELOPER.md) | 改 UI/Modbus/Discovery、产品化、分支维护 |

产品分析与优化路线：[OPTIMIZATION_ROADMAP.md](./OPTIMIZATION_ROADMAP.md)  
**动态 Broker（勿写死 IP）**：[HA_MQTT_DYNAMIC_BROKER.md](./HA_MQTT_DYNAMIC_BROKER.md)  
**浏览器没效果**：[VERIFY_HA_BROWSER.md](./VERIFY_HA_BROWSER.md)  
实体说明：[HA_UI_ENTITIES.md](./HA_UI_ENTITIES.md)  
连不上时：[TROUBLESHOOTING_HA_MQTT.md](./TROUBLESHOOTING_HA_MQTT.md)  
系统信息 / 配置表：[SYSTEM_CONFIG_TABLE.md](./SYSTEM_CONFIG_TABLE.md) · 仿写设置子页：[HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md](./HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md)

---

## 架构（所有客户共用）

```text
客户家局域网
├── Home Assistant 主机（自建或集成商上门安装）
│     └── Mosquitto 加载项 :1883
├── 手机 / 浏览器 → http://<HA-IP>/
└── SM43P 面板 (Wi‑Fi 或网线) → MQTT Discovery / 控制
```

- **HA 服务器通常装在客户家里**，不是厂家云。  
- 中间商常见工作：上门装 HA 主机并配好，而不是把设备接到中间商机房。  
- 面板 **不会** 通过改网页自带配置站；当前量产配置仍依赖出厂烧录 + 屏上 Wi‑Fi。

---

## 三档能力边界（避免越权期望）

| 事项 | L0 用户 | L1 集成商 | L2 开发者 |
|------|---------|-----------|-----------|
| 使用面板控灯/空调 | ✅ | ✅ | ✅ |
| 在 HA 里改自动化 / 仪表盘 | ✅ | ✅ | ✅ |
| 改 MQTT 用户名密码 / Broker IP | ❌（需经销商预烧） | ✅ 改 defaults 重烧 | ✅ |
| 改房间名、点位、主题 | ❌ | 部分（配置/YAML） | ✅ 改源码 |
| 自己编译 ESP-IDF | ❌ | 可选 | ✅ |
| 加 ESPHome 外围传感器 | 可选（别人帮） | ✅ | ✅ |
