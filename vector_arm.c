#include <stdio.h>
#include <arm_neon.h>

int main() {
    printf("=== Apple Silicon (ARM64) Vector Execution Test ===\n");
    printf("Architecture: ARMv8-A (64-bit)\n");
    printf("Vector Engine: ARM NEON (128-bit SIMD)\n\n");

    // Load two 128-bit vectors containing 4 single-precision (32-bit) floats each
    float32x4_t vec1 = vdupq_n_f32(2.5f);
    float32x4_t vec2 = vdupq_n_f32(1.5f);

    // Perform 4 parallel additions in a single CPU cycle (fadd.4s instruction)
    float32x4_t res = vaddq_f32(vec1, vec2);

    // Store vector result back into standard float array
    float output[4];
    vst1q_f32(output, res);

    printf("Executing 128-bit NEON Vector Addition...\n");
    printf("Result: [%.1f, %.1f, %.1f, %.1f]\n", 
           output[0], output[1], output[2], output[3]);

    return 0;
}

// Compile:     		gcc vector_arm.c -o vector_arm
// Compile with optimization: 	gcc -O3 vector_arm.c -o vector_arm
// Execute:     		./vector_arm
// Disassemble: 		objdump -d vector_arm
