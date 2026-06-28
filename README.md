# RP2040 84 阵列键盘固件：OLED 动画版

本工程基于上一版 `OLED 顺时针旋转 90°` 固件继续修改，键盘矩阵扫描、USB HID 键位映射、RGB LED 上电点亮逻辑保持不变。

## 新增 OLED 显示逻辑

OLED 仍按纵向安装处理：物理屏幕为 SSD1306 `128×32`，固件在逻辑 `32×128` 画布上绘制，再顺时针旋转 90° 输出到 SSD1306。

显示优先级如下：

```text
tell_me 模式 > Caps Lock 状态 > Fn Lock 状态 > 正常状态
```

具体行为：

1. 上电后自动播放 `start.gif`。
2. `start.gif` 播放完毕后，OLED 定格在 `start.gif` 最后一帧，作为正常状态显示内容。
3. 主机 Caps Lock 处于打开状态时，OLED 显示 `caps_lock.png`。
4. 按下 `key_fn` 会切换固件内部 Fn Lock 状态；Fn Lock 打开时循环播放 `fn_lock.gif`，再次按下 `key_fn` 关闭 Fn Lock。
5. 按下 `key_func5` 会切换 tell_me 模式；tell_me 模式打开时循环播放 `tell_me.gif`，再次按下 `key_func5` 退出，并返回当前正常显示状态。

## OLED 素材

原始素材已保留在：

```text
assets/start.gif
assets/fn_lock.gif
assets/tell_me.gif
assets/caps_lock.png
```

转换后的固件位图数组在：

```text
src/oled/oled_assets.c
src/oled/oled_assets.h
```

位图格式为：

```text
32×128 逻辑 OLED 位图
SSD1306 page order
每帧 512 字节
bit0 对应每 8 像素 page 的最上方像素
```

## 重要键位逻辑

- `key_func1 -> Delete`
- `key_func2`、`key_func3`、`key_func4`、`key_func6`、`key_func7` 仍保持空置
- `key_func5` 不输出 HID 键码，仅作为 OLED tell_me 模式开关
- `key_fn` 不输出 HID 键码，作为内部 Fn Lock 开关
- 其它按键保持原来的 HID 映射

## 编译

```powershell
cmake -S . -B build -DPICO_SDK_PATH=D:/Pico/pico-sdk -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build -j
```

输出文件：

```text
build/rp2040_84_keyboard.uf2
```

## 主要文件

```text
src/main.c                  固件初始化与主循环调度
src/board_config.h          GPIO、矩阵、LED、OLED 和时序配置
src/keyboard/               矩阵扫描、键位映射、按键事件
src/usb/                    TinyUSB HID 报告、描述符、Caps Lock LED 状态读取
src/led/                    RGB LED PIO 驱动和上电彩色显示
src/oled/                   SSD1306 驱动、动画播放、显示优先级和素材帧
src/app/                    Fn Lock、tell_me、Caps Lock/OLED 模式状态
```
