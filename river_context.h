#ifndef RIVER_CTX_H
#define RIVER_CTX_H

#include "river-control-unstable-v1.h"
#include "river-status-unstable-v1.h"
#include "wayland-client.h"
#include <systemd/sd-bus.h>

struct river_context {
	struct zriver_control_v1 *river_control;
	struct zriver_status_manager_v1 *river_status;
	struct zriver_seat_status_v1 *river_seat;
	struct wl_output *monitor;
	struct wl_seat *seat;
};

struct wayland_context {
	struct wl_display *display;
	struct wl_registry *registry;
	int fd;
	int events;
};

struct dbus_context {
	sd_bus *bus;
	sd_bus_slot *slot;
	sd_bus_slot **subscriptions;
	const char *interface;
	const char *path;
	const sd_bus_vtable *vtable;
	int fd;
	int events;
};

extern const struct subscription {
	const char *event_name;
	const char *sender;
	const char *interface;
	const char *path;
	sd_bus_message_handler_t callback;
};

int get_river_context(struct wayland_context*, struct river_context*);
int get_dbus_context(struct dbus_context*);
int subscribe(struct dbus_context*);

#endif
