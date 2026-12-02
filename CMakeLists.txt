# Release held mouse buttons on the old endpoint at a USB<->BLE switch.
# Only where endpoints.c is built (central or unsplit) and pointing is on.
if(CONFIG_ZMK_POINTING AND ((NOT CONFIG_ZMK_SPLIT) OR CONFIG_ZMK_SPLIT_ROLE_CENTRAL))
  zephyr_library()
  zephyr_library_sources(src/endpoint_mouse_release.c)
  zephyr_library_include_directories(${APPLICATION_SOURCE_DIR}/include)
endif()
