# HA 浏览器「没效果」核对清单

面板日志若已有：

```text
connected to HA broker
discovery published hub=sm43p-ha…
availability → …/status = online
```

则 **固件侧 MQTT 已成功**。

## 深度原因：为何「连上了仍全部不可用 / 不能选」

| 原因 | 说明 |
|------|------|
| **availability_topic 误判** | 实体绑了 `…/status`；LWT / 时序会导致 HA 长期 Unavailable，情景 select 点不动。新默认：**Discovery 不再绑 availability**，灯/select 保持可用；链路用诊断实体 `SM43P Panel Online`。 |
| **device_id 带 MAC** | `sm43p-ha-f68550` 与旧仪表盘里的 `sm43p-ha` 不是同一套实体。新默认：**稳定 `sm43p-ha`**。请在 HA 删除 `…-f68550` 旧设备。 |
| 浏览器 / Broker IP | 必须与串口 `mqtt://IP:1883` 同一主机（见下）。 |

---

## 1. 浏览器地址必须 = 串口里的 Broker IP

串口示例：

```text
broker=mqtt://192.168.35.203:1883
```

浏览器只能打开：

```text
http://192.168.35.203/
```

（`ha core info` → `port: 80` 时不要加 `:8123`；若 port 是 8123 再加。）

| 错误做法 | 结果 |
|----------|------|
| 打开 `homeassistant.local` 实际解析到别的机器 | 看到的是另一套 HA，没有本面板实体 |
| 打开旧的 `.136` / `.169` | 旧 HA，实体灰或空 |
| 打开 `:1883` 当网页 | 不是 HTTP |

在 HA：**设置 → 系统 → 网络**，主机 IPv4 必须是 **192.168.35.203**。

---

## 2. MQTT 集成必须指向同一 Broker

**设置 → 设备与服务 → MQTT**：

- 集成已添加且已连接  
- **发现（Discovery）已启用**  
- Broker 为本机 Mosquitto（HA OS 加载项）或 `192.168.35.203:1883`  
- 用户名/密码与面板一致（见 `sdkconfig.ha_panel.defaults`）

---

## 3. 找对设备 ID

当前默认稳定 ID（`sdkconfig.ha_panel.defaults`）：

```text
sm43p-ha
```

实体名：

```text
SM43P Panel Online
```

若以前开过 MAC 后缀，请删掉 `sm43p-ha-xxxxxx` 旧设备，只留 `sm43p-ha`。

---

## 4. 用 MQTT 监听自证

**开发者工具 → MQTT → 监听**：

| 主题 | 期望 |
|------|------|
| `sm43p-ha/status` | `online` |
| `homeassistant/binary_sensor/sm43p-ha_panel_online/config` | 一段 JSON |

- 监听 **有** 数据，但设备页没有 → 刷新 / 重启 MQTT 集成 / 查 Discovery 是否开启  
- 监听 **完全没有** → 浏览器这台 HA 的 Broker ≠ 面板连接的 Broker IP

---

## 5. 换局域网 / 任意家庭网

1. 面板 **网络** 页连上与 HA 同一 Wi‑Fi（或网线）  
2. 默认 **自动发现**；失败则填浏览器能打开的 HA **IPv4** → **保存并连接**  
3. 状态行应显示 `HA: 已连接 · mqtt://x.x.x.x:1883`  
4. 换路由器后会随 GOT_IP 自动重解析；仍失败再填新 IP  

## 6. 仍无时

1. HA：重启 **Mosquitto** 加载项 → 重启面板  
2. 删光相关 MQTT 设备 → 面板再上电  
3. 确认没有第二台电脑/VM 也在发 `homeassistant.local`（mDNS 冲突）  
