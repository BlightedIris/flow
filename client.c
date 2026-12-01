#include "river_context.h"
#include <poll.h>

// void set_polling() {
// 		struct pollfd fds[2];
//     fds[0].fd = wl_display_get_fd(display);
//     fds[0].events = POLLIN | POLLOUT | POLLERR | POLLHUP | POLLNVAL;
// }

int main(int argc, char *argv[])
{     
		static struct wayland_context wl_ctx = {0};
		int wl_rsp = get_wayland_context(&wl_ctx);
		if (!wl_rsp == 0){
	    wl_display_disconnect(wl_ctx.display);
			return 1;
		}
		printf("Allocating db_ctx\n");
    static struct dbus_context db_ctx = {0};
    char *bus_name = "org.flow.kappa";
		int db_rsp = get_dbus_context(&db_ctx, bus_name);
    if (!db_rsp == 0) {
	    wl_display_disconnect(wl_ctx.display);
			sd_bus_flush_close_unref(db_ctx.bus);
    	return 1;
    }
		zriver_seat_status_v1_destroy(wl_ctx.river.river_seat);
		sd_bus_flush_close_unref(db_ctx.bus);
    wl_display_disconnect(wl_ctx.display);
    return 0;
}
