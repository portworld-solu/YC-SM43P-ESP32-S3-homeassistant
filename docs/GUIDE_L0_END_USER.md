# L0 — 终端用户指南（无需编程）

**Audience:** homeowners, retail buyers, non-developers.  
**Goal:** use the panel with Home Assistant without writing code or flashing firmware.

配套总览：[CUSTOMER_PATHS.md](./CUSTOMER_PATHS.md)

---

## 1. 你需要准备什么

1. 一台已安装的 **Home Assistant**（树莓派 / 迷你主机 / 虚拟机均可）  
2. 同一家庭 Wi‑Fi（或网线）  
3. 本产品面板（出厂已烧录 HA 固件）  
4. 手机安装 **Home Assistant** App（可选）

> 若你还没有 HA：请经销商/集成商上门安装，或购买「HA 小主机套装」。本指南不教安装操作系统。

---

## 2. 在 Home Assistant 里准备 MQTT（只需一次）

1. 打开 HA：浏览器访问 `http://<你家HA的IP>/`（不要依赖 `homeassistant.local` 若打不开）  
2. **设置 → 加载项 → 应用商店** → 安装 **Mosquitto broker** → 启动  
3. **设置 → 设备与服务 → 添加集成 → MQTT**  
4. 按经销商说明书填写 MQTT 用户名/密码（出厂固件已写好对应账号时，按说明书填即可）

---

## 3. 让面板上网并找到 HA

1. 通电，打开面板 **网络** 页  
2. 打开 Wi‑Fi，扫描并连接与 HA **同一路由器** 的热点（或插网线）  
3. **Home Assistant** 一栏默认 `homeassistant.local`（自动发现）  
   - 连不上时：在输入框填 HA 的 IP（如 `192.168.1.50`）  
   - **MQTT 用户/密码**：填 Mosquitto 里创建的账号（**不是**打开 HA 网页时的登录名）  
   - → **保存并连接**；或点 **自动发现** 只恢复主机名  
4. 换家里另一个 Wi‑Fi / 换路由器后：只要还在同一局域网，一般会自动重连；仍失败再填新 IP

面板与 HA **必须同一局域网**（例如都是 `192.168.x.x`）。

## 3.1 系统信息（售后自查）

**设置 → 系统信息**（列表最底部）：可查看芯片/MAC/本机 IP、固件版本与编译时间、本机支持哪些功能（如 HA MQTT）、以及当前 HA URI / MQTT 用户等运行配置。完整配置对照表见工程文档 `docs/SYSTEM_CONFIG_TABLE.md`。

---

## 4. 在 HA 里找到设备

1. **设置 → 设备与服务 → MQTT**  
2. 应出现类似：  
   - **SM43P Hub Panel**（网关）  
   - **SM43P · Living / Bedroom / …**（或中文房间名，取决于面板语言）  
3. 若显示「不可用」：等待 1–2 分钟；仍不行 → 联系经销商（多半是 Broker 地址未对准你家 HA）

首次发现后建议：

- **设置 → 区域**：确认客厅/卧室等区域  
- 把各房间设备归入对应区域  

实体说明见：[HA_UI_ENTITIES.md](./HA_UI_ENTITIES.md)

---

## 5. 你可以自定义什么（不用写代码）

| 自定义 | 在哪里做 |
|--------|----------|
| 仪表盘卡片、房间视图 | HA → 概览 → 编辑仪表盘 |
| 自动化（日落关灯、离家全关） | HA → 设置 → 自动化 |
| 情景按钮（回家/睡眠…） | 使用已发现的 **button / select** 实体 |
| 语音 / App 远程 | HA App；远程建议官方 Nabu Casa 或经销商方案 |
| 改实体显示名 | 实体设置里「名称」重命名（不改固件） |

**不需要**安装 ESP-IDF，**不需要**改面板程序。

---

## 6. 你做不到、需要找经销商的事

- 改面板出厂 MQTT 服务器 IP / 账号  
- 改房间数量、控件类型、Modbus 点位  
- 换主题固件、开工程编辑模式  
- 编译烧录新固件  

---

## 7. 日常验收清单

- [ ] 能打开 HA 网页  
- [ ] Mosquitto 在运行  
- [ ] 面板已连 Wi‑Fi  
- [ ] MQTT 下 Hub + 房间设备为 **可用**  
- [ ] 点 HA 里某盏灯，面板对应控件同步  

失败时把现象发给经销商即可；技术排障见 [TROUBLESHOOTING_HA_MQTT.md](./TROUBLESHOOTING_HA_MQTT.md)（给会看日志的人）。
