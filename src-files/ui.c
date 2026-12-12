#include "ui.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Standart inputda kalan fazla karakterleri satır sonuna kadar temizler.
static void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != EOF && c != '\n') {
    }
}


// İşletim sistemine uygun komutu çalıştırarak terminal ekranını temizleme.
void ui_clear_screen(void) {
    #ifdef _WIN32
    system("cls");
    #else
    system("clear");
    #endif
}