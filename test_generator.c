#include <stdio.h>
#include <stdint.h>

int main() {
    FILE* fp = fopen("program.bin", "wb");
    if (!fp) return 1;

    // Örnek makine kodlarý (Hex):
    // 10 12 -> ADD R1, R2
    // 20 03 -> MOV R0, R3
    // 40 FF -> JMP 0xFF
    // FF 00 -> HLT
    uint8_t data[] = {
        0x10, 0x12,
        0x20, 0x03,
        0x30, 0x45,
        0x40, 0xFF,
        0xFF, 0x00
    };

    fwrite(data, 1, sizeof(data), fp);
    fclose(fp);
    printf("program.bin created.\n");
    return 0;
}