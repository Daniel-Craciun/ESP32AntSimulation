/* Blink Example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "sdkconfig.h"
#include "simConfig.h"
#include "LED_controller.h"
#include "SimulationController.h"
#include "Vector2D.h"
#include "AntUtils.h"
#include "esp_system.h"

LED_controller *led_controller = NULL;

extern "C" void app_main(void)
{
    led_controller = new LED_controller(LED_SOURCE_GPIO, LED_SOURCE_NUM);

    vTaskDelay(pdMS_TO_TICKS(500));

    SimulationController *sim_controller = new SimulationController(ETileLayoutType::HEXAGON_37BIT);
    sim_controller->start_ant_simulation();
}
