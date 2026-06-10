# 月薪猫 OLED 动画 - STM32F103C8T6

这是一个基于 STM32F103C8T6 和 SSD1306 I2C OLED 屏幕的月薪猫动画工程。

当前版本为 GitHub 原版 28 帧月薪猫点阵数据，OLED 上原地跳舞播放，播放间隔为 `60ms/帧`。

## 硬件连接

OLED 屏幕接口一般为 `GND VCC SCL SDA`。

| OLED | STM32F103C8T6 |
| --- | --- |
| GND | GND |
| VCC | 3.3V |
| SCL | PB6 / B6 |
| SDA | PB7 / B7 |

建议 OLED 接 3.3V。

## 当前功能

- SSD1306 128x64 I2C OLED 显示。
- I2C1 使用 PB6/PB7。
- 显示月薪猫 28 帧动画。
- 动画数据为 SSD1306 page 格式。
- 工程已清理为 OLED-only 版本，已移除 LED、DWT、USART 等无关用户代码。

## 工程结构

```text
Doc/                         文档
Libraries/                   STM32 HAL / CMSIS 库
Project/Fire_F103.uvprojx    Keil MDK 工程文件
User/main.c                  主程序入口
User/i2c/                    I2C1 初始化
User/oled/                   SSD1306 OLED 驱动
User/salary_cat_frames.h     当前启用的月薪猫 28 帧点阵数据
```

## 编译与下载

1. 使用 Keil MDK 打开：

   ```text
   Project/Fire_F103.uvprojx
   ```

2. 选择 target：

   ```text
   OLED_IIC_INIT
   ```

3. 编译工程。

4. 将程序下载到 STM32F103C8T6 开发板。

5. OLED 按 PB6/PB7 接好后，上电即可显示月薪猫动画。

## 当前构建结果

本地使用 Keil MDK-ARM Plus 构建通过：

```text
Program Size: Code=5964 RO-data=28984 RW-data=16 ZI-data=1112
0 Error(s), 0 Warning(s)
```

## 调整播放速度

播放速度在 `User/main.c` 中设置：

```c
#define CAT_ANIMATION_DELAY_MS  60U
```

数值越小，跳舞越快；数值越大，跳舞越慢。

例如：

```c
#define CAT_ANIMATION_DELAY_MS  40U
```

会比当前更快。

## 动画数据说明

当前启用文件：

```text
User/salary_cat_frames.h
```

参数：

- 28 帧
- 每帧 1024 字节
- 分辨率 128x64
- SSD1306 page 格式

工程中还保留了几个动画数据备份文件，例如移动版本和紧凑版本，方便后续切换或继续改动。

## 说明

`.gitignore` 已忽略 Keil 编译输出、临时预览文件和本机用户配置文件。源码、Keil 工程文件和月薪猫点阵数据会被提交。
