#include "ui.h"

#include <stdio.h>
#include <stdlib.h>

//Standart inputda kalan fazla karakterleri satır sonuna kadar temizleme fonksiyonu.
static void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != EOF && c != '\n') {
    }
}

//├───────────────────────────────┤ EKRAN KONTROLÜ FONKSIYONLARI ├───────────────────────────────┤

// İşletim sistemine uygun komutu çalıştırarak terminal ekranını temizleme fonksiyonu.
void ui_clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

//Kullanıcının ekrandaki bilgiyi okuyabilmesi için Enter tuşuna basmasını bekleten fonksiyon.
void ui_wait_enter(void) {
    printf("Devam etmek için Enter'a basın.");
    clear_input_buffer();
}

//├───────────────────────────────┤ DASHBOARD, DURUM MESAJI VE ANA MENÜ FONKSİYONLARI ├───────────────────────────────┤

//Mevcut ağın özet istatistiklerini, binalarını ve fiber hatlarını üst panelde listeleyen fonksiyon.
void ui_draw_dashboard(const Graph *g) {
    if (g == NULL) {
        printf("[HATA] Ağ verisi bulunamadı (NULL).\n");
        return;
    }
    int max_edge_count = (g->building_count * (g->building_count - 1)) / 2;
    printf("================ MEVCUT AĞ DURUMU ================\n");
    printf("Binalar: %d | Hatlar: %d/%d | Toplam Maliyet: %.2f TL\n", g->building_count, g->edge_count, max_edge_count,
           graph_total_cost(g));
    printf("--------------------------------------------------\n");

    if (g->building_count > UI_MAX_DISPLAY_BUILDINGS || g->edge_count > UI_MAX_DISPLAY_EDGES) {
        printf("[BİLGİ] Ağ büyük olduğu için detay listesi gizlendi.\n");
        printf("==================================================\n");
        return;
    }
    printf("Binalar:\n");
    if (g->building_count <= 0) {
        printf("Henüz eklenmiş bir bina yok!\n");
    } else {
        for (int i = 0; i != g->building_count; i++) {
            printf("  [%d] %s\n", i, g->buildings[i].name);
        }
    }
    printf("\nFiber Hatlar:\n");
    if (g->edge_count <= 0) {
        printf("Henüz eklenmiş bir hat yok!\n");
    } else {
        for (int i = 0; i != g->edge_count; i++) {
            printf("  (%d) %s <-> (%d) %s : %.2f TL\n", g->edges[i].u, g->buildings[g->edges[i].u].name, g->edges[i].v,
                   g->buildings[g->edges[i].v].name, g->edges[i].cost);
        }
    }
    printf("==================================================\n");
}

// İşlem sonucuna karşılık gelen başarı veya hata mesajını ekrana yazdırma fonksiyonu.
void ui_print_status(int status_code) {
    if (status_code == UI_STATUS_NONE) return;
    switch (status_code) {
        case SUC_FUNCTION:
            printf("[BAŞARILI] İşlem başarıyla tamamlandı.\n");
            break;
        case UI_SUC_BUILDING_ADDED:
            printf("[BAŞARILI] Yeni bina eklendi.\n");
            break;
        case UI_SUC_BUILDING_REMOVED:
            printf("[BAŞARILI] Bina ve bağlı hatları silindi.\n");
            break;
        case UI_SUC_EDGE_ADDED:
            printf("[BAŞARILI] Fiber hat eklendi.\n");
            break;
        case UI_SUC_EDGE_REMOVED:
            printf("[BAŞARILI] Fiber hat silindi.\n");
            break;
        case UI_SUC_GRAPH_RESET:
            printf("[BAŞARILI] Ağ tamamen sıfırlandı.\n");
            break;
        case UI_ERR_INVALID_CHOICE:
            printf("[HATA] Geçersiz menü seçimi.\n");
            break;
        case ERR_NULL:
            printf("[HATA] Geçersiz veya boş veri (NULL).\n");
            break;
        case ERR_MEM:
            printf("[HATA] Bellek tahsis edilemedi.\n");
            break;
        case ERR_INVALID_ID:
            printf("[HATA] Geçersiz bina ID'si.\n");
            break;
        case ERR_SELF_LOOP:
            printf("[HATA] Bir bina kendisine bağlanamaz.\n");
            break;
        case ERR_INVALID_COST:
            printf("[HATA] Maliyet sıfırdan büyük olmalıdır.\n");
            break;
        case ERR_EDGE_EXISTS:
            printf("[HATA] Bu iki bina arasında zaten bir hat var.\n");
            break;
        case ERR_NOT_FOUND:
            printf("[HATA] Aranan bina veya hat bulunamadı.\n");
            break;
        default:
            printf("[HATA] Bilinmeyen işlem durumu.\n");
            break;
    }
}

// Ana menü seçeneklerini ekrana yazdırma fonksiyonu.
void ui_print_main_menu(void) {
    printf("\n-------------------- ANA MENÜ --------------------\n");
    printf("  [1] Ekle (Bina / Hat)\n");
    printf("  [2] Sil (Bina / Hat)\n");
    printf("  [3] Ağı Sıfırla\n");
    printf("  [0] Çıkış\n");
    printf("--------------------------------------------------\n");
}