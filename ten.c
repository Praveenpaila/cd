#include <stdio.h>
#include <string.h>

int main() {
    char line[100];
    char result[10], arg1[10], op, arg2[10];

    printf("Enter Three Address Code (type 'end' to stop):\n");

    while (1) {
        fgets(line, sizeof(line), stdin);

        // stop condition
        if (strncmp(line, "end", 3) == 0)
            break;

        // parse TAC: t1 = a + b
        if (sscanf(line, "%s = %s %c %s", result, arg1, &op, arg2) == 4) {

            printf("MOV R0, %s\n", arg1);

            switch (op) {
                case '+':
                    printf("ADD R0, %s\n", arg2);
                    break;
                case '-':
                    printf("SUB R0, %s\n", arg2);
                    break;
                case '*':
                    printf("MUL R0, %s\n", arg2);
                    break;
                case '/':
                    printf("DIV R0, %s\n", arg2);
                    break;
                case '%':
                    printf("MOD R0, %s\n", arg2);
                    break;
            }

            printf("MOV %s, R0\n", result);
        }
        else if (sscanf(line, "%s = %s", result, arg1) == 2) {
            // simple assignment
            printf("MOV %s, %s\n", result, arg1);
        }
        else {
            printf("Invalid TAC format\n");
        }
    }

    return 0;
}