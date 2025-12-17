#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BASE 100
int ch;
const char* cursor;
int error_flag = 0; 

void read_ch() {
    ch = *cursor;
    if (ch != '\0') cursor++; 
}

void error() {
    if (!error_flag) {
        printf("Error: The string does not match the grammar.\n");
        error_flag = 1;
    }
}

void A_shtrih() {
    if (ch == '=') { 
        read_ch();
        A_shtrih();
    }
}

void A() {
    if (ch == '=') { 
        read_ch();
        A_shtrih(); 
    } else {
        error();
    }
}

void B() {
    if (ch == '1') { 
        read_ch();
        B();
        if (ch == '1') {
            read_ch();
        } else {
            error();
        }
    } else { 
        A();
        if (ch == '1') {
            read_ch();
        } else {
            error();
        }
    }
}

void S() {
    if (ch == '1') { 
        read_ch();
        B();
    } else {
        error();
    }
}

void syntax_analyzer(char* str) {
    cursor = str; 
    error_flag = 0;
    read_ch(); 
    
    if (ch == '\0') {
        printf("Error: Empty string.\n");
        return;
    }

    S(); 

    if (!error_flag) {
        if (ch == '\0' || ch == '\n' || ch == '\r') {
            printf("String accepted successfully.\n"); 
        } else {
            printf("Error: Unexpected characters at the end of the string.\n");
        }
    }
}

char* input() {
    int length = BASE;
    char* buffer = malloc(sizeof(char) * length);
    int c; 
    int i = 0;
    while ((c = getchar()) != '\n' && c != EOF) {
        if (i == length - 2) {
            length += BASE;
            buffer = realloc(buffer, length);
        }
        buffer[i++] = (char)c;
    }
    buffer[i] = '\0';
    return buffer;
}

int main() {
    printf("Welcome!\n");
    printf("Syntax analyzer for unary number equality.\n");
    printf("Examples of valid entries:\n1=1\n11111=11111\n111==111\n11===11\n");
    
    while (1) {
        printf("\nEnter a string (Press Enter to finish):\n>> ");
        char* buffer = input();
        
        if (buffer[0] == 'q' && buffer[1] == '\0') {
            printf("Exiting program.\n");
            free(buffer);
            break;
        }
        
        syntax_analyzer(buffer);
        printf("Task finished. Enter 'q' to quit.\n");
        free(buffer);
    }
    return 0;
}
