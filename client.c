#include "river_context.h"
#include <poll.h>

int get_dbus_poll_ready(struct dbus_context *dbus) {
	 	int r = get_dbus_context(dbus);
	 	if (r != 0) {
	 		fprintf(stderr, "Something went wrong setting up the dbus context...\n");
	 		return 1;
	 	}

	 	int fd = sd_bus_get_fd(dbus->bus);
		if (fd < 0){
			fprintf(stderr, "No file descriptor acquired\n");
			return 1;
		}
	 	
		int events = sd_bus_get_events(dbus->bus);
		if (events < 0) {
			fprintf(stderr, "No events acquired\n");
			return 1;
		}			 	

		dbus->fd = fd;
		dbus->events = events;
		
	 	return 0;
}

int get_wayland_poll_ready(struct wayland_context *wayland){
  	int wl_fd = wl_display_get_fd(wl_ctx.display);
  	int events = POLLIN;

		wayland->fd = wl_fd;
		waylamd->events = events;

		return 0;
}
// void set_polling() {
// 		struct pollfd fds[2];
// 		int poll_events = POLLIN | POLLOUT | POLLERR | POLLHUP | POLLNVAL;
//     fds[0].fd = wl_display_get_fd(display);
//     fds[0].events = poll_events;
// }

int main(int argc, char *argv[])
{     
		static struct wayland_context wl_ctx = {0};
		static struct river_context rv_ctx = {0};
    static struct dbus_context db_ctx = {0};
		
		int wl_rsp = get_river_context(&wl_ctx, &rv_ctx);
		if (!wl_rsp == 0){
	    wl_display_disconnect(wl_ctx.display);
			return 1;
		}
		printf("Allocating db_ctx\n");
		int db_rsp = get_dbus_poll_ready(&db_ctx);
    if (!db_rsp < 0) {
	    wl_display_disconnect(wl_ctx.display);
			sd_bus_flush_close_unref(db_ctx.bus);
    	return 1;
    }

    while (1) {
    	struct pollfd fds[2];
    	fds[0].fd = db_ctx.fd;
    	fds[0].events = db_ctx.events;
    	int result = poll(fds, 1, 1000);
    }
    
		zriver_seat_status_v1_destroy(rv_ctx.river_seat);
		sd_bus_slot_unref(db_ctx.slot);
		sd_bus_flush_close_unref(db_ctx.bus);
    wl_display_disconnect(wl_ctx.display);
    return 0;
}
