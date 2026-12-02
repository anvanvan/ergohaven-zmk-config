/*
 * Release held mouse buttons on the endpoint ZMK just left.
 *
 * ZMK v0.3.0 (and zmkfirmware/zmk main as of 2026-12-02): update_current_endpoint()
 * calls zmk_endpoints_clear_current(), which clears the keyboard, consumer AND mouse
 * report but sends only the keyboard and consumer report to the old endpoint. A mouse
 * button held during a USB<->BLE switch therefore stays pressed on the old transport
 * forever; macOS then reports every move as a drag and no click works.
 *
 * zmk_endpoint_changed is raised synchronously right after the clear, so the global
 * mouse report is still empty here: send it once to the transport just left.
 * Drop this module once upstream sends the mouse report in its clear.
 */

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <zmk/event_manager.h>
#include <zmk/events/endpoint_changed.h>
#include <zmk/hid.h>
#include <zmk/hog.h>
#include <zmk/usb_hid.h>

LOG_MODULE_REGISTER(endpoint_mouse_release, CONFIG_ZMK_LOG_LEVEL);

static int release_on_old_transport(const zmk_event_t *eh) {
    const struct zmk_endpoint_changed *ev = as_zmk_endpoint_changed(eh);
    if (ev == NULL) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    int err = 0;
    switch (ev->endpoint.transport) {
    case ZMK_TRANSPORT_BLE:
#if IS_ENABLED(CONFIG_ZMK_USB)
        err = zmk_usb_hid_send_mouse_report();
#endif
        break;
    case ZMK_TRANSPORT_USB:
#if IS_ENABLED(CONFIG_ZMK_BLE)
        err = zmk_hog_send_mouse_report(&zmk_hid_get_mouse_report()->body);
#endif
        break;
    }

    if (err) {
        LOG_DBG("Mouse release on old transport not sent: %d", err);
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(endpoint_mouse_release, release_on_old_transport);
ZMK_SUBSCRIPTION(endpoint_mouse_release, zmk_endpoint_changed);
