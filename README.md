# Grok Bot 单向发送

这是 FoloToy AI Passport 上的应用分支。启动后默认对已配置的那一个 Bot 说话。回复不在设备上显示，需要到 Grok Bot 电脑端查看。

本轮只使用官方文档中的 routine webhook：`POST`，请求头为 `Authorization: Bearer <key>`。webhook 只会唤醒一次运行，不会返回 Bot 回复。固件不内置密钥。Wi-Fi、Bot 名称、webhook 地址和密钥都在运行时写入 NVS，并提供清除入口。只填写 Bot 名称不能发送。

## 操作

- 启动后进入对话页，默认目标是已保存的 Bot 名称
- 按住确认键说话，松开结束
- 长按上键进入配置页
- 配置页确认键打开热点 `Passport-Setup`，用手机访问 `http://192.168.4.1` 填写 Wi-Fi、Bot 名称、webhook 地址和密钥
- 配置页下键清除已保存配置

## 本机语音识别缺口

ESP32-C3 没有 PSRAM。Espressif ESP-SR 的听写模型 MultiNet 只支持 ESP32-S3、ESP32-P4 和 ESP32-S31，不支持 ESP32-C3。本机可以采集麦克风，但不能把语音转成文字。webhook 需要文本正文，因此松开按键后不会伪造识别结果，也不会发送空内容。屏幕会显示无法识别、未发送。

## 构建

需要 ESP-IDF 5.5.3。完整门禁：

```bash
./tools/validate.sh
```

交付物是可从 `0x0` 烧录的合并镜像 `build/FoloToy-AI-Passport-full.bin`。烧录需要另行确认，本分支不会自动烧录设备。
