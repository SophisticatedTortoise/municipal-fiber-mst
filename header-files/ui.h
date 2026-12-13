#ifndef UI_H
#define UI_H

#include "graph.h"
#include "mst.h"

//├───────────────────────────────┤ EKRAN LİMİT SABİTLERİ ├───────────────────────────────┤

#define UI_MAX_DISPLAY_BUILDINGS 15  // Dashboard'da detaylı listelenecek maksimum bina sayısı
#define UI_MAX_DISPLAY_EDGES     20  // Dashboard'da detaylı listelenecek maksimum hat sayısı

//├───────────────────────────────┤ ARAYÜZ DURUM VE HATA KODLARI ├───────────────────────────────┤

// graph.h içindeki temel kodlara ek olarak arayüz ve menü akışı için kullanılan durum kodları.
#define UI_STATUS_NONE           0   // Mesaj yok (menü yeni açıldı)
#define UI_SUC_BUILDING_ADDED   10   // Bina başarıyla eklendi
#define UI_SUC_BUILDING_REMOVED 11   // Bina başarıyla silindi
#define UI_SUC_EDGE_ADDED       12   // Fiber hat başarıyla eklendi
#define UI_SUC_EDGE_REMOVED     13   // Fiber hat başarıyla silindi
#define UI_SUC_GRAPH_RESET      14   // Ağ başarıyla sıfırlandı
#define UI_INFO_GRAPH_EMPTY     15   // Zaten boş olan ağ sıfırlanmaya çalışıldı
#define UI_SUC_RANDOM_GENERATED 71   // Rastgele ağ senaryosu başarıyla oluşturulduğunda
#define UI_ERR_INVALID_CHOICE (-10)  // Menüde geçersiz seçenek girildi
#define UI_ERR_MIN_BUILDINGS  (-11)  // Bina sayısı 2'nin altındayken hat eklenmeye çalışıldı
#define UI_ERR_NO_BUILDINGS   (-12)  // Ağda bina yokken bina silinmeye çalışıldı
#define UI_ERR_NO_EDGES       (-13)  // Ağda hat yokken hat silinmeye çalışıldı

//├───────────────────────────────┤ ANSI RENK TEMASI ├───────────────────────────────┤

// Durum ve uyarı mesajları için temel renk kodları.
#define COLOR_RESET  "\033[0m"
#define COLOR_RED    "\033[1;31m"
#define COLOR_GREEN  "\033[1;32m"
#define COLOR_YELLOW "\033[1;33m"
#define COLOR_CYAN   "\033[1;36m"

// Menü ve dashboard görsel hiyerarşisi için renk kodları.
#define UI_BORDER  "\033[38;5;240m"    // Koyu çelik gri (çerçeve ve ayraç çizgileri)
#define UI_TITLE   "\033[1;38;5;81m"   // Parlak buz mavisi, kalın (ana ve menü başlıkları)
#define UI_SUBHEAD "\033[1;38;5;110m"  // Yumuşak arduvaz mavisi (alt başlıklar)
#define UI_KEY     "\033[1;38;5;117m"  // Açık buz mavisi (seçenek tuşları ve ID'ler)
#define UI_VALUE   "\033[1;38;5;222m"  // Soluk altın/krem (sayısal değerler ve TL maliyetleri)
#define UI_TEXT    "\033[38;5;252m"    // Kırık beyaz/gümüş (normal metinler)
#define UI_MUTED   "\033[3;38;5;244m"  // Sönük gri ve italik (boş durum ve ikincil metinler)

//├───────────────────────────────┤ EKRAN KONTROLÜ FONKSİYONLARI ├───────────────────────────────┤

// İşletim sistemine uygun komutla terminal ekranını temizleyen fonksiyon.
void ui_clear_screen(void);

// Kullanıcının ekrandaki çıktıyı okuyabilmesi için Enter tuşunu bekleyen fonksiyon.
void ui_wait_enter(void);

//├───────────────────────────────┤ DASHBOARD, DURUM MESAJI VE ANA MENÜ ├───────────────────────────────┤

// Mevcut ağın özet istatistiklerini, binalarını ve fiber hatlarını üst panelde çizen fonksiyon.
void ui_draw_dashboard(const Graph *g);

// Verilen durum veya hata koduna karşılık gelen renkli mesajı ekrana yazdıran fonksiyon.
void ui_print_status(int status_code);

// Ana menü seçeneklerini ekrana yazdıran fonksiyon.
void ui_print_main_menu(void);

// Hesaplanan Kruskal MST sonucunu, maliyet tasarrufunu ve seçilen hatları ekrana yazdıran fonksiyon.
void ui_draw_mst_report(const Graph *g, const MSTResult *res);

//├───────────────────────────────┤ ALT MENÜ YÖNETİCİ FONKSİYONLARI ├───────────────────────────────┤

// Bina ve fiber hat ekleme alt menüsünü yöneten fonksiyon.
void ui_handle_add_menu(Graph *g);

// Bina ve fiber hat silme alt menüsünü yöneten fonksiyon.
void ui_handle_remove_menu(Graph *g);

int ui_handle_random_generate(Graph *g);

//├───────────────────────────────┤ GÜVENLİ INPUT YARDIMCI FONKSİYONLARI ├───────────────────────────────┤

// Kullanıcıdan geçerli bir tam sayı alana kadar güvenli okuma yapan fonksiyon.
int ui_read_int(const char *prompt);

// Kullanıcıdan geçerli bir ondalıklı sayı alana kadar güvenli okuma yapan fonksiyon.
double ui_read_double(const char *prompt);

// Kullanıcıdan boşluk içerebilen bir metin satırını taşma olmadan okuyan fonksiyon.
void ui_read_line(const char *prompt, char *buffer, int max_length);

#endif // UI_H