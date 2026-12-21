idf_component_register(
    SRCS "main.c"
         "app_nav.c"
         "app_ui.c"
         "app_config.c"
         "app_store.c"
         "webhook_msg.c"
         "net_svc.c"
         "hold_talk.c"
         "../assets/fonts/app_font_16.c"
         "../assets/fonts/app_font_20.c"
    INCLUDE_DIRS "."
    REQUIRES bsp esp_timer nvs_flash esp_wifi esp_netif esp_event esp_http_server esp_http_client mbedtls
)
