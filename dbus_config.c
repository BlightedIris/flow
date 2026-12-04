#include <systemd/sd-bus.h>
#include "river_context.h"
#include <stdlib.h>
#include <string.h>

static int echo(sd_bus_message *m, void *userdata, sd_bus_error *error) {
		printf("Got called with userdata=%p\n", userdata);
		const char *string;
		int r = sd_bus_message_read(m, "s", &string);
		if (r < 0) {
	    fprintf(stderr, "sd_bus_message_read() failed: %s\n", strerror(-r));
	    return 0;
	  }

	  if (strcmp(string, "ping") == 0){
	  	 r = sd_bus_reply_method_return(m, "s", "pong");
	  } else {
	  	 r = sd_bus_reply_method_return(m, "s", "error: expected ping");
	  }

	  if (r < 0) {
    	fprintf(stderr, "sd_bus_reply_method_return() failed: %s\n", strerror(-r));
			return 0;
	  }

	  return 1;
}

static const sd_bus_vtable river_vtable[] = {
	SD_BUS_VTABLE_START(0),
	SD_BUS_SIGNAL_WITH_ARGS(
		"FocusedViewChanged",
		SD_BUS_ARGS("a{sv}", properties),
		0
	),
	SD_BUS_METHOD_WITH_ARGS(
		"Echo",
		SD_BUS_ARGS("s", call),
		SD_BUS_RESULT("s", response),
		echo, SD_BUS_VTABLE_UNPRIVILEGED
	),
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

		r = subscribe(dbus);
		if (r < 0) {
    	fprintf(stderr, "Subscription failed: %s\n", strerror(-r));
    	return EXIT_FAILURE;
  	}
		return 0;
}
