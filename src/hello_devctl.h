/* The devctl() command that /dev/hello understands, shared by the server and its clients. */
#ifndef HELLO_DEVCTL_H
#define HELLO_DEVCTL_H
#include <devctl.h>

/* __DION: no data travels in either direction. _DCMD_MISC is the class for commands of your own. */
#define DCMD_HELLO_RESET __DION(_DCMD_MISC, 0x01)

#endif
