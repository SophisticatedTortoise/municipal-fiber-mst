#include "ui.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
        printf("[HATA] Geçersiz veya boş veri (NULL).\n");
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

//├───────────────────────────────┤ ALT MENÜ YARDIMCI FONKSİYONLARI ├───────────────────────────────┤

// Bina ve fiber hat ekleme alt menüsünü yöneten fonksiyon.
void ui_handle_add_menu(Graph *g) {
    if (g == NULL) {
        printf("[HATA] Geçersiz veya boş veri (NULL).\n");
        return;
    }
    int status_code = UI_STATUS_NONE;
    int choice = -1;
    while (choice != 0) {
        ui_clear_screen();
        ui_draw_dashboard(g);
        ui_print_status(status_code);
        printf("\n----------------- EKLEME MENÜSÜ ------------------\n");
        printf("  [1] Bina Ekle\n");
        printf("  [2] Fiber Hat Ekle\n");
        printf("  [0] Ana Menüye Dön\n");
        printf("--------------------------------------------------\n");
        choice = ui_read_int("Seçiminiz: ");
        switch (choice) {
            case 1: {
                char name[MAX_BUILDING_NAME];
                ui_read_line("Bina adı: ", name, MAX_BUILDING_NAME);
                const int result = graph_add_building(g, name);
                if (result >= 0) {
                    status_code = UI_SUC_BUILDING_ADDED;
                } else {
                    status_code = result;
                }
                break;
            }
            case 2: {
                const int u = ui_read_int("1. Bina ID: ");
                const int v = ui_read_int("2. Bina ID: ");
                const double cost = ui_read_double("Maliyet (TL): ");
                int result = graph_add_edge(g, u, v, cost);
                if (result == SUC_FUNCTION) {
                    status_code = UI_SUC_EDGE_ADDED;
                } else {
                    status_code = result;
                }
                break;
            }
            case 0:
                return;
            default:
                status_code = UI_ERR_INVALID_CHOICE;
                break;
        }
    }
}

// Bina ve fiber hat silme alt menüsünü yöneten fonksiyon.
void ui_handle_remove_menu(Graph *g) {
    if (g == NULL) {
        printf("[HATA] Geçersiz veya boş veri (NULL).\n");
        return;
    }
    int status_code = UI_STATUS_NONE;
    int choice = -1;
    while (choice != 0) {
        ui_clear_screen();
        ui_draw_dashboard(g);
        ui_print_status(status_code);
        printf("\n----------------- SİLME MENÜSÜ -------------------\n");
        printf("  [1] Bina Sil\n");
        printf("  [2] Fiber Hat Sil\n");
        printf("  [0] Ana Menüye Dön\n");
        printf("--------------------------------------------------\n");
        choice = ui_read_int("Seçiminiz: ");
        switch (choice) {
            case 1: {
                const int id = ui_read_int("Bina ID: ");
                int result = graph_remove_building(g, id);
                if (result == SUC_FUNCTION) {
                    status_code = UI_SUC_BUILDING_REMOVED;
                } else {
                    status_code = result;
                }
                break;
            }
            case 2: {
                const int u = ui_read_int("1. Bina ID: ");
                const int v = ui_read_int("2. Bina ID: ");
                int result = graph_remove_edge(g, u, v);
                if (result == SUC_FUNCTION) {
                    status_code = UI_SUC_EDGE_REMOVED;
                } else {
                    status_code = result;
                }
                break;
            }
            case 0:
                return;
            default:
                status_code = UI_ERR_INVALID_CHOICE;
                break;
        }
    }
}

//├───────────────────────────────┤ GÜVENLİ İNPUT YARDIMCI FONKSİYONLARI ├───────────────────────────────┤

// Kullanıcıdan güvenli şekilde tam sayı okuyan fonksiyon.
int ui_read_int(const char *prompt) {
    int result = 0;
    int value = 0;
    while (result != 1) {
        if (prompt != NULL) {
            printf("%s", prompt);
        }
        result = scanf("%d", &value);
        clear_input_buffer();
        if (result != 1) {
            printf("[HATA] Lütfen geçerli bir tam sayı girin.\n");
        }
    }
    return value;
}

// Kullanıcıdan güvenli şekilde ondalıklı sayı okuyan fonksiyon.
double ui_read_double(const char *prompt) {
    int result = 0;
    double value = 0.0;
    while (result != 1) {
        if (prompt != NULL) {
            printf("%s", prompt);
        }
        result = scanf("%lf", &value);
        clear_input_buffer();
        if (result != 1) {
            printf("[HATA] Lütfen geçerli bir sayı girin.\n");
        }
    }
    return value;
}

// Kullanıcıdan boşluk içerebilen metin satırını güvenli şekilde okuyan fonksiyon.
void ui_read_line(const char *prompt, char *buffer, const int max_length) {
    if (buffer == NULL || max_length <= 0) {
        return;
    }
    if (prompt != NULL) {
        printf("%s", prompt);
    }
    char *result = fgets(buffer, max_length, stdin);
    if (result == NULL) {
        buffer[0] = '\0';
        return;
    } else {
        char *newLine = strchr(buffer, '\n');
        if (newLine != NULL) {
            *newLine = '\0';
        } else {
            clear_input_buffer();
        }
    }
}
