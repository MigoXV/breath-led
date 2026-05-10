# LP-MSPM0G3507 呼吸灯

这个 NoRTOS DriverLib 示例使用软件 PWM 让 LP-MSPM0G3507 板载红色 LED 实现呼吸灯效果。
LED 配置在 PB26；安装跳线 J6 后，PB26 会连接到 LED2 Red。

本仓库的 `tools/` 目录包含 Arm GNU Toolchain、MSPM0 SDK 和 SysConfig。
在仓库根目录直接运行：

```sh
make -C gcc
```

Release 固件输出文件会生成为 `gcc/build/release/breath_led.out`。

如需生成便于调试的固件，添加 `DEBUG=1`：

```sh
make -C gcc DEBUG=1
```

Debug 固件输出文件会生成为 `gcc/build/debug/breath_led.out`，编译选项为 `-O0 -g3`。
因为输出文件扩展名是 `.out`，使用 pyOCD 单独下载时需要显式指定 ELF 格式：

```sh
pyocd load --format elf -t mspm0g3507 gcc/build/debug/breath_led.out
```

默认构建路径已经指向 `tools/` 下的本地工具。如果要改用其他安装位置，
可以覆盖 `MSPM0_SDK_INSTALL_DIR`、`GCC_ARMCOMPILER` 和 `SYSCONFIG_TOOL`。

## VS Code 调试

安装 VS Code C/C++ 扩展和 pyOCD 后，打开 Run and Debug，选择
`Debug MSPM0G3507 (pyOCD + GDB)`。该配置会先运行 `Build Debug` 任务，
再启动 `pyocd gdbserver`，通过板载 XDS110 连接目标，下载固件并停在 `main`。

如果调试失败后 pyOCD 或 GDB 占用资源，可运行 VS Code 任务 `Stop pyOCD/GDB`。
