global atomic_load_int8_t
global atomic_load_int16_t
global atomic_load_int32_t
global atomic_load_int64_t

section .text

; int8_t atomic_load_int8_t(const volatile int8_t *src)
atomic_load_int8_t:
    movsx eax, byte [rdi]
    ret

; int16_t atomic_load_int16_t(const volatile int16_t *src)
atomic_load_int16_t:
    movsx eax, word [rdi]
    ret

; int32_t atomic_load_int32_t(const volatile int32_t *src)
atomic_load_int32_t:
    mov eax, dword [rdi]
    ret

; int64_t atomic_load_int64_t(const volatile int64_t *src)
atomic_load_int64_t:
    mov rax, qword [rdi]
    ret
