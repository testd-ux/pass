#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
FILE *intermediateFile, *symbolTable, *opcodeFile, *listingFile;
int locctr;
char label[30], opcode[30], operand[30];
char sym_label[30], sym_addr_str[30];
char op_code[30], op_val[30];
char object_code[30];
int operand_addr;
int found_opcode, found_symbol;
intermediateFile = fopen("intermediate.txt", "r");
symbolTable = fopen("symtab.txt", "r");
opcodeFile = fopen("opcode.txt", "r");
listingFile = fopen("listing.txt", "w");
if (intermediateFile == NULL || symbolTable == NULL || opcodeFile == NULL || listingFile == NULL) {
printf("Error opening files! Make sure intermediate.txt, symtab.txt, and opcode.txt exist.\n");
return 1;
}
fscanf(intermediateFile, "%d %s %s %s", &locctr, label, opcode, operand);
if (strcmp(opcode, "START") == 0) {
fprintf(listingFile, "%-10s %-10s %-10s\tObject Code\n", "Address", "Label", "Instruction");
fprintf(listingFile, "---------------------------------------------------\n");
fprintf(listingFile, "%-10d %-10s %-10s %-10s\n", locctr, label, opcode, operand);
fscanf(intermediateFile, "%d %s %s %s", &locctr, label, opcode, operand);
}
while (strcmp(opcode, "END") != 0) {
found_opcode = 0;
strcpy(object_code, "");
rewind(opcodeFile);
while (fscanf(opcodeFile, "%s %s", op_code, op_val) != EOF) {
if (strcmp(opcode, op_code) == 0) {
strcpy(object_code, op_val);
found_opcode = 1;
break;
}
}
if (found_opcode) {
found_symbol = 0;
operand_addr = 0;
rewind(symbolTable);
while (fscanf(symbolTable, "%s %s", sym_label, sym_addr_str) != EOF) {
if (strcmp(operand, sym_label) == 0) {
strcat(object_code, sym_addr_str);
found_symbol = 1;
break;
}
}
if (!found_symbol) {
strcat(object_code, "0000");
}
}
else if (strcmp(opcode, "WORD") == 0) {
sprintf(object_code, "%06X", atoi(operand));
} else if (strcmp(opcode, "BYTE") == 0) {
if (operand[0] == 'C') {
for (int i = 2; i < strlen(operand) - 1; i++) {
char temp[3];
sprintf(temp, "%X", operand[i]);
strcat(object_code, temp);
}
}
else if (operand[0] == 'X') {
for (int i = 2; i < strlen(operand) - 1; i++) {
char temp[2] = {operand[i], '\0'};
strcat(object_code, temp);
}
}
}
fprintf(listingFile, "%-10d %-10s %-10s %-10s\t%-10s\n", locctr, label, opcode, operand, object_code);
fscanf(intermediateFile, "%d %s %s %s", &locctr, label, opcode, operand);
}
fprintf(listingFile, "%-10d %-10s %-10s %-10s\n", locctr, label, opcode, operand);
printf("Pass 2 completed successfully. Check listing.txt for the output.\n");
fclose(intermediateFile);
fclose(symbolTable);
fclose(opcodeFile);
fclose(listingFile);
return 0;
}

