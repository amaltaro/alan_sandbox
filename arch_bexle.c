#include <stdio.h>
int main() {
    // Inteiro de 4-bytes representado em hexadecimal
    unsigned int num = 0x01234567;
    // Ponteiro para o 1o byte do numero inteiro
    unsigned char *ptr = (unsigned char *)&num;

    // Testa o primeiro byte de memoria
    if (*ptr == 0x67) {
        printf("Arquitetura Little Endian.\n");
    } else if (*ptr == 0x01) {
        printf("Arquitetura Big Endian.\n");
    } else {
        printf("Arquitetura desconhecida.\n");
    }
    return 0;
}

// Compile: 	gcc arch_bexle.c -o arch_bexle
// Execute:	./arch_bexle
// Disassemble: objdump -d arch_bexle
