idf_component_register(SRCS "main.c"
                    INCLUDE_DIRS "../include"
                    REQUIRES esp_http_client nvs_flash esp_wifi)