#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int getByteConstantLength(const char* constant) {
if (constant[0] == 'C' || constant[0] == 'c') {
return strlen(constant) - 3;
} else if (constant[0] == 'X' || constant[0] == 'x') {
return (strlen(constant) - 3) / 2;
}
return 0;
}
int main() {
FILE *inputFile, *opcodeFile, *intermediateFile, *symbolTableFile;
char label[30], opcode[30], operand[30];
char opcode_from_file[30], value_from_file[30];
int locctr, start_addr;
inputFile = fopen("input.txt", "r");
opcodeFile = fopen("opcode.txt", "r");
intermediateFile = fopen("intermediate.txt", "w");
symbolTableFile = fopen("symtab.txt", "w");
if (inputFile == NULL || opcodeFile == NULL || intermediateFile == NULL || symbolTableFile == NULL) {
printf("Error opening files! Make sure input.txt and opcode.txt exist.\n");
return 1;
}
fscanf(inputFile, "%s %s %s", label, opcode, operand);
if (strcmp(opcode, "START") == 0) {
start_addr = atoi(operand);
locctr = start_addr;
fprintf(intermediateFile, "%-10d %-10s %-10s %-10s\n", locctr, label, opcode, operand);
fscanf(inputFile, "%s %s %s", label, opcode, operand);
} else {
locctr = 0;
start_addr = 0;
}
while (strcmp(opcode, "END") != 0) {
fprintf(intermediateFile, "%-10d %-10s %-10s %-10s\n", locctr, label, opcode, operand);
if (strcmp(label, "**") != 0) {
fprintf(symbolTableFile, "%-10s %-10d\n", label, locctr);
}
if (strcmp(opcode, "WORD") == 0) {
locctr += 3;
} else if (strcmp(opcode, "RESW") == 0) {
locctr += (3 * atoi(operand));
} else if (strcmp(opcode, "RESB") == 0) {
locctr += atoi(operand);
} else if (strcmp(opcode, "BYTE") == 0) {
locctr += getByteConstantLength(operand);
} else {
locctr += 3;
}
fscanf(inputFile, "%s %s %s", label, opcode, operand);
}
fprintf(intermediateFile, "%-10d %-10s %-10s %-10s\n", locctr, label, opcode, operand);
int program_length = locctr - start_addr;
printf("Pass 1 completed successfully.\n");
printf("Program Length: %d (0x%X) bytes.\n", program_length, program_length);
fclose(inputFile);
fclose(opcodeFile);
fclose(intermediateFile);
fclose(symbolTableFile);
return 0;
}

