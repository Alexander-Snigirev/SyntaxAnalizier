#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BASE 100
int ch;
const char* cursor;

void read() {
    ch = *cursor;
    if (ch != '\0') cursor++; 
}

void error(){
    printf("Ошибка: Строка не соответствует грамматике.\n");
    return;
}

void A_shtrih() {
    if (ch == '=') {
        read();
        A_shtrih();
    }
}

void A() {
    if (ch == '=') { 
        read();
        A_shtrih(); 
    } else {
        error();
    }
}

void B() {
    if (ch == '1') {
        read();
        B();
        if (ch == '1') {
            read();
        } else {
            error();
        }
    } else { 
        A();
        if (ch == '1') {
            read();
        } else {
            error();
        }
    }
}


void S() {
    if (ch == '1') {
        read();
        B();
    } else {
        error();
    }
}


void syntax_analizier(char* str){
    cursor = str; 
    read(); 
    
    
    if (ch == '\0') {
        printf("Ошибка: пустая строка.\n");
        return;
    }

    S(); 


    if (ch == '\0' || ch == '\n' || ch == '\r') {
        printf("Строка успешно получена.\n"); 
    } else {
        printf("Ошибка: лишние символы в конце.\n");
    }
}

char* input(){
    int length = BASE;
    char* buffer = malloc(sizeof(char) * length);
    char c;
    int i=0;
    while((c = getchar()) != '\n' && c != EOF){
        if(c == '\n'){
            break;
        }
        if(i == length-2){
            length+=BASE;
            buffer = realloc(buffer, length);
        }
        buffer[i++] = c;
    }
    buffer[i] = '\0';
    return buffer;
}

int main(){
    printf("Здравствуйте!\nПрограмма синтаксического анализатора равенства чисел в унарной системе счисления\nПримеры правильной записи:\n1=1\n11111=11111\n111==111\n11===11\n");
    while(1){
        printf("Введите строку. Ввод заканчивается после переноса строки(Enter)\n>> ");
        char* buffer = input();
        if(buffer[0] == 'q'){
            printf("Работа завершена.\n");
            break;
        }
        syntax_analizier(buffer);
        printf("Анализатор отработал. Для выхода из программы введите q\n");
        free(buffer);
    }
    return 0;

}