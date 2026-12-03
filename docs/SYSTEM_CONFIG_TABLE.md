# 系统信息与配置表

屏上：**设置 → 系统信息**（列表最后一项）— 只显示产品 / 设备固件 / 功能 On·Off / HA 连接。

**落地过程 / 仿写设置子页：** [HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md](./HOWTO_ADD_SETTINGS_SYSTEM_PAGE.md)  
**开发者编辑入口：** [`main/app/app_system_profile.h`](../main/app/app_system_profile.h)

| `.h` 分区 | 屏上？ | 用途 |
|-----------|--------|------|
| `APP_SYS_PRODUCT_*` | 是 | 品名 / SKU / 板型 / 备注 |
| `APP_SYS_FEATURE_TABLE` | 仅 On/Off | `note_*` 留在 .h 作优化备注 |
| `APP_SYS_CONFIG_TABLE` | **否** | 改哪里 / P0–P2，避免与网络页重复刷屏 |

运行态（MAC、IP、版本、Broker）由固件探测，不写死在 .h。
