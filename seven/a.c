#include <stdio.h>
#include <ctype.h>
#include <string.h>

char input[100];
int i = 0;

// Forward declarations
void E();
void Eprime();
void T();
void Tprime();
void F();

void error() {
    printf("Parsing Failed\n");
    return;
}

void match(char expected) {
    if (input[i] == expected) {
        i++;
    } else {
        error();
    }
}

// E → T E'
void E() {
    T();
    Eprime();
}

// E' → + T E' | - T E' | ε
void Eprime() {
    if (input[i] == '+' || input[i] == '-') {
        char op = input[i];
        match(op);
        T();
        Eprime();
    }
}

// T → F T'
void T() {
    F();
    Tprime();
}

// T' → * F T' | / F T' | % F T' | ε
void Tprime() {
    if (input[i] == '*' || input[i] == '/' || input[i] == '%') {
        char op = input[i];
        match(op);
        F();
        Tprime();
    }
}

// F → (E) | number | id
void F() {
    if (input[i] == '(') {
        match('(');
        E();
        match(')');
    }
    else if (isdigit(input[i])) {  // number
        while (isdigit(input[i])) i++;
    }
    else if (isalpha(input[i])) {  // id
        while (isalpha(input[i])) i++;
    }
    else {
        error();
    }
}

int main() {
    printf("Enter expression: ");
    scanf("%s", input);

    E();

    if (input[i] == '\0') {
        printf("Parsing Successful\n");
    } else {
        printf("Parsing Failed\n");
    }

    return 0;
}