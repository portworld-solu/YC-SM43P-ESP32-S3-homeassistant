#pragma once

/**
 * @file app_system_profile.h
 * @brief 产品 / 系统信息配置表（开发者编辑此文件即可，无需改 UI 代码）
 *
 * 屏上只显示：产品字段、功能 On/Off、设备/固件、HA 连接快照。
 * FEATURE note / CONFIG 整表仅供开发者在本文件内分析优化，不再刷到屏上（避免重复与跑马灯）。
 * 改完后重新编译烧录即可。
 *
 * 增设同类设置页 / 路由接线步骤：docs/HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md
 */

#ifdef __cplusplus
extern "C" {
#endif

/* =============================================================================
 * 1) 产品与硬件标注（屏上「产品」分区）
 * ============================================================================= */
#ifndef APP_SYS_PRODUCT_NAME
#define APP_SYS_PRODUCT_NAME "YC-SM43P HA Panel"
#endif
#ifndef APP_SYS_PRODUCT_SKU
#define APP_SYS_PRODUCT_SKU "SM43P-HA"
#endif
#ifndef APP_SYS_BOARD_NAME
#define APP_SYS_BOARD_NAME "395HSD · ESP32-S3 · 480x480"
#endif
#ifndef APP_SYS_DISPLAY
#define APP_SYS_DISPLAY "ST7701 RGB + GT911"
#endif
#ifndef APP_SYS_ETH
#define APP_SYS_ETH "CH390 SPI-ETH (optional)"
#endif
#ifndef APP_SYS_RELEASE_NOTE_ZH
#define APP_SYS_RELEASE_NOTE_ZH "HA MQTT 默认开 · Broker 用 mDNS/NVS，勿写死客户 IP"
#endif
#ifndef APP_SYS_RELEASE_NOTE_EN
#define APP_SYS_RELEASE_NOTE_EN "HA MQTT on · broker via mDNS/NVS, no fixed customer IP"
#endif

/* =============================================================================
 * 2) 功能支持表 — 改 supported / note 即可在系统页标注能力
 *    supported: 1=本 SKU 宣称支持, 0=本 SKU 不支持（与 Kconfig 可不一致，用于产品说明）
 *    实际「是否编进固件」仍以 app_features.h / 硬件探测为准，屏上会并排显示。
 * ============================================================================= */
typedef struct {
    const char *id;       /**< 短名，如 "HA MQTT" */
    int supported;        /**< 产品宣称 */
    const char *note_zh;  /**< 中文说明 / 优化备注 */
    const char *note_en;
} app_sys_feature_row_t;

#ifndef APP_SYS_FEATURE_TABLE
#define APP_SYS_FEATURE_TABLE                                                     \
    { "HA MQTT", 1, "Discovery + 同局域网 mDNS/NVS", "Discovery + LAN mDNS/NVS" }, \
    { "Bemfa MQTT", 0, "本产品关闭，用 HA", "Off — use HA" },                      \
    { "Wi-Fi STA", 1, "与 HA 同网段", "Same LAN as HA" },                          \
    { "Ethernet CH390", 1, "可选；SPI-ETH 注意 Discovery 节流", "Optional; pace Discovery" }, \
    { "BLE", 0, "未编入 ha_panel", "Not in ha_panel build" },                      \
    { "BLE Mesh", 0, "未编入 ha_panel", "Not in ha_panel build" },                 \
    { "RS485/Modbus", 1, "点表默认写总线；无从站时静默失败不弹窗", "Map writes bus; silent if no slave" }, \
    { "Climate AHT20", 1, "有模块则校准页可用", "Cal page if module present" },    \
    { "Engineer edit", 0, "量产建议关 CONFIG_HUB_UI_ENGINEER_EDIT", "Keep off for production" }
#endif

/* =============================================================================
 * 3) 配置入口表 — 仅本文件 / 文档查阅，不渲染到系统页
 *    priority: 0=P0 必配, 1=P1, 2=P2
 * ============================================================================= */
typedef struct {
    const char *key;       /**< 配置项 */
    const char *where;     /**< 修改位置：.h / defaults / NVS / 屏上 */
    int priority;          /**< 0/1/2 */
    const char *note_zh;
    const char *note_en;
} app_sys_config_row_t;

#ifndef APP_SYS_CONFIG_TABLE
#define APP_SYS_CONFIG_TABLE                                                                      \
    { "HA URI", "config/sdkconfig.ha_panel.defaults 或 网络页/NVS", 0,                             \
      "默认 homeassistant.local:1883，勿写死 192.168.x", "Prefer .local; no fixed IP" },         \
    { "MQTT user/pass", "网络页 NVS（defaults 留空）", 0,                                          \
      "Mosquitto 账号，≠ HA 网页登录", "Mosquitto creds ≠ HA web login" },                        \
    { "device_id", "CONFIG_APP_HA_MQTT_DEVICE_ID", 0,                                              \
      "默认 sm43p-ha；多机再开 MAC_SUFFIX", "Stable id; MAC suffix for multi-panel" },           \
    { "UI theme", "main/app_ui_theme_select.h", 1,                                                 \
      "改 APP_UI_THEME_ID 后重编译", "Change APP_UI_THEME_ID + rebuild" },                        \
    { "Feature flags", "config/sdkconfig.ha_panel.defaults + app_features.h", 0,                   \
      "HA_MQTT/BLE/MESH 开关", "HA_MQTT / BLE / MESH switches" },                                 \
    { "Product labels", "main/app/app_system_profile.h", 1,                                        \
      "本文件：品名/功能注/配置表", "This file: SKU / feature notes / config map" },               \
    { "Modbus map", "main/app/app_modbus_map_config.h", 1,                                         \
      "点表与从站", "Point map / slave" },                                                        \
    { "Engineer edit", "sdkconfig CONFIG_HUB_UI_ENGINEER_EDIT", 2,                                 \
      "量产关", "Off for production" }
#endif

#ifdef __cplusplus
}
#endif
