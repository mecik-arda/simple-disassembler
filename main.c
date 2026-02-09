#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAX_BUFFER 1024

typedef enum {
    OP_ADD = 0x10,
    OP_SUB = 0x11,
    OP_MOV = 0x20,
    OP_LDR = 0x30,
    OP_STR = 0x31,
    OP_JMP = 0x40,
    OP_HLT = 0xFF
} Opcode;

typedef struct {
    uint8_t opcode;
    uint8_t reg_dest;
    uint8_t reg_src;
    uint8_t immediate;
} Instruction;

void decode_instruction(uint16_t raw, Instruction* instr) {
    instr->opcode = (raw >> 8) & 0xFF;
    if (instr->opcode == OP_MOV || instr->opcode == OP_ADD || instr->opcode == OP_SUB) {
        instr->reg_dest = (raw >> 4) & 0x0F;
        instr->reg_src = raw & 0x0F;
    }
    else if (instr->opcode == OP_LDR || instr->opcode == OP_STR) {
        instr->reg_dest = (raw >> 4) & 0x0F;
        instr->immediate = raw & 0x0F;
    }
    else if (instr->opcode == OP_JMP) {
        instr->immediate = raw & 0xFF;
    }
}

void print_assembly(Instruction* instr, uint16_t raw) {
    printf("0x%04X  |  ", raw);

    switch (instr->opcode) {
    case OP_ADD:
    printf("ADD R%d, R%d\n", instr->reg_dest, instr->reg_src);
    break;
    case OP_SUB:
        printf("SUB R%d, R%d\n", instr->reg_dest, instr->reg_src);
        break;
    case OP_MOV:
        printf("MOV R%d, R%d\n", instr->reg_dest, instr->reg_src);
        break;
    case OP_LDR:
        printf("LDR R%d, [0x%X]\n", instr->reg_dest, instr->immediate);
        break;
    case OP_STR:
        printf("STR R%d, [0x%X]\n", instr->reg_dest, instr->immediate);
        break;
    case OP_JMP:
        printf("JMP 0x%02X\n", instr->immediate);
        break;
    case OP_HLT:
        printf("HLT\n");
        break;
    default:
        printf("UNKNOWN (0x%02X)\n", instr->opcode);
        break;
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <binary_file>\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("File open error");
        return 1;
    }

    uint8_t buffer[MAX_BUFFER];
    size_t bytes_read = fread(buffer, 1, MAX_BUFFER, fp);
    fclose(fp);

    printf("Address |  Assembly\n");
    printf("-------------------\n");

    for (size_t i = 0; i < bytes_read; i += 2) {
        if (i + 1 >= bytes_read) break;

        uint16_t raw = (buffer[i] << 8) | buffer[i + 1];
        Instruction instr = { 0 };

        decode_instruction(raw, &instr);
        print_assembly(&instr, raw);
    }

    return 0;
}