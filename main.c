#include "os.h"
#include "diag.h"

// (svn's has the threads test before this commented out: it prints on the
// console, which doesn't run on this kernel yet)
void entry(void) {
	printf_bochs("OMG IM 'TEST' WHO ARE YOU ??\n");
}
