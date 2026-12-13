#include "ui.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// UTF-8 metindeki görünür karakter sayısını döndürür (Türkçe harflerde sütun kaymasını önler).
static int utf8_strlen(const char *s) {
    int count = 0;
    while (*s) {
        if (((unsigned char) *s & 0xC0) != 0x80) {
            count++;
        }
        s++;
    }
    return count;
}

// UTF-8 metnin ilk max_chars karakterini çok baytlı harfleri bölmeden yazdırır.
static void utf8_print_n(const char *s, int max_chars) {
    int printed = 0;
    const unsigned char *p = (const unsigned char *) s;
    while (*p && printed < max_chars) {
        putchar(*p++);
        while ((*p & 0xC0) == 0x80) {
            putchar(*p++);
        }
        printed++;
    }
}

// "(id) Bina Adı" hücresini renkli, sabit genişlikli ve taşma korumalı yazdırır.
static void ui_print_building_cell(int id, const char *name, int width) {
    if (name == NULL) name = "";

    char id_buf[16];
    const int id_len = snprintf(id_buf, sizeof(id_buf), "(%d)", id);
    const int name_len = utf8_strlen(name);
    const int max_name = width - id_len - 1;

    printf(UI_KEY "%s " UI_TEXT, id_buf);

    if (name_len <= max_name) {
        printf("%s" COLOR_RESET "%*s", name, max_name - name_len, "");
    } else if (max_name > 3) {
        utf8_print_n(name, max_name - 3);
        printf("..." COLOR_RESET);
    } else if (max_name > 0) {
        utf8_print_n(name, max_name);
        printf(COLOR_RESET);
    } else {
        printf(COLOR_RESET);
    }
}

// Standart inputta kalan fazla karakterleri satır sonuna kadar temizleme fonksiyonu.
static void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != EOF && c != '\n') {
    }
}

//├───────────────────────────────┤ EKRAN KONTROLÜ FONKSİYONLARI ├───────────────────────────────┤

// İşletim sistemine uygun komutu çalıştırarak terminal ekranını temizleme fonksiyonu.
void ui_clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Kullanıcının ekrandaki bilgiyi okuyabilmesi için Enter tuşuna basmasını bekleten fonksiyon.
void ui_wait_enter(void) {
    printf(UI_MUTED "Devam etmek için Enter'a basın." COLOR_RESET);
    clear_input_buffer();
}

//├───────────────────────────────┤ DASHBOARD, DURUM MESAJI VE ANA MENÜ FONKSİYONLARI ├───────────────────────────────┤

// Mevcut ağın özet istatistiklerini, binalarını ve fiber hatlarını üst panelde listeleyen fonksiyon.
void ui_draw_dashboard(const Graph *g) {
    if (g == NULL) {
        printf(COLOR_RED "[HATA] Geçersiz veya boş veri (NULL)." COLOR_RESET "\n");
        return;
    }
    int max_edge_count = (g->building_count * (g->building_count - 1)) / 2;
    printf(
        UI_BORDER "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━ " UI_TITLE "MEVCUT AĞ DURUMU" COLOR_RESET UI_BORDER
        " ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" COLOR_RESET "\n");
    printf(UI_SUBHEAD "Binalar: " UI_VALUE "%d" COLOR_RESET UI_BORDER " │ ", g->building_count);
    printf(UI_SUBHEAD "Hatlar: " UI_VALUE "%d/%d" COLOR_RESET UI_BORDER " │ ", g->edge_count, max_edge_count);
    printf(UI_SUBHEAD "Toplam Maliyet: " UI_VALUE "%.2f TL" COLOR_RESET "\n", graph_total_cost(g));
    printf(
        UI_BORDER "──────────────────────────────────────────────────────────────────────────────────────────"
        COLOR_RESET "\n");

    const int building_limit = (g->building_count > UI_MAX_DISPLAY_BUILDINGS && g->building_count > 5)
                                   ? 5
                                   : g->building_count;
    const int edge_limit = (g->edge_count > UI_MAX_DISPLAY_EDGES && g->edge_count > 5) ? 5 : g->edge_count;

    printf(UI_SUBHEAD "Binalar:" COLOR_RESET "\n");
    if (g->building_count <= 0) {
        printf(UI_MUTED "Henüz eklenmiş bir bina yok!" COLOR_RESET "\n");
    } else {
        for (int i = 0; i < building_limit; i += 2) {
            char id_buf[16];
            int id_len = snprintf(id_buf, sizeof(id_buf), "[%d]", i);
            int visible_len = 2 + id_len + 1 + utf8_strlen(g->buildings[i].name);
            printf("  " UI_KEY "%s" COLOR_RESET UI_TEXT " %s" COLOR_RESET, id_buf, g->buildings[i].name);
            if (i + 1 < building_limit) {
                const int col_width = 45;
                int pad = col_width - visible_len;
                if (pad < 2) pad = 2; // Çok uzun isimde bile iki sütun birbirine yapışmasın
                printf("%*s" UI_KEY "[%d]" COLOR_RESET UI_TEXT " %s" COLOR_RESET, pad, "", i + 1,
                       g->buildings[i + 1].name);
            }
            printf("\n");
        }
        if (g->building_count > building_limit) {
            printf("  " UI_MUTED "... ve %d bina daha (toplam %d bina)" COLOR_RESET "\n",
                   g->building_count - building_limit, g->building_count);
        }
    }
    printf("\n" UI_SUBHEAD "Fiber Hatlar:" COLOR_RESET "\n");
    if (g->edge_count <= 0) {
        printf(UI_MUTED "Henüz eklenmiş bir hat yok!" COLOR_RESET "\n");
    } else {
        printf(
            UI_SUBHEAD "%-36s" UI_BORDER " │ " UI_SUBHEAD "%-36s" UI_BORDER " │ " UI_SUBHEAD "Maliyet (TL)" COLOR_RESET
            "\n", "Kaynak Bina", "Hedef Bina");
        printf(
            UI_BORDER "─────────────────────────────────────┼──────────────────────────────────────┼─────────────"
            COLOR_RESET "\n");
        for (int i = 0; i < edge_limit; i++) {
            const Edge e = g->edges[i];
            ui_print_building_cell(e.u, g->buildings[e.u].name, 36);
            printf(UI_BORDER " │ " COLOR_RESET);
            ui_print_building_cell(e.v, g->buildings[e.v].name, 36);
            printf(UI_BORDER " │ " UI_VALUE "%9.2f TL" COLOR_RESET "\n", e.cost);
        }
        if (g->edge_count > edge_limit) {
            printf(UI_MUTED "... ve %d hat daha (toplam %d hat)" COLOR_RESET "\n",
                   g->edge_count - edge_limit, g->edge_count);
        }
    }
    printf(
        UI_BORDER "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
        COLOR_RESET "\n");
}

// İşlem sonucuna karşılık gelen başarı veya hata mesajını ekrana yazdırma fonksiyonu.
void ui_print_status(int status_code) {
    if (status_code == UI_STATUS_NONE) return;
    switch (status_code) {
        case SUC_FUNCTION:
            printf(COLOR_GREEN "[BAŞARILI] İşlem başarıyla tamamlandı." COLOR_RESET "\n");
            break;
        case UI_SUC_BUILDING_ADDED:
            printf(COLOR_GREEN "[BAŞARILI] Yeni bina eklendi." COLOR_RESET "\n");
            break;
        case UI_SUC_BUILDING_REMOVED:
            printf(COLOR_GREEN "[BAŞARILI] Bina ve bağlı hatları silindi." COLOR_RESET "\n");
            break;
        case UI_SUC_EDGE_ADDED:
            printf(COLOR_GREEN "[BAŞARILI] Fiber hat eklendi." COLOR_RESET "\n");
            break;
        case UI_SUC_EDGE_REMOVED:
            printf(COLOR_GREEN "[BAŞARILI] Fiber hat silindi." COLOR_RESET "\n");
            break;
        case UI_SUC_GRAPH_RESET:
            printf(COLOR_GREEN "[BAŞARILI] Ağ tamamen sıfırlandı." COLOR_RESET "\n");
            break;
        case UI_SUC_RANDOM_GENERATED:
            printf(COLOR_GREEN "[BAŞARILI] Rastgele belediye fiber ağı oluşturuldu." COLOR_RESET "\n");
            break;
        case UI_ERR_INVALID_CHOICE:
            printf(COLOR_RED "[HATA] Geçersiz menü seçimi." COLOR_RESET "\n");
            break;
        case UI_ERR_MIN_BUILDINGS:
            printf(COLOR_RED "[HATA] Fiber hat eklemek için en az 2 bina gereklidir." COLOR_RESET "\n");
            break;
        case UI_ERR_NO_BUILDINGS:
            printf(COLOR_RED "[HATA] Silinecek bina bulunmuyor." COLOR_RESET "\n");
            break;
        case UI_ERR_NO_EDGES:
            printf(COLOR_RED "[HATA] Silinecek fiber hat bulunmuyor." COLOR_RESET "\n");
            break;
        case UI_INFO_GRAPH_EMPTY:
            printf(COLOR_CYAN "[BİLGİ] Ağ zaten boş, sıfırlanacak veri yok." COLOR_RESET "\n");
            break;
        case ERR_NULL:
            printf(COLOR_RED "[HATA] Geçersiz veya boş veri (NULL)." COLOR_RESET "\n");
            break;
        case ERR_MEM:
            printf(COLOR_RED "[HATA] Bellek tahsis edilemedi." COLOR_RESET "\n");
            break;
        case ERR_INVALID_ID:
            printf(COLOR_RED "[HATA] Geçersiz bina ID'si." COLOR_RESET "\n");
            break;
        case ERR_SELF_LOOP:
            printf(COLOR_RED "[HATA] Bir bina kendisine bağlanamaz." COLOR_RESET "\n");
            break;
        case ERR_INVALID_COST:
            printf(COLOR_RED "[HATA] Maliyet 0'dan büyük ve en fazla %.2f TL olmalıdır." COLOR_RESET "\n",
                   MAX_EDGE_COST);
            break;
        case ERR_EDGE_EXISTS:
            printf(COLOR_RED "[HATA] Bu iki bina arasında zaten bir hat var." COLOR_RESET "\n");
            break;
        case ERR_NOT_FOUND:
            printf(COLOR_RED "[HATA] Aranan bina veya hat bulunamadı." COLOR_RESET "\n");
            break;
        case ERR_MST_MIN_BUILDINGS:
            printf(COLOR_RED "[HATA] MST hesaplamak için minimum 2 bina gerekir." COLOR_RESET "\n");
            break;
        case ERR_MST_NO_EDGES:
            printf(COLOR_RED "[HATA] MST hesaplamak için en az 1 fiber hat gerekir." COLOR_RESET "\n");
            break;
        case ERR_MAX_BUILDINGS:
            printf(COLOR_RED "[HATA] Maksimum bina sayısı (%d) aşıldı." COLOR_RESET "\n", MAX_RANDOM_BUILDINGS);
            break;
        case ERR_MAX_EDGES:
            printf(
                COLOR_RED "[HATA] Girilen hat sayısı bu ağ için izin verilen maksimum sınırı aşıyor." COLOR_RESET "\n");
            break;
        case ERR_COST_MAX:
            printf(COLOR_RED "[HATA] Maksimum maliyet, minimum maliyetten büyük olmalıdır." COLOR_RESET "\n");
            break;
        case ERR_MIN_BUILDINGS:
            printf(COLOR_RED "[HATA] Rastgele ağ oluşturmak için en az 2 bina gereklidir." COLOR_RESET "\n");
            break;
        case ERR_NO_EDGES:
            printf(COLOR_RED "[HATA] Rastgele ağ oluşturmak için en az 1 fiber hat gereklidir." COLOR_RESET "\n");
            break;
        default:
            printf(COLOR_RED "[HATA] Bilinmeyen işlem durumu." COLOR_RESET "\n");
            break;
    }
}

// Ana menü seçeneklerini ekrana yazdırma fonksiyonu.
void ui_print_main_menu(void) {
    printf(
        "\n" UI_BORDER "──────────────────────────────────────── " UI_TITLE "ANA MENÜ" COLOR_RESET UI_BORDER
        " ────────────────────────────────────────" COLOR_RESET "\n");
    printf("  " UI_KEY "[1]" COLOR_RESET UI_TEXT " Ekle (Bina / Hat)" COLOR_RESET "\n");
    printf("  " UI_KEY "[2]" COLOR_RESET UI_TEXT " Sil (Bina / Hat)" COLOR_RESET "\n");
    printf("  " UI_KEY "[3]" COLOR_RESET UI_TEXT " Rastgele Ağ Üret" COLOR_RESET "\n");
    printf("  " UI_KEY "[4]" COLOR_RESET UI_TEXT " MST Hesapla (Ağı Optimize Et)" COLOR_RESET "\n");
    printf("  " UI_KEY "[5]" COLOR_RESET UI_TEXT " Ağı Sıfırla" COLOR_RESET "\n");
    printf("  " UI_MUTED "[0] Çıkış" COLOR_RESET "\n");
    printf(
        UI_BORDER "──────────────────────────────────────────────────────────────────────────────────────────"
        COLOR_RESET "\n");
}

// Hesaplanan Kruskal MST sonucunu, maliyet tasarrufunu ve seçilen hatları ekrana yazdıran fonksiyon.
void ui_draw_mst_report(const Graph *g, const MSTResult *res) {
    if (g == NULL || res == NULL) return;
    char p[4];
    if (res->is_connected) {
        strcpy(p, "MST");
    } else {
        strcpy(p, "MSF");
    }
    ui_clear_screen();
    printf(
        UI_BORDER "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━ " UI_TITLE "KRUSKAL MST SONUÇ RAPORU" COLOR_RESET UI_BORDER
        " ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" COLOR_RESET "\n");
    printf(UI_SUBHEAD "Bağlantı Durumu: " COLOR_RESET);
    if (res->is_connected == true) {
        printf(COLOR_GREEN "TAM BAĞLI (Tek Ağ)" COLOR_RESET "\n");
    } else {
        printf(UI_TEXT "KOPUK (%d bağımsız küme)" COLOR_RESET "\n", res->component_count);
        printf(
            COLOR_YELLOW
            "[UYARI] Ağda bağlantısız binalar var; bağlı kümeler için\n        en düşük maliyetli orman (MSF) hesaplandı."
            COLOR_RESET "\n");
    }
    printf(
        UI_BORDER "──────────────────────────────────────────────────────────────────────────────────────────"
        COLOR_RESET "\n");
    printf(UI_SUBHEAD "Maliyet ve Performans Özeti:" COLOR_RESET "\n");
    printf("  " UI_KEY "Orijinal Ağ Maliyeti   : " COLOR_RESET UI_TEXT "%.2f TL" COLOR_RESET "\n", res->original_cost);
    printf("  " UI_KEY "Optimize (%s) Maliyet : " COLOR_RESET UI_TEXT "%.2f TL" COLOR_RESET "\n", p, res->mst_cost);
    printf("  " UI_KEY "Toplam Tasarruf        : " COLOR_RESET UI_TEXT "%.2f TL (%.2f%%)" COLOR_RESET "\n",
           res->savings_amount, res->savings_percentage);
    printf("  " UI_KEY "Seçilen Hat Sayısı     : " COLOR_RESET UI_TEXT "%d / %d hat" COLOR_RESET "\n", res->edge_count,
           g->edge_count);
    printf("  " UI_KEY "Hesaplama Süresi       : " COLOR_RESET UI_TEXT "%.3f ms" COLOR_RESET "\n", res->elapsed_time);
    printf(
        UI_BORDER "──────────────────────────────────────────────────────────────────────────────────────────"
        COLOR_RESET "\n");
    printf(UI_SUBHEAD "Seçilen Fiber Hatlar (En düşük maliyetli):" COLOR_RESET "\n");
    printf(
        UI_SUBHEAD "%-36s" UI_BORDER " │ " UI_SUBHEAD "%-36s" UI_BORDER " │ " UI_SUBHEAD "Maliyet (TL)" COLOR_RESET
        "\n", "Kaynak Bina", "Hedef Bina");
    printf(
        UI_BORDER "─────────────────────────────────────┼──────────────────────────────────────┼─────────────"
        COLOR_RESET "\n");
    int mst_limit = res->edge_count;
    if (res->edge_count > UI_MAX_DISPLAY_EDGES && res->edge_count > 5) {
        mst_limit = 5;
    }
    for (int i = 0; i < mst_limit; i++) {
        const Edge e = res->edges[i];
        ui_print_building_cell(e.u, g->buildings[e.u].name, 36);
        printf(UI_BORDER " │ " COLOR_RESET);
        ui_print_building_cell(e.v, g->buildings[e.v].name, 36);
        printf(UI_BORDER " │ " UI_VALUE "%9.2f TL" COLOR_RESET "\n", e.cost);
    }
    if (res->edge_count > mst_limit) {
        printf(UI_MUTED "... ve %d hat daha (toplam %d hat)" COLOR_RESET "\n", res->edge_count - mst_limit,
               res->edge_count);
    }
    printf(
        UI_BORDER "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
        COLOR_RESET "\n");
    ui_wait_enter();
}

//├───────────────────────────────┤ ALT MENÜ YARDIMCI FONKSİYONLARI ├───────────────────────────────┤

// Bina ve fiber hat ekleme alt menüsünü yöneten fonksiyon.
void ui_handle_add_menu(Graph *g) {
    if (g == NULL) {
        printf(COLOR_RED "[HATA] Geçersiz veya boş veri (NULL)." COLOR_RESET "\n");
        return;
    }
    int status_code = UI_STATUS_NONE;
    int choice = -1;
    while (choice != 0) {
        ui_clear_screen();
        ui_draw_dashboard(g);
        ui_print_status(status_code);
        printf(
            "\n" UI_BORDER "───────────────────────────────────── " UI_TITLE "EKLEME MENÜSÜ" COLOR_RESET UI_BORDER
            " ──────────────────────────────────────" COLOR_RESET "\n");
        printf("  " UI_KEY "[1]" COLOR_RESET UI_TEXT " Bina Ekle" COLOR_RESET "\n");
        printf("  " UI_KEY "[2]" COLOR_RESET UI_TEXT " Fiber Hat Ekle" COLOR_RESET "\n");
        printf("  " UI_MUTED "[0] Ana Menüye Dön" COLOR_RESET "\n");
        printf(
            UI_BORDER "──────────────────────────────────────────────────────────────────────────────────────────"
            COLOR_RESET "\n");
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
                if (g->building_count < 2) {
                    status_code = UI_ERR_MIN_BUILDINGS;
                    break;
                }
                const int u = ui_read_int("1. Bina ID: ");
                const int v = ui_read_int("2. Bina ID: ");
                char prompt[64];
                snprintf(prompt, sizeof(prompt), "Maliyet (TL | maks %.2f): ", MAX_EDGE_COST);
                const double cost = ui_read_double(prompt);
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
        printf(COLOR_RED "[HATA] Geçersiz veya boş veri (NULL)." COLOR_RESET "\n");
        return;
    }
    int status_code = UI_STATUS_NONE;
    int choice = -1;
    while (choice != 0) {
        ui_clear_screen();
        ui_draw_dashboard(g);
        ui_print_status(status_code);
        printf(
            "\n" UI_BORDER "────────────────────────────────────── " UI_TITLE "SİLME MENÜSÜ" COLOR_RESET UI_BORDER
            " ──────────────────────────────────────" COLOR_RESET "\n");
        printf("  " UI_KEY "[1]" COLOR_RESET UI_TEXT " Bina Sil" COLOR_RESET "\n");
        printf("  " UI_KEY "[2]" COLOR_RESET UI_TEXT " Fiber Hat Sil" COLOR_RESET "\n");
        printf("  " UI_MUTED "[0] Ana Menüye Dön" COLOR_RESET "\n");
        printf(
            UI_BORDER "──────────────────────────────────────────────────────────────────────────────────────────"
            COLOR_RESET "\n");
        choice = ui_read_int("Seçiminiz: ");
        switch (choice) {
            case 1: {
                if (g->building_count <= 0) {
                    status_code = UI_ERR_NO_BUILDINGS;
                    break;
                }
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
                if (g->edge_count <= 0) {
                    status_code = UI_ERR_NO_EDGES;
                    break;
                }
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
            printf(UI_TITLE "%s" COLOR_RESET, prompt);
        }
        result = scanf("%d", &value);
        clear_input_buffer();
        if (result != 1) {
            printf(COLOR_RED "[HATA] Lütfen geçerli bir tam sayı girin." COLOR_RESET "\n");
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
            printf(UI_TITLE "%s" COLOR_RESET, prompt);
        }
        result = scanf("%lf", &value);
        clear_input_buffer();
        if (result != 1) {
            printf(COLOR_RED "[HATA] Lütfen geçerli bir sayı girin." COLOR_RESET "\n");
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
        printf(UI_TITLE "%s" COLOR_RESET, prompt);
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

// Kullanıcıdan parametreleri alarak rastgele belediye fiber ağı üretimini yöneten fonksiyon.
int ui_handle_random_generate(Graph *g) {
    if (g == NULL) return ERR_NULL;

    if (g->building_count > 0) {
        char answer[8];
        int confirmed = -1;
        while (confirmed == -1) {
            ui_read_line(
                COLOR_CYAN "[BİLGİ]" COLOR_RESET
                " Mevcut ağ silinip yerine rastgele ağ oluşturulacak, onaylıyor musunuz? (E: Evet, H: Hayır): ", answer,
                8);
            if ((answer[0] == 'E' || answer[0] == 'e') && answer[1] == '\0') confirmed = 1;
            else if ((answer[0] == 'H' || answer[0] == 'h') && answer[1] == '\0') confirmed = 0;
            else printf(COLOR_CYAN "[BİLGİ]" COLOR_RESET " Lütfen sadece 'E' veya 'H' girin.\n");
        }
        if (confirmed == 0) {
            return UI_STATUS_NONE;
        }
    }
    char prompt[128];
    snprintf(prompt, sizeof(prompt), "Bina sayısı (2 - %d): ", MAX_RANDOM_BUILDINGS);
    const int building_count = ui_read_int(prompt);

    if (building_count < 2) return ERR_MIN_BUILDINGS;
    if (building_count > MAX_RANDOM_BUILDINGS) return ERR_MAX_BUILDINGS;

    int max_edges = (building_count * (building_count - 1)) / 2;

    if (max_edges > MAX_RANDOM_EDGES) max_edges = MAX_RANDOM_EDGES;

    snprintf(prompt, sizeof(prompt), "Fiber hat sayısı (1 - %d | tam bağlı min %d): ", max_edges, building_count - 1);
    const int edge_count = ui_read_int(prompt);

    if (edge_count <= 0) return ERR_NO_EDGES;
    if (edge_count > max_edges) return ERR_MAX_EDGES;

    snprintf(prompt, sizeof(prompt), "Minimum maliyet (TL | 1 - %.2f): ", MAX_EDGE_COST);
    const double min_cost = ui_read_double(prompt);
    if (min_cost <= 0 || min_cost >= MAX_EDGE_COST) return ERR_INVALID_COST;

    snprintf(prompt, sizeof(prompt), "Maksimum maliyet (TL | maks %.2f): ", MAX_EDGE_COST);
    const double max_cost = ui_read_double(prompt);
    if (max_cost > MAX_EDGE_COST) return ERR_INVALID_COST;
    if (min_cost >= max_cost) return ERR_COST_MAX;

    const int result = graph_generate_random(g, building_count, edge_count, min_cost, max_cost);

    if (result == SUC_FUNCTION) return UI_SUC_RANDOM_GENERATED;

    return result;
}
