idf_component_register(
    SRCS "main.c"
         "app_nav.c"
         "app_ui.c"
         "bot_catalog.c"
         "../assets/fonts/app_font_16.c"
         "../assets/fonts/app_font_20.c"
    INCLUDE_DIRS "."
    REQUIRES bsp esp_timer nvs_flash
)
