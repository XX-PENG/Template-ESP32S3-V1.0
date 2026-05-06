#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define LED0_GPIO GPIO_NUM_18

void app_main(void)
{
	gpio_config_t io_config = {
		.pin_bit_mask = (1ULL << LED0_GPIO),
		.mode = GPIO_MODE_OUTPUT,
		.pull_up_en = GPIO_PULLUP_DISABLE,
		.pull_down_en = GPIO_PULLDOWN_DISABLE,
		.intr_type = GPIO_INTR_DISABLE,
	};
	gpio_config(&io_config);
	gpio_set_level(LED0_GPIO, 0);

	while (1) {
        // LED0 交替闪烁 500ms
		gpio_set_level(LED0_GPIO, 1);
		vTaskDelay(pdMS_TO_TICKS(500));
		gpio_set_level(LED0_GPIO, 0);
		vTaskDelay(pdMS_TO_TICKS(500));
	}
}
