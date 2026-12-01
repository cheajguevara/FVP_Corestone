#include <stdint.h>

static void semihost_write0(const char *text)
{
    register uint32_t operation __asm("r0") = 0x04;
    register const char *argument __asm("r1") = text;

    __asm volatile("bkpt 0xab"
                   : "+r"(operation)
                   : "r"(argument)
                   : "memory");
}

__attribute__((noreturn)) void hello_main(void)
{
    semihost_write0("Hello World from the Corstone SSE-320 FVP!\n");

    for (;;) {
        __asm volatile("wfi");
    }
}
