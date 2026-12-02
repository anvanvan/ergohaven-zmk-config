# Release held mouse buttons on the old endpoint at a USB<->BLE switch.
# Only where endpoints.c is built (central or unsplit) and pointing is on.
if(CONFIG_ZMK_POINTING AND ((NOT CONFIG_ZMK_SPLIT) OR CONFIG_ZMK_SPLIT_ROLE_CENTRAL))
  target_sources(app PRIVATE src/endpoint_mouse_release.c)
endif()
