#include <stdint.h>
#include <stddef.h>
#include "cnn_model.h"

/* Ethos-U85 Secure peripheral base on Corstone SSE-320 */
#define NPU_BASE            0x50004000UL
#define NPU_REG_ID          (*(volatile uint32_t *)(NPU_BASE + 0x0000UL))
#define NPU_REG_STATUS      (*(volatile uint32_t *)(NPU_BASE + 0x0004UL))
#define NPU_REG_CMD         (*(volatile uint32_t *)(NPU_BASE + 0x0008UL))
#define NPU_REG_RESET       (*(volatile uint32_t *)(NPU_BASE + 0x000CUL))
#define NPU_REG_QBASE       (*(volatile uint32_t *)(NPU_BASE + 0x0010UL))
#define NPU_REG_QBASE_HI    (*(volatile uint32_t *)(NPU_BASE + 0x0014UL))
#define NPU_REG_QREAD       (*(volatile uint32_t *)(NPU_BASE + 0x0018UL))
#define NPU_REG_QCONFIG     (*(volatile uint32_t *)(NPU_BASE + 0x001CUL))
#define NPU_REG_QSIZE       (*(volatile uint32_t *)(NPU_BASE + 0x0020UL))
#define NPU_REG_PROT        (*(volatile uint32_t *)(NPU_BASE + 0x0024UL))
#define NPU_REG_CONFIG      (*(volatile uint32_t *)(NPU_BASE + 0x0028UL))
#define NPU_REG_REGIONCFG   (*(volatile uint32_t *)(NPU_BASE + 0x003CUL))
#define NPU_REG_BASEP(x)    (*(volatile uint32_t *)(NPU_BASE + 0x0080UL + (uint32_t)(x) * 8U))
#define NPU_REG_BASEP_HI(x) (*(volatile uint32_t *)(NPU_BASE + 0x0084UL + (uint32_t)(x) * 8U))

/* Tensor arena in Shared ISRAM (0x31000000), 16-byte aligned */
__attribute__((aligned(16))) static uint8_t tensor_arena[CNN_ARENA_SIZE];

static void semihost_write0(const char *text)
{
    register uint32_t operation __asm("r0") = 0x04;
    register const char *argument __asm("r1") = text;
    __asm volatile("bkpt 0xab" : "+r"(operation) : "r"(argument) : "memory");
}

static void print_hex(const char *label, uint32_t val)
{
    static const char hex[] = "0123456789ABCDEF";
    char buf[12];
    buf[0] = '0';
    buf[1] = 'x';
    for (int i = 0; i < 8; i++) {
        buf[2 + i] = hex[(val >> (28 - i * 4)) & 0xF];
    }
    buf[10] = '\n';
    buf[11] = '\0';
    semihost_write0(label);
    semihost_write0(buf);
}

static void print_int(int32_t val)
{
    char buf[16];
    int pos = 0;
    if (val < 0) {
        buf[pos++] = '-';
        val = -val;
    }
    char rev[12];
    int r = 0;
    if (val == 0) {
        rev[r++] = '0';
    } else {
        while (val > 0) {
            rev[r++] = (char)('0' + (val % 10));
            val /= 10;
        }
    }
    while (r > 0) {
        buf[pos++] = rev[--r];
    }
    buf[pos] = '\0';
    semihost_write0(buf);
}

__attribute__((noreturn)) void npu_main(void)
{
    semihost_write0("=== Corstone SSE-320 Ethos-U85 2-Layer CNN Demo ===\n");
    print_hex("NPU_REG_ID     = ", NPU_REG_ID);
    print_hex("NPU_REG_CONFIG = ", NPU_REG_CONFIG);

    /* Clear arena and populate input tensor [1, 4, 4, 4] (int8) */
    for (uint32_t i = 0; i < CNN_ARENA_SIZE; i++) {
        tensor_arena[i] = 0U;
    }
    int8_t *in_ptr  = (int8_t *)&tensor_arena[CNN_INPUT_OFFSET];
    int8_t *out_ptr = (int8_t *)&tensor_arena[CNN_OUTPUT_OFFSET];
    for (uint32_t i = 0; i < CNN_INPUT_SIZE; i++) {
        in_ptr[i] = (int8_t)(4U + (i % 8U));
    }

    /* Reset NPU and configure region base pointers */
    NPU_REG_RESET = 0x1U;
    while (NPU_REG_STATUS & 0x1U) {
    }

    NPU_REG_PROT = 0x3U; /* Secure + Privileged */
    NPU_REG_REGIONCFG = 0x00000000U; /* All regions via AXI0 */
    NPU_REG_BASEP(0) = (uint32_t)(uintptr_t)cnn_weights;
    NPU_REG_BASEP_HI(0) = 0U;
    NPU_REG_BASEP(1) = (uint32_t)(uintptr_t)tensor_arena;
    NPU_REG_BASEP_HI(1) = 0U;

    /* Skip 32-byte COP1 driver header at start of Regor command stream */
    const uint32_t hw_cs_offset = 32U;
    const uint32_t hw_cs_size   = CNN_CMD_STREAM_SIZE - hw_cs_offset;

    NPU_REG_QBASE = (uint32_t)(uintptr_t)(cnn_cmd_stream + hw_cs_offset);
    NPU_REG_QBASE_HI = 0U;
    NPU_REG_QSIZE = hw_cs_size;

    __asm volatile("dsb sy" ::: "memory");

    /* Start NPU execution */
    NPU_REG_CMD = 0x1U;

    uint32_t timeout = 5000U;
    while ((NPU_REG_STATUS & 0x1U) && (timeout > 0U)) {
        timeout--;
    }

    uint32_t status = NPU_REG_STATUS;
    uint32_t qread  = NPU_REG_QREAD;
    print_hex("NPU_REG_STATUS = ", status);
    print_hex("NPU_REG_QREAD  = ", qread);

    semihost_write0("First 16 CNN output values (int8):\n  ");
    int32_t nonzero = 0;
    for (uint32_t i = 0; i < CNN_OUTPUT_SIZE; i++) {
        if (out_ptr[i] != 0) {
            nonzero++;
        }
        if (i < 16U) {
            print_int(out_ptr[i]);
            semihost_write0(i < 15U ? ", " : "\n");
        }
    }

    semihost_write0("Non-zero outputs: ");
    print_int(nonzero);
    semihost_write0(" / ");
    print_int((int32_t)CNN_OUTPUT_SIZE);
    semihost_write0("\n");

    if ((status & 0x1U) == 0U && (status & 0x1CU) == 0U && qread == hw_cs_size && nonzero > 0) {
        semihost_write0("RESULT: PASS (Ethos-U85 2-Layer CNN executed cleanly!)\n");
    } else {
        semihost_write0("RESULT: FAIL\n");
    }

    for (;;) {
        __asm volatile("wfi");
    }
}
