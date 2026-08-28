#include <stdio.h>

#if defined(__APPLE__)
#include <sys/sysctl.h>

int check_mac_feature(const char *name) {
    int val = 0;
    size_t size = sizeof(val);
    if (sysctlbyname(name, &val, &size, NULL, 0) == 0) {
        return val;
    }
    return 0;
}
#endif

int main() {
#if defined(__APPLE__)
    printf("=== macOS System Capability Check ===\n");
    printf("ARM NEON Support:   %s\n", check_mac_feature("hw.optional.neon") ? "YES" : "NO");
    printf("ARM FP16 Support:   %s\n", check_mac_feature("hw.optional.neon_fp16") ? "YES" : "NO");
    printf("ARM DotProd (FEAT): %s\n", check_mac_feature("hw.optional.arm.FEAT_DotProd") ? "YES" : "NO");

#elif defined(__x86_64__) || defined(_M_X64)
    printf("=== x86_64 Vector Support Check ===\n");
    printf("AVX2 Support:       %s\n", __builtin_cpu_supports("avx2") ? "YES" : "NO");
    printf("FMA Support:        %s\n", __builtin_cpu_supports("fma")  ? "YES" : "NO");
    printf("AVX512F Support:    %s\n", __builtin_cpu_supports("avx512f") ? "YES" : "NO");
#endif

    return 0;
}

// Compile:                     gcc instructions.c -o instructions
// Compile with optimization:   gcc -O3 instructions.c -o instructions
// Execute:                     ./instructions
// Disassemble:                 objdump -d instructions
