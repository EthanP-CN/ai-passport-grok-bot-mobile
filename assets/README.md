<p align="right">
  <a href="README.zh_CN.md">简体中文</a> · <strong>English</strong>
</p>

# Assets

This directory stores reusable fonts, images, music, sound effects, and battery profiles, organized by asset type.

Keep each asset in the matching subdirectory and document its destination, naming, integration method, and source/license. Do not mix binary assets with Markdown documentation.

## Fonts

Store reusable font files and generated font sources in `fonts/`.

- Use descriptive names that include the family, weight, size, and format when relevant.
- Document the source, license, character range, conversion command, and expected destination.
- Check Flash and internal-RAM impact before adding a font; the ESP32-C3 has no PSRAM.
- Do not commit fonts whose license does not permit redistribution.

### Application fonts for the Grok Bot remote-chat shell

| File | Size | Use |
| --- | --- | --- |
| [`fonts/app_font_16.c`](fonts/app_font_16.c) | 16 px, 4 bpp, uncompressed LVGL | Body text, hints, battery, bot names that stay inside the subset |
| [`fonts/app_font_20.c`](fonts/app_font_20.c) | 20 px, 4 bpp, uncompressed LVGL | Screen titles |

- Source: Noto Sans SC variable TTF from `google/fonts` (`ofl/notosanssc/NotoSansSC[wght].ttf`), SIL Open Font License 1.1. The TTF itself is not committed.
- Converter: `lv_font_conv` 1.5.3.
- Coverage: printable ASCII plus the fixed Chinese UI strings used by this application. Bot names outside this subset use a dedicated unsupported-name label.
- Commands:

The `--symbols` inventory is the fixed UI character set:
`0x4E0A,0x4E0B,0x4EBA,0x4F4F,0x4FDD,0x5148,0x5165,0x5199,0x522B,0x53D1,0x540D,0x542C,0x542F,0x548C,0x5668,0x56DE,0x5728,0x5730,0x5740,0x586B,0x590D,0x5931,0x5B58,0x5BC6,0x5BF9,0x5C1A,0x5DF2,0x5F00,0x624B,0x6253,0x6309,0x63A5,0x65E0,0x663E,0x6682,0x672A,0x672C,0x673A,0x67E5,0x6B63,0x6CD5,0x6E05,0x70B9,0x70ED,0x7535,0x770B,0x786E,0x793A,0x79F0,0x7F51,0x7F6E,0x8054,0x8111,0x8BA4,0x8BC6,0x8BDD,0x8BED,0x8BF4,0x8BF7,0x8D25,0x8FD4,0x8FDB,0x8FDE,0x9001,0x914D,0x94A5,0x952E,0x957F,0x9664,0x97F3`.

```bash
npx --yes lv_font_conv@1.5.3 --font /path/to/NotoSansSC.ttf --range 0x20-0x7E,0x4E0A,0x4E0B,0x4EBA,0x4F4F,0x4FDD,0x5148,0x5165,0x5199,0x522B,0x53D1,0x540D,0x542C,0x542F,0x548C,0x5668,0x56DE,0x5728,0x5730,0x5740,0x586B,0x590D,0x5931,0x5B58,0x5BC6,0x5BF9,0x5C1A,0x5DF2,0x5F00,0x624B,0x6253,0x6309,0x63A5,0x65E0,0x663E,0x6682,0x672A,0x672C,0x673A,0x67E5,0x6B63,0x6CD5,0x6E05,0x70B9,0x70ED,0x7535,0x770B,0x786E,0x793A,0x79F0,0x7F51,0x7F6E,0x8054,0x8111,0x8BA4,0x8BC6,0x8BDD,0x8BED,0x8BF4,0x8BF7,0x8D25,0x8FD4,0x8FDB,0x8FDE,0x9001,0x914D,0x94A5,0x952E,0x957F,0x9664,0x97F3 --size 16 --bpp 4 --format lvgl --no-compress --lv-font-name app_font_16 --lv-include lvgl.h --output assets/fonts/app_font_16.c
npx --yes lv_font_conv@1.5.3 --font /path/to/NotoSansSC.ttf --range 0x20-0x7E,0x4E0A,0x4E0B,0x4EBA,0x4F4F,0x4FDD,0x5148,0x5165,0x5199,0x522B,0x53D1,0x540D,0x542C,0x542F,0x548C,0x5668,0x56DE,0x5728,0x5730,0x5740,0x586B,0x590D,0x5931,0x5B58,0x5BC6,0x5BF9,0x5C1A,0x5DF2,0x5F00,0x624B,0x6253,0x6309,0x63A5,0x65E0,0x663E,0x6682,0x672A,0x672C,0x673A,0x67E5,0x6B63,0x6CD5,0x6E05,0x70B9,0x70ED,0x7535,0x770B,0x786E,0x793A,0x79F0,0x7F51,0x7F6E,0x8054,0x8111,0x8BA4,0x8BC6,0x8BDD,0x8BED,0x8BF4,0x8BF7,0x8D25,0x8FD4,0x8FDB,0x8FDE,0x9001,0x914D,0x94A5,0x952E,0x957F,0x9664,0x97F3 --size 20 --bpp 4 --format lvgl --no-compress --lv-font-name app_font_20 --lv-include lvgl.h --output assets/fonts/app_font_20.c
```

## Images

Store reusable source images and generated display assets in `images/`.

| File | Dimensions and format | Use and source |
| --- | --- | --- |
| [`images/home.jpg`](images/home.jpg) | 3840 × 2160, JPEG | Product hero image embedded in both project README files to foreground AI Passport and its open, maker-oriented identity. |
| [`images/readme-hardware-specs.png`](images/readme-hardware-specs.png) | 2172 × 724, PNG RGBA | Optional technical infographic retained as a reference asset; it is no longer used as the homepage hero. Generated for this repository with the built-in image generation tool on 2026-09-17; the six labels and values were checked against the documented hardware contract. |
| [`images/logo-wordmark.png`](images/logo-wordmark.png) | 1648 × 336, PNG RGBA | Transparent black wordmark extracted from the repository's original `images/logo.png`; embedded in both project README files for light backgrounds. |
| [`images/logo-wordmark-dark.png`](images/logo-wordmark-dark.png) | 1648 × 336, PNG RGBA | White version of the extracted wordmark, used by the README `<picture>` element when GitHub is in dark mode. |

- Use descriptive names and document dimensions, pixel format, conversion steps, and destination.
- Prefer formats suitable for the 240 × 320 RGB565 display and account for Flash and internal RAM.
- Preserve editable sources where licensing permits, and record the source and license.
- Never commit device QR secrets, credentials, or personal data in images.

## Music and sound effects

Store reusable music and sound-effect sources in `music/`.

- Document the source, license, sample rate, bit depth, channels, conversion command, and destination.
- Prefer 16 kHz, 16-bit mono PCM when it matches the current BSP audio path.
- Check Flash and internal-RAM cost before embedding audio; stream or chunk long recordings.
- Do not commit media without redistribution permission.

## Battery profiles

[`battery/wanli-500mah-profile2-xil40x-20261020.txt`](battery/wanli-500mah-profile2-xil40x-20261020.txt)
contains the supplied CW2017 profile for the Wanli New Energy 500 mAh cell
(profile2, XIL40X, 2026-10-20). It is an unchanged copy of the project-supplied
file, retained at the maintainer's request for this firmware update. Its
original filename is recorded in the paired Chinese document. No separate
license was included in the supplied file.

The format is 80 lines of two hexadecimal digits, one byte per line in register
order. The BSP embeds those bytes in `components/bsp/src/bsp_battery.c`; the
host gate checks the source file and initializer for an exact match. Text-file
SHA-256: `7ea96eba4634f4495a37c25ffacd54c1deaa0693b162c892d671a2ba68460919`.
Decoded 80-byte SHA-256:
`fa7365671093ef449c5bdcfb4adb279e3d275f888109f50b6b2f21e9b96220d5`.
This is a fuel-gauge profile, not a charging configuration or a generic profile
for every 500 mAh cell; see the [hardware guide](../docs/hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.md#9-cw2017-fuel-gauge).
