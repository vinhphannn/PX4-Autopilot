#include <px4_platform_common/px4_config.h>
#include <drivers/drv_neopixel.h>
#include "stm32_gpio.h"
#include "board_config.h"

int neopixel_init(neopixel::NeoLEDData *led_data, int number_of_packages)
{
	(void)led_data;
	(void)number_of_packages;
	stm32_configgpio(GPIO_RGB_S);
	neopixel_write_no_dma(0, 0, 0, BOARD_HAS_N_S_RGB_LED);
	return 0;
}

int neopixel_write(neopixel::NeoLEDData *led_data, int number_of_packages)
{
	if (led_data == nullptr || number_of_packages <= 0) {
		return -1;
	}

	return neopixel_write_no_dma(led_data[0].R(), led_data[0].G(), led_data[0].B(), number_of_packages);
}

int neopixel_deinit()
{
	neopixel_write_no_dma(0, 0, 0, BOARD_HAS_N_S_RGB_LED);
	return 0;
}
