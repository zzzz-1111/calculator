# FTXUI Calculator

一个基于 C++17 和 FTXUI 的终端计算器，支持键盘与鼠标操作。

## 功能

- 基本运算：`+` `-` `*` `/`
- 小数输入与退格删除
- 清空（`C`）
- 正负号切换（`+/-`）
- 百分比（`%`）
- 等号计算（`=`）
- 鼠标点击按钮
- 键盘输入数字与运算符

## 构建环境

- CMake `3.20+`
- 支持 C++17 的编译器

## 编译方式（Windows / Linux / macOS）

```bash
cmake -S . -B build
cmake --build build --config Release
```

## 可执行文件位置

本项目已在 `CMakeLists.txt` 中固定输出目录：

- Release: `build/bin/RELEASE/calculator.exe`（Windows）
- 其他配置：`build/bin/<CONFIG>/`

## 运行

Windows:

```bash
.\build\bin\RELEASE\calculator.exe
```

## 操作说明

- 鼠标：点击按钮即可输入与计算
- 键盘数字：`0-9`
- 键盘运算符：`+ - * /`
- 小数点：`.`
- 计算：`Enter` 或 `=`
- 退格：`Backspace`
- 清空：`C`
- 退出：`Q` 或 `Esc`
