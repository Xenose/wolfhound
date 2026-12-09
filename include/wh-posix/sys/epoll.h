#ifndef _wh_header_posix_sys_epoll_
#define _wh_header_posix_sys_epoll_

#include<wh-core/os.h>

#if (WH_SYSTEM&WH_SYS_LINUX)
    #include<sys/epoll.h>
#endif

typedef struct epoll_event epoll_event_t;

#endif /* _wh_header_posix_sys_epoll_ */
