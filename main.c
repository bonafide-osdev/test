#include "os.h"
#include "vmlayout.h"
#include "threads.h"
#include "diag.h"

static char * screen_base;

static void thread(int offset) {
	int position = 0;

	while(1) {
		char * screen = screen_base + offset;

		switch(position) {
			case 0: *screen = '|'; break;
			case 1: *screen = '/'; break;
			case 2: *screen = '-'; break;
			case 3: *screen = '\\'; break;
		}

		position++;
		if (position == 4) position = 0;

		i_give_up();
	}
}

static void thread2(int p1, char * p2, int p3) {
	print("%d %s %d\n", p1, p2, p3);
}

void entry(void) {
    set_ipc_name("test");
	int i;

	// We can't just grab_physical the screen
	// We have to ask console for it
	send_ipc(get_console(), 1, NULL, 0, NULL, 0);

	// Ask for some memory
	screen_base = virt_alloc(160*25);

	// I hope we only get things from console
	u32 code;
	receive_ipc(NULL, &code, NULL, 0, screen_base, 160*25);

	if (code == 0) {
		// Try to grab some RAM
		screen_base = grab_physical(0xB8000, 160*25);
	}

	// Now if it succeeded we have screen_base != NULL

	if (screen_base != NULL)
		for (i = 0; i < 80; i++)
			create_thread(thread, 1024, "i", i * 2 + 160 * 24);

	for (i = 0; i <= 10; i++)
		create_thread(thread2, 1024, "ipi", i, "Hello, world!", 42);
}
