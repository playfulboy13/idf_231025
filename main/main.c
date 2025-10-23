#include "main.h"

#define WIFI_SSID   "ESP32_AP"
#define WIFI_PASS   "12345678"
#define MAX_CONN    4
#define LED_GPIO    GPIO_NUM_14

const char *TAG = "ESP32_AP";

/* --- Biến toàn cục lưu trạng thái LED --- */
static int led_state = 0;

/* === Trang HTML chính === */
static esp_err_t root_get_handler(httpd_req_t *req)
{
    const char *html_top =
        "<!DOCTYPE html><html><head>"
        "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">"
        "<title>ESP32 AP WebServer</title>"
        "<style>"
        "body{text-align:center;font-family:sans-serif;background:#f2f2f2;}"
        "button{font-size:20px;padding:12px 24px;margin:10px;border:none;border-radius:8px;cursor:pointer;}"
        ".on{background-color:green;color:white;}"
        ".off{background-color:red;color:white;}"
        "</style></head><body>";

    const char *html_bottom = "</body></html>";

    char html_content[1024];
    snprintf(html_content, sizeof(html_content),
        "%s"
        "<h2>ESP32 AP WebServer</h2>"
        "<p>LED hiện tại: <b style='color:%s;'>%s</b></p>"
        "<form action='/on'><button class='on'>Bật LED</button></form>"
        "<form action='/off'><button class='off'>Tắt LED</button></form>"
        "%s",
        html_top,
        led_state ? "green" : "gray",
        led_state ? "ON" : "OFF",
        html_bottom
    );

    httpd_resp_set_type(req, "text/html");
    httpd_resp_send(req, html_content, strlen(html_content));
    return ESP_OK;
}

/* === Handler cho nút Bật === */
static esp_err_t led_on_handler(httpd_req_t *req)
{
    led_state = 1;
    gpio_set_level(LED_GPIO, led_state);
    ESP_LOGI(TAG, "LED turned ON");

    httpd_resp_set_status(req, "303 See Other");
    httpd_resp_set_hdr(req, "Location", "/");
    httpd_resp_send(req, NULL, 0);
    return ESP_OK;
}

/* === Handler cho nút Tắt === */
static esp_err_t led_off_handler(httpd_req_t *req)
{
    led_state = 0;
    gpio_set_level(LED_GPIO, led_state);
    ESP_LOGI(TAG, "LED turned OFF");

    httpd_resp_set_status(req, "303 See Other");
    httpd_resp_set_hdr(req, "Location", "/");
    httpd_resp_send(req, NULL, 0);
    return ESP_OK;
}

/* === Khởi tạo WebServer === */
static httpd_handle_t start_webserver(void)
{
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    httpd_handle_t server = NULL;

    if (httpd_start(&server, &config) == ESP_OK) {
        httpd_uri_t uri_root = {
            .uri = "/",
            .method = HTTP_GET,
            .handler = root_get_handler
        };
        httpd_register_uri_handler(server, &uri_root);

        httpd_uri_t uri_on = {
            .uri = "/on",
            .method = HTTP_GET,
            .handler = led_on_handler
        };
        httpd_register_uri_handler(server, &uri_on);

        httpd_uri_t uri_off = {
            .uri = "/off",
            .method = HTTP_GET,
            .handler = led_off_handler
        };
        httpd_register_uri_handler(server, &uri_off);

        ESP_LOGI(TAG, "HTTP server started");
    } else {
        ESP_LOGE(TAG, "Failed to start HTTP server");
    }

    return server;
}

/* === Cấu hình Wi-Fi ở chế độ AP === */
static void wifi_init_softap(void)
{
    esp_netif_create_default_wifi_ap();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    wifi_config_t wifi_config = {
        .ap = {
            .ssid = WIFI_SSID,
            .ssid_len = strlen(WIFI_SSID),
            .channel = 1,
            .password = WIFI_PASS,
            .max_connection = MAX_CONN,
            .authmode = WIFI_AUTH_WPA_WPA2_PSK
        },
    };

    if (strlen(WIFI_PASS) == 0)
        wifi_config.ap.authmode = WIFI_AUTH_OPEN;

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_LOGI(TAG, "WiFi AP: SSID:%s  PASS:%s", WIFI_SSID, WIFI_PASS);
}

/* === app_main() === */
void app_main(void)
{
    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    // LED mặc định tắt
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);
    gpio_set_level(LED_GPIO, led_state);

    wifi_init_softap();
    start_webserver();
}
