#ifndef _MAIN_H
#define _MAIN_H

#include "driver/gpio.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "esp_wifi.h"
#include "esp_http_server.h"
#include "esp_log.h"
#include "esp_system.h"

#include "mqtt_client.h"
#include "nvs_flash.h"
#include "esp_netif.h"
#include "esp_event.h"

#include "user_task.h"

extern const char* TAG;

#endif