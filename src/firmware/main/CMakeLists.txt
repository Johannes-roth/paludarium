idf_component_register(SRCS "main.cpp" PRIV_REQUIRES logic esp_timer esp_system esp_app_format)
target_compile_options(${COMPONENT_LIB} PRIVATE -Wall -Wextra -Werror)
