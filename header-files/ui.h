#ifndef UI_H
#define UI_H

#include "graph.h"

#define UI_MAX_DISPLAY_BUILDINGS 15
#define UI_MAX_DISPLAY_EDGES 25

// UYARI KODLARI - FONKSİYONLARDAN SONRA RETURNLENECEK KODLAR -
//graph.h dosyasında zaten birkaç tanesi var buraya ekstralar eklenecek.

#define UI_STATUS_NONE           0  // Mesaj yok - menü daha yeni açıldı.
#define UI_SUC_BUILDING_ADDED   10  // Bina başarıyla eklendi.
#define UI_SUC_BUILDING_REMOVED 11  // Bina başarıyla silindi.
#define UI_SUC_EDGE_ADDED       12  // Fiber hat başarıyla eklendi.
#define UI_SUC_EDGE_REMOVED     13  // Fiber hat başarıyla silindi.
#define UI_SUC_GRAPH_RESET      14  // Ağ başarıyla sıfırlandı.
#define UI_ERR_INVALID_CHOICE (-10) // Menüde geçersiz seçenek girildi.


//Ekran kontrolu fonksiyonları
void ui_clear_screen(void);
void ui_wait_enter(void);

//Dashboard, durum mesajı ve ana menü fonksiyonları
void ui_draw_dashboard(const Graph *g);
void ui_print_status(int status_code);
void ui_print_main_menu(void);

//Alt menü yönetici fonksiyonları
void ui_handle_add_menu(Graph *g);
void ui_handle_remove_menu(Graph *g);

//Güvenli input yardımcı fonksiyonları
int ui_read_int(const char *prompt);
double ui_read_double(const char *prompt);
void ui_read_line(const char *prompt, char *buffer, int max_length);

#endif //UI_H
