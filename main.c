#include "os.h"
#include "vmlayout.h"
#include "threads.h"
#include "diag.h"

#define MEM_BASE SCREEN_START - 0xA0000

static void thread(int offset) {
	int position = 0;

	while(1) {
		char * screen = (char *) (0xB8000 + MEM_BASE + offset);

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

	for (i = 0; i < 80; i++)
		create_thread(thread, 1024, "i", i * 2 + 160 * 24);

	for (i = 0; i <= 10; i++)
		create_thread(thread2, 1024, "ipi", i, "Hello, world!", 42);
}
