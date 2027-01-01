# Zephyr-проект для STM32G474RET6 (Nucleo-G474RE, MB1367D)

Проект: моргание светодиодом LD2 (PA5), кнопка USER (PC13) зажигает LED,
printk выводится в UART2 (PA2/PA3) — тот же порт, что и VCP у ST-Link.

## Структура

```
zephyr-g474/
├── west.yml                      # манифест: Zephyr v4.1.0
└── app/
    ├── CMakeLists.txt
    ├── prj.conf                  # GPIO, UART-консоль
    ├── src/main.c
    └── boards/nucleo_g474re.overlay  # пример вывода ШИМ (закомментирован)
```

## Сборка на Debian / Ubuntu / Raspberry Pi OS

### 1. Зависимости

```sh
sudo apt update
sudo apt install -y git cmake ninja-build gperf ccache dfu-util dtc wget \
    xz-utils file make gcc g++ python3-pip python3-venv python3-dev \
    libmagic1 libusb-1.0-0 openocd

pip3 install --break-system-packages west
```

### 2. Клонирование и загрузка Zephyr (~1.5 ГБ)

```sh
cd zephyr-g474
west update          # скачает Zephyr и модули по west.yml
west zephyr-export   # экспортировать пакеты CMake
pip3 install --break-system-packages -r zephyr/scripts/requirements.txt
```

### 3. Zephyr SDK (компилятор arm-zephyr-eabi)

```sh
# x86_64:
wget https://github.com/zephyrproject-rtos/sdk-ng/releases/download/v0.16.8/zephyr-sdk-0.16.8_linux-x86_64.tar.xz
# Raspberry Pi (aarch64) вместо этого:
# wget https://github.com/zephyrproject-rtos/sdk-ng/releases/download/v0.16.8/zephyr-sdk-0.16.8_linux-aarch64.tar.xz

tar xf zephyr-sdk-0.16.8_linux-*.tar.xz -C ~
~/zephyr-sdk-0.16.8/setup.sh -t arm-zephyr-eabi -h
```

### 4. Сборка

```sh
cd zephyr-g474
west build -b nucleo_g474re/stm32g474ret6 app
# результат: build/zephyr/zephyr.bin
```

### 5. Прошивка и отладка

Nucleo подключается по USB — на плате уже есть ST-Link.

```sh
west flash                 # прошивка через openocd/ST-Link
west debug                 # gdb + openocd
```

Лог `printk` читать из `/dev/ttyACM0`:

```sh
sudo apt install -y minicom
minicom -D /dev/ttyACM0 -b 115200
```

## Полезное

- Список готовых примеров: `zephyr/samples/` (в т.ч. `basic/blinky`, `subsys/shell`, `drivers/adc`).
- Конфигурация пинов/тактирования — через devicetree overlay (`app/boards/*.overlay`)
  и Kconfig (`prj.conf`); смотреть итог: `build/zephyr/zephyr.dts`.
- Пины платы и их функции: `zephyr/boards/st/nucleo_g474re/nucleo_g474re.dts`.
