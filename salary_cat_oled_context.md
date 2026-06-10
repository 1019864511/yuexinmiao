# 月薪猫 OLED 项目上下文

更新时间：2026-06-10

## 当前目标

在 STM32F103C8T6 开发板外接 SSD1306 128x64 I2C OLED 屏幕上显示“月薪猫”动画。

当前工程默认版本：最开始那套 GitHub 原版 28 帧全屏月薪猫，原地跳舞，播放速度较快。

## 硬件接线

OLED 模块丝印一般为 `GND VCC SCL SDA`。

按野火小智 STM32F103C8T6 扩展板规格书和当前工程配置：

| OLED | STM32F103C8T6 |
| --- | --- |
| GND | GND |
| VCC | 3.3V |
| SCL | PB6 / B6 |
| SDA | PB7 / B7 |

建议接 3.3V，不建议接 5V。

## 当前关键文件

- `User/main.c`
  - 当前播放延时：`CAT_ANIMATION_DELAY_MS = 60U`。
  - 当前逻辑：全屏播放 28 帧，调用 `OLED_ShowBitmapPages(0, 0, ...)`。
  - 已移除 USART、DWT、LED 初始化，只保留 HAL、系统时钟、I2C1、OLED。

- `User/salary_cat_frames.h`
  - 当前启用的 GitHub 原版全屏动画数据。
  - 参数：28 帧，每帧 `128 * 8 = 1024` 字节，总数据 `28672` 字节。
  - SSD1306 page 格式，黑底亮猫。

- `User/oled/bsp_i2c_oled.c`
  - 已添加 `OLED_ShowBitmapPages()`，用于按 SSD1306 page 格式显示位图。
  - 已移除 `printf` 调试输出，不再依赖串口。

- `User/oled/bsp_i2c_oled.h`
  - 已声明 `OLED_ShowBitmapPages()`。

## 备份文件

- `User/salary_cat_frames_github_static.h`
  - GitHub 原版原地跳舞全屏帧备份。

- `User/salary_cat_frames_static_compact_backup.h`
  - 原地跳舞紧凑版备份，每帧 312 字节。
  - 如果以后授权环境又变成 32KB 限制，可以切回这个版本。

- `User/salary_cat_frames_moving_compact_backup.h`
  - 左到右移动紧凑版备份，每帧 312 字节。

- `User/salary_cat_frames_moving_full_backup.h`
  - 左到右移动全屏版备份，每帧 1024 字节。

## 本地预览文件

- 当前全屏原版快跳预览：
  - `tmp/oled_preview_static_full/salary_cat_full_static_60ms.gif`
  - `tmp/oled_preview_static_full/salary_cat_full_static_sheet.png`

- 原地紧凑版预览：
  - `tmp/oled_preview_static_compact/salary_cat_static_compact_60ms.gif`

- 左到右移动紧凑版预览：
  - `tmp/oled_preview_moving_lr/salary_cat_moving_compact_160ms.gif`

## 已做过的处理

1. 从 GitHub 仓库 `https://github.com/2749448973-web/-.git` 读取月薪猫工程。
2. 解压并读取其中的 `月薪猫/APP/gif/gif_data.h`。
3. 提取原始 28 帧 SSD1306 page 格式动画数据。
4. 转换成适配当前 OLED 的黑底亮猫格式。
5. 最初因日志显示 MDK-Lite，曾做过紧凑版以避开 32KB 限制。
6. 用户确认当前授权为 MDK-ARM Plus 后，已恢复 GitHub 原版 28 帧全屏数据。
7. 播放速度已改为 `60ms/帧`，比仓库原始 `570ms/帧` 快很多。
8. 2026-06-10 清理为 OLED-only 工程：删除 `User/led`、`User/dwt`、`User/usart`，从 Keil 工程移除 LED/DWT/USART/UART/USART HAL 源文件。
9. HAL I2C 源码内部需要 DMA 类型定义，因此保留 `HAL_DMA_MODULE_ENABLED` 和 `stm32f1xx_hal_dma.c`，但实际没有配置 DMA 通道。

## 当前 main.c 播放逻辑

```c
#define CAT_ANIMATION_DELAY_MS  60U

static void OLED_ShowSalaryCatFrame(uint8_t frame)
{
  uint8_t frame_index = frame % SALARY_CAT_FRAME_COUNT;

  OLED_ShowBitmapPages(0,
                       0,
                       SALARY_CAT_FRAMES[frame_index],
                       SALARY_CAT_WIDTH,
                       SALARY_CAT_PAGES);
}
```

主循环中：

```c
static uint8_t frame = 0;

while (1)
{
  OLED_ShowSalaryCatFrame(frame++);
  HAL_Delay(CAT_ANIMATION_DELAY_MS);
}
```

## 最新构建结果

2026-06-10 已用 Keil 命令行重新构建 target `OLED_IIC_INIT`。

构建日志显示：

```text
Toolchain:       MDK-ARM Plus  Version: 5.43.0.0
Program Size: Code=5964 RO-data=28984 RW-data=16 ZI-data=1112
".\Objects\Fire_F103.axf" - 0 Error(s), 0 Warning(s).
```

生成文件位于：

- `Project/Objects/Fire_F103.axf`
- `Project/Objects/Fire_F103.hex`
- `Project/Objects/Fire_F103.build_log.htm`

## 后续可调参数

- 想更快：把 `User/main.c` 里的 `CAT_ANIMATION_DELAY_MS` 改小，例如 `40U`。
- 想更慢：把它改大，例如 `80U`、`100U`。
- 想切回省空间紧凑版：使用 `User/salary_cat_frames_static_compact_backup.h` 替换当前 `User/salary_cat_frames.h`，并恢复对应的精灵绘制逻辑。
