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
	int fd;
	int events;
};

extern const struct dbus_context {
	sd_bus *bus;
	sd_bus_slot *slot;
	const char *interface;
	const char *path;
	const sd_bus_vtable *vtable;
	int fd;
	int events;
};

int get_river_context(struct wayland_context*, struct river_context*);
int get_dbus_context(struct dbus_context*);

#endif
