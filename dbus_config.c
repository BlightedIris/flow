#include <systemd/sd-bus.h>
#include "river_context.h"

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


int get_dbus_context(struct dbus_context *db_ctx, char *bus_name) {
		sd_bus *bus = NULL;
		int bus_alloc = sd_bus_default_user(&bus);
		if (bus_alloc < 0) {
			errno = -bus_alloc;
			fprintf(stderr, "Failed to allocate bus: %m\n");			
			return 1;
		}		
		printf("We are connected: %d\n", bus_alloc);
		sd_bus_message *msg = NULL;

		int bus_process = sd_bus_process(bus, &msg);
		if (bus_process < 0) {
			fprintf(stderr, "Failed to authenticate bus: %m\n");
		}
		printf("We are requesting: %s\n", bus_name);
		sd_bus_request_name(bus, bus_name, 0);
		db_ctx->bus = bus;
		db_ctx->bus_name = bus_name;
		db_ctx->kappa_vtable = river_vtable;
		return 0;
}
