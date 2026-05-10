# LP-MSPM0G3507 Breath LED

This NoRTOS DriverLib example fades the LP-MSPM0G3507 onboard red LED with software PWM.
The LED is configured on PB26, which connects to LED2 Red when jumper J6 is installed.

Build from this repository root with the M0 GCC Docker image:

```sh
docker run --rm --user "$(id -u):$(id -g)" \
    -v "$PWD":/work \
    -w /work \
    mspm0-sdk-gcc:2.10 \
    make -C gcc MSPM0_SDK_INSTALL_DIR=/opt/mspm0-sdk
```

The firmware output is generated as `gcc/breath_led.out`.

For a local toolchain, set `MSPM0_SDK_INSTALL_DIR`, `GCC_ARMCOMPILER`, and
`SYSCONFIG_TOOL` before running `make -C gcc`.
