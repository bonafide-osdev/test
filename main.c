#include "sys/os.h"
#include "extra/diag.h"

// (svn's has the threads test before this commented out: it prints on the
// console, which doesn't run on this kernel yet)
int main(void) {
	debug_printf("OMG IM 'TEST' WHO ARE YOU ??\n");
	return 0;
}
