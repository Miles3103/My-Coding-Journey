.global _start
.text
_start:
    mov $60, %rax      # exit syscall
    xor %rdi, %rdi     # status 0
    syscall
