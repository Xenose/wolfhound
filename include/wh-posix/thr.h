#ifndef _wh_header_posix_thr_
#define _wh_header_posix_thr_

#include<wh-core/os.h>
#include<wh-posix/stddef.h>

#if (WH_SYSTEM&WH_SYS_BSD)
    #include<thr.h>

    typedef struct thr_param thr_param_s;
#else
    enum {
        RTP_PRIO_REALTIME,
        RTP_PRIO_NORMAL,
        RTP_PRIO_IDLE,
        RTP_PRIO_MAX,
    };

    struct rtprio {
        u_short type;
        u_short prio;
    };

    typedef struct thr_param {
        void            (*start_func)(void *);
        void            *arg;
        char            *stack_base;
        size_t          stack_size;
        char            *tls_base;
        size_t          tls_size;
        long            *child_tid;
        long            *parent_tid;
        int             flags;
        struct rtprio   *rtp;
    } thr_param_s;

    #define THR_SUSPENDED       0x0001
    #define THR_SYSTEM_SCOPE    0x0002
    #define THR_C_RUNTIME       0x0004

    /* [puppy:thr_new]
     *
     * This function comes from FreeBSD it was chosen as its simpler and more
     * portable then clone(linux), for thread id we use gettid() instead of
     * thr_self().
     *
     * Note : on windows 1 returned success on windows,
     * this indicates that windows allocated the stack and both the stack and tls
     * buffer is to be freed or reclaimed, stack_base and tls_base is set to the
     * windows allocated buffers instead.
     */
    extern int thr_new(struct thr_param* param, int param_size);
#endif

extern int thr_wait(long tid);

#endif /* _wh_header_posix_thr_ */
