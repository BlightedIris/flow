#include <systemd/sd-bus.h>
#include "river_context.h"
#include <stdlib.h>

static const sd_bus_vtable river_vtable[] = {
	SD_BUS_VTABLE_START(0),

	// SD_BUS_METHOD(
	// 	"GetFocusedView",
	// 	"",
	// 	"s",
	// 	get_focused_view(),
	// 	SD_BUS_VTABLE_UNPRIVILEGED
	// ),
	// 	SD_BUS_SIGNAL(
	// 	"FocusedViewChanged",
	// 	"s",
	// 	0
	// )
	SD_BUS_VTABLE_END
};

int get_dbus_context(struct dbus_context *dbus) {
		if (dbus == NULL)
        return -EINVAL;

    dbus->path = "/org/flow/kappa";
    dbus->interface = "org.flow.kappa";
		dbus->vtable = river_vtable;
		
		int r;
		
		r = sd_bus_default_user(&dbus->bus);
		if (r < 0) {
	    fprintf(stderr, "sd_bus_default() failed: %s\n", strerror(-r));
	    return r;
		}

		r = sd_bus_add_object_vtable(dbus->bus, &dbus->slot, dbus->path, dbus->interface, dbus->vtable, NULL);
		if (r < 0) {
			fprintf(stderr, "sd_bus_add_object_vtable() failed: %s\n", strerror(-r));
    	return EXIT_FAILURE;
		}
    
		r = sd_bus_request_name(dbus->bus, "org.flow.kappa", 0);
		if (r < 0) {
    	fprintf(stderr, "sd_bus_request_name() failed: %s\n", strerror(-r));
    	return EXIT_FAILURE;
  	}

		return 0;
}
