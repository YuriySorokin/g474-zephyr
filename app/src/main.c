#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

/* LD2 на Nucleo-G474RE (PA5) и кнопка USER (PC13)
 * Оба уже описаны в dts платы nucleo_g474re через алиасы led0 / sw0.
 */
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
static const struct gpio_dt_spec btn = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);

int main(void)
{
	int ret;

	printk("Zephyr на STM32G474RET6 (Nucleo-G474RE, MB1367D)\n");

	if (!gpio_is_ready_dt(&led) || !gpio_is_ready_dt(&btn)) {
		printk("Ошибка: GPIO не готов\n");
		return 0;
	}

	ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
	if (ret < 0) {
		printk("Ошибка настройки LED: %d\n", ret);
		return 0;
	}

	ret = gpio_pin_configure_dt(&btn, GPIO_INPUT);
	if (ret < 0) {
		printk("Ошибка настройки кнопки: %d\n", ret);
		return 0;
	}

	/* LED горит, пока кнопка нажата; сам моргает раз в секунду */
	while (1) {
		if (gpio_pin_get_dt(&btn) > 0) {
			gpio_pin_set_dt(&led, 1);
		} else {
			gpio_pin_toggle_dt(&led);
		}
		k_msleep(500);
	}

	return 0;
}
