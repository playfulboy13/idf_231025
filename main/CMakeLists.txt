idf_component_register(SRCS "main.c" "user_task.c"
INCLUDE_DIRS "."
REQUIRES driver freertos esp_wifi esp_http_server nvs_flash mqtt json nvs_flash
EMBED_TXTFILES "hivemq_root_ca.pem")