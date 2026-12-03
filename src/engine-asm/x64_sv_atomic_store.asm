global atomic_store_int8_t
global atomic_store_int16_t
global atomic_store_int32_t
global atomic_store_int64_t

section .text

atomic_store_int8_t:
    mov byte [rdi], sil
    ret

atomic_store_int16_t:
    mov word [rdi], si
    ret

atomic_store_int32_t:
    mov dword [rdi], esi
    ret

atomic_store_int64_t:
    mov qword [rdi], rsi
    ret
