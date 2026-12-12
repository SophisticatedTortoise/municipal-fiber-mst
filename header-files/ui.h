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
#define UI_INFO_GRAPH_EMPTY     15  // Boş hat sıfırlanmya çalışıldı.
#define UI_ERR_INVALID_CHOICE (-10) // Menüde geçersiz seçenek girildi.
#define UI_ERR_MIN_BUILDINGS  (-11) // Menüde bina sayısı ikinin altıydayken hat eklenmeye çalışıldı.
#define UI_ERR_NO_BUILDINGS   (-12) // Menüde bina yokken bina silinmeye çalışıldı.
#define UI_ERR_NO_EDGES       (-13) // Menüde hat yokkan hat silinmeye çalışıldı.


// UYARI RENK KODLARI
#define COLOR_RESET  "\033[0m"
#define COLOR_RED    "\033[1;31m"
#define COLOR_GREEN  "\033[1;32m"
#define COLOR_YELLOW "\033[1;33m"
#define COLOR_CYAN   "\033[1;36m"

// Arayüz Hiyerarşisi (256-Color ANSI)
#define UI_BORDER  "\033[38;5;240m"    // Koyu çelik gri (=== ve --- çizgileri geri çekilir)
#define UI_TITLE   "\033[1;38;5;81m"   // Parlak buz mavisi, kalın (Ana ve menü başlıkları)
#define UI_SUBHEAD "\033[1;38;5;110m"  // Yumuşak arduvaz mavisi (Binalar:, Fiber Hatlar:)
#define UI_KEY     "\033[1;38;5;117m"  // Açık buz mavisi ([0], [1], [2] tuşları ve ID'ler)
#define UI_VALUE   "\033[1;38;5;222m"  // Soluk altın/krem (Sayılar ve TL maliyetleri)
#define UI_TEXT    "\033[38;5;252m"    // Kırık beyaz/gümüş (Normal metinler, göz yormaz)
#define UI_MUTED   "\033[3;38;5;244m"  // Sönük gri + italik ("Henüz eklenmiş bir hat yok!")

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
