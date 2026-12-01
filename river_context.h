#ifndef RIVER_CTX_H
#define RIVER_CTX_H

#include "river-control-unstable-v1.h"
#include "river-status-unstable-v1.h"
#include "wayland-client.h"
#include <systemd/sd-bus.h>

extern const struct river_context {
	struct zriver_control_v1 *river_control;
	struct zriver_status_manager_v1 *river_status;
	struct zriver_seat_status_v1 *river_seat;
	struct wl_output *monitor;
	struct wl_seat *seat;
};

extern const struct wayland_context {
	struct wl_display *display;
	struct wl_registry *registry;
	struct river_context river;
};

extern const struct dbus_context {
	sd_bus *bus;
	const char *bus_name;
	const sd_bus_vtable *kappa_vtable;
};

int get_wayland_context(struct wayland_context*);
int get_dbus_context(struct dbus_context*, char*);

#endif
