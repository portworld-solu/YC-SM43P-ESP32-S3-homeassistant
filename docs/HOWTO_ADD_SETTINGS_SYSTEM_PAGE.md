# 参照：如何在设置里增加「系统」类页面

本文记录 **Settings → 系统信息** 的完整落地过程与文件职责，供后续再加设置子页 / 诊断页 / 产品标注时对照，避免漏路由、主题未接线、屏上重复刷配置表等问题。

相关只读表：[SYSTEM_CONFIG_TABLE.md](./SYSTEM_CONFIG_TABLE.md)  
产品标注源文件：[main/app/app_system_profile.h](../main/app/app_system_profile.h)

---

## 1. 目标与设计原则

| 原则 | 做法 |
|------|------|
| 入口在设置**最后** | `hub_build_settings` 末尾加分区 + `mk_nav_row` → 新 route |
| 文案/能力表可配置 | 独立 `.h`（如 `app_system_profile.h`），少改 UI C 文件 |
| 屏上只显示必要信息 | 产品 + 设备/固件 + 功能 On/Off + 关键运行态；**长配置对照表留在 .h** |
| 禁止跑马灯刷屏 | 标签用 `LV_LABEL_LONG_WRAP` / `CLIP`，勿用 `SCROLL_CIRCULAR` 堆长路径 |
| 勿与现有页重复导航 | 系统页**不要**再挂「网络 / 总线 / 校准」快捷三栏（设置里已有） |
| 全主题接线 | 每个 `ui/themes/*/boot.c` 的 `hub_theme_build` 都要 `case` 新 route |

---

## 2. 必改文件清单（ checklist ）

按顺序改；漏一项常见表现：链接失败、进设置无入口、点进去回首页。

| # | 文件 | 改什么 |
|---|------|--------|
| 1 | `main/hub_ui/core/hub_ui.h` | `hub_route_t` 增加枚举，**插在 `HUB_ROUTE_COUNT` 之前** |
| 2 | `main/hub_ui/pages/hub_pages_life.h` | 声明 `void hub_build_xxx(lv_obj_t *parent);` |
| 3 | `main/hub_ui/pages/hub_pages_life.c` | 实现 `hub_build_xxx`；在 `hub_build_settings` **末尾**加导航行 |
| 4 | `ui/themes/{slate,sand,ink,forest,dusk,ocean,zen,pulse,bloom,metro}/boot.c` | `case HUB_ROUTE_XXX: hub_build_xxx(parent); break;` |
| 5 | （可选）`main/app/app_system_profile.h` | 产品名 / 功能表 / 配置入口表（开发者编辑） |
| 6 | （可选）`main/CMakeLists.txt` | 若用新 IDF 组件（如 `esp_app_format`、`spi_flash`）加入 `MAIN_REQUIRES` |
| 7 | `docs/` + `README.md` | 链到说明，方便 L1/L2 查找 |

**本工程「系统」页对应符号：**

- Route：`HUB_ROUTE_SYSTEM`
- Builder：`hub_build_system`
- 配置头：`app_system_profile.h`

---

## 3. 分步说明（系统页实装）

### 3.1 增加路由

```c
/* hub_ui.h — 必须在 COUNT 前 */
HUB_ROUTE_STANDBY,
HUB_ROUTE_SYSTEM,   /* device / firmware / features */
HUB_ROUTE_COUNT
```

注意：改枚举数值会影响历史调试假设；新路由放在 `COUNT` 前即可，不必插在中间。

### 3.2 声明与实现页面

- 头文件：`hub_pages_life.h` 增加 `hub_build_system`。
- 实现：放在 `hub_pages_life.c`（与 `hub_build_settings` 同文件），结构建议：

```text
hub_build_system()
  ├─ 产品（读 APP_SYS_PRODUCT_*）
  ├─ 设备 / 固件（运行态：芯片、MAC、IP、版本、编译时间）
  ├─ 支持功能（遍历 APP_SYS_FEATURE_TABLE → 只显示 On/Off/未编入）
  └─ HA 连接快照（若 APP_FEATURE_HA_MQTT）
```

**不要**在页面底部再渲染 `APP_SYS_CONFIG_TABLE`（路径长、与网络页重复、易触发横向滚动）。

**坑（已踩过）：**

- 用大段 `StrReplace` 插入新函数时，勿覆盖掉原有 `hub_build_sensor_cal` → 链接报 `undefined reference to hub_build_sensor_cal`。
- `esp_flash.h` 在 IDF 5.5 由组件 **`spi_flash`** 提供，`MAIN_REQUIRES` 写 `spi_flash` 不是 `esp_flash`。
- `esp_app_get_description()` 需要 **`esp_app_format`**。

### 3.3 设置列表入口（放最后）

在 `hub_build_settings()` 里，安防等家居项之后：

```c
lbl(body, hub_tr("系统", "System"), p->t3, hub_font());
mk_nav_row(body, HUB_ICO_INFO, hub_tr("系统信息", "System info"),
           sub /* 可用固件 version 作副标题 */, HUB_ROUTE_SYSTEM);
```

图标用已有 `HUB_ICO_INFO`，无需改 `hub_icons`。

### 3.4 全主题 boot 接线

10 个主题的 `boot.c` 均需同一行，例如：

```c
case HUB_ROUTE_SYSTEM: hub_build_system(parent); break;
```

只改当前主题会出现「换主题后系统页进不去 / 回首页」的假 bug。

### 3.5 开发者配置头 `app_system_profile.h`

| 宏 / 表 | 屏上 | 用途 |
|---------|------|------|
| `APP_SYS_PRODUCT_NAME` 等 | ✓ | 品名、SKU、板型、备注 |
| `APP_SYS_FEATURE_TABLE` | 仅状态 | `supported` + `note_*`（note 供分析，不拼到屏上） |
| `APP_SYS_CONFIG_TABLE` | ✗ | P0–P2 与「改哪里」，只给人读 |

改产品文案 / 功能宣称：**只改此 .h → build flash**，一般不必动 `hub_pages_life.c`。

功能「是否编进固件」仍以 `app_features.h` + Kconfig 为准；页面用 `sys_feature_built_in()` 对照，避免「宣称支持但未编译」误导。

---

## 4. 数据流（便于联调）

```text
设置列表 mk_nav_row(HUB_ROUTE_SYSTEM)
        │
        ▼
hub_ui_go → hub_theme_build(route)  [各主题 boot.c]
        │
        ▼
hub_build_system()
        ├─ app_system_profile.h     （静态产品 / 功能表）
        ├─ esp_app_desc / chip / MAC / IP
        └─ wifi_ha_mqtt_*（可选）   （运行快照）
```

---

## 5. 复用模板：再加一个设置子页（例：诊断 / 关于）

1. `hub_ui.h` → `HUB_ROUTE_DIAG`
2. `hub_pages_life.h/.c` → `hub_build_diag`；settings 末尾（或系统旁）加 `mk_nav_row`
3. **全部** `ui/themes/*/boot.c` 加 `case`
4. 若需可配置字符串 → 新建 `main/app/app_xxx_profile.h`，不要把长路径写进 label
5. `MAIN_REQUIRES` 按需补组件
6. 文档：在 `docs/` 加一页 + README 表一行

**UI 行样式参照：** `sys_kv_row`（键值、换行、无跑马灯）或现有 `mk_nav_row` / `mk_setting_row`。

---

## 6. 分析优化备忘（后续可做）

| 优先级 | 项 | 说明 |
|--------|----|------|
| P1 | 系统页「复制诊断」到串口一行 | 售后口述少 |
| P1 | FEATURE 表与 Kconfig 自动生成对照报告 | CI 检查「宣称有/未编入」 |
| P2 | 主题 boot 用 X-macro / 共享 `hub_theme_routes.inc` | 减少 10 份 boot 复制 |
| P2 | `app_system_profile.h` 增加 `APP_SYS_BUILD_CHANNEL` | factory / eng 标注 |
| 已做 | 配置表不渲染到屏 | 去重、去滚动 |
| 已做 | 总线无从站不 Toast | 见 `app_bus_bridge.c` soft-fail（与系统页无关但同属面板体验） |

---

## 7. 验收清单

- [ ] 设置列表**最底部**有「系统 / System」
- [ ] 进入后可见品名、SKU、MAC、版本、功能 On/Off
- [ ] HA 已连时有 URI / device_id；未连显示离线类状态
- [ ] **没有**底部「网络 / 总线 / 校准」重复入口
- [ ] 长文本不横向滚动
- [ ] `idf.py build` 无 `undefined reference to hub_build_*`
- [ ] 切换 UI 主题后系统页仍可进入

---

## 8. 相关路径速查

```text
main/hub_ui/core/hub_ui.h                 # route 枚举
main/hub_ui/pages/hub_pages_life.h/.c     # settings + system 实现
main/app/app_system_profile.h             # 产品/功能/配置表（开发者主入口）
main/app/app_features.h                   # Kconfig → 宏
main/CMakeLists.txt                       # MAIN_REQUIRES / hub_ui 源文件列表
ui/themes/*/boot.c                        # 路由分发（10 主题）
docs/SYSTEM_CONFIG_TABLE.md               # 配置表摘要
docs/HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md    # 本文
```
