#define _GNU_SOURCE
#include<sched.h>
#include<sys/wait.h>
#include<linux/sched.h>
#include<sys/syscall.h>

// TODO to wrap this
#include<sys/resource.h>

#include<wh-posix/thr.h>
#include<wh-posix/errno.h>

typedef struct {
    void (*func)(void* ptr);
    void* arg;
} _ctx_s;

int _bsd_wrapper_func(void* ptr) {
    _ctx_s* ctx = ptr;

    ctx->func(ctx->arg);

    return 0;
}

// Note if on 32b this would need struct user_desc
// but we are unlikely to port to 32 bit.
int thr_new(struct thr_param* param, int param_size) {
    int prio = 0;
    pid_t status = 0;

    size_t ctx_size = 0;
    _ctx_s* ctx = nullptr;

    pid_t child = 0;
    pid_t parent = 0;

    if (nullptr == param || nullptr == param->stack_base) {
        errno = EFAULT;
        goto go_error_exit;
    }

    if (nullptr == param->tls_base) {
        errno = EINVAL;
        goto go_error_exit;
    }

    if (nullptr == param->start_func) { 
        errno = EFAULT;
        goto go_error_exit;
    }

    ctx_size = (sizeof(_ctx_s) + 15UL) & ~15UL;

    if (param->stack_size <= ctx_size) {
        errno = ENOMEM;
        goto go_error_exit;
    }

    ctx = wh_ptr_add(param->stack_base, param->stack_size - ctx_size);
    ctx->func   = param->start_func;
    ctx->arg    = param->arg;

    status = clone(
        _bsd_wrapper_func, ctx - 16,
        CLONE_VM | CLONE_FS | CLONE_FILES | CLONE_SIGHAND | CLONE_CHILD_CLEARTID |
        CLONE_THREAD | /* CLONE_SETTLS | */ CLONE_PARENT_SETTID | CLONE_CHILD_SETTID,
        ctx, &parent, param->tls_base, &child
    );

    if (-1 == status) switch(errno) {
        default:
            goto go_error_exit;
    }

    if (nullptr != param->parent_tid) {
        *param->parent_tid = parent;
    }
    
    if (nullptr != param->child_tid) {
        *param->child_tid = child;
    }

    if (nullptr != param->rtp) {
        switch(param->rtp->prio) {
            case RTP_PRIO_MAX:
            case RTP_PRIO_REALTIME:
                prio = -20;
                break;
            case RTP_PRIO_NORMAL:
                prio = 0;
                break;
            case RTP_PRIO_IDLE:
                prio = 19;
                break;
            default:
                errno = EINVAL;
                goto go_error_exit;
        }

        if (-1 == setpriority(PRIO_PROCESS, (id_t)status, prio)) {
            errno = EPERM;
            goto go_error_exit;
        }
    }

    return 0;
go_error_exit:
    return -1;
}

int thr_wait(long tid) {
    int t = (int)tid;
    return wait(&t);
}

void thr_exit(long* state) {
    if (nullptr != state) {
        *state = 0;
    }

    syscall(SYS_exit, 0);
}
