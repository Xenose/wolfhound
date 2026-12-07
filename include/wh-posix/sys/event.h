#ifndef _wh_header_posix_sys_event_
#define _wh_header_posix_sys_event_

#include<wh-core/os.h>
#include<wh-posix/stdint.h>
#include<wh-posix/time.h>

#if !(WH_SYSTEM&WH_SYS_BSD)
    #define KQUEUE_CLOEXEC      0x0001
    #define KQUEUE_CPONFORK     0x0002

    // NetBSD macro
    #define O_CLOEXEC           KQUEUE_CLOEXEC 

    #define EV_ADD              0x000001
    #define EV_ENABLE           0x000002
    #define EV_DISABLE          0x000004
    #define EV_DISPATCH         0x000008
                                        
    #define EV_DELETE           0x000010
    #define EV_RECEIPT          0x000020
    #define EV_ONESHOT          0x000040
    #define EV_CLEAR            0x000080
                                       
    #define EV_EOF              0x000100
    #define EV_ERROR            0x000200
    #define EV_KEEPUDATE        0x000400
                                   
    // Not same as the above
    enum {
        EVFILT_READ,
        EVFILT_WRITE,
        EVFILT_EMPTY,
        EVFILT_AIO,

        EVFILT_VNODE,
        EVFILT_PROC,
        EVFILT_PROCDESC,
        EVFILT_SIGNAL,

        EVFILT_JAIL,
        EVFILT_JAILDESC,
        EVFILT_TIMER,
        EVFILT_USER,
    };
                                              
    // Not same as the above
    #define NOTE_ATTRIB         0x000001
    #define NOTE_CLOSE          0x000002
    #define NOTE_CLOSE_WRITE    0x000004
    #define NOTE_DELETE         0x000008
    #define NOTE_EXTEND         0x000010
    #define NOTE_LINK           0x000020
    #define NOTE_OPEN           0x000040
    #define NOTE_READ           0x000080
    #define NOTE_RENAME         0x000100
    #define NOTE_REVOKE         0x000200
    #define NOTE_WRITE          0x000400

    struct kevent {
        uintptr_t       ident;
        short           filter;
        unsigned short  flags;
        unsigned int    fflags;
        int64_t         data;
        void*           udata;
        uint64_t        ext[4];
    };

    extern int kqueue();
    extern int kqueuex(unsigned int flags);
    extern int kqueue1(int flags);
    
    extern int kevent(int kq, const struct kevent* changelist, int nchanges, struct kevent* eventlist, int nevents, const struct timespec* timeout);

    #define EV_SET(kev, ident, filters, flags, fflags, data, udata) *(kev) = (struct kevent){ ident, filters, flags, fflags, data, udata }
#else
    #include<sys/event.h>
#endif

typedef struct kevent kevent_t;

#endif /* _wh_header_posix_sys_event_ */
