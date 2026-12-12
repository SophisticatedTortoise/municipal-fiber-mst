#include "graph.h"

#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 8  // Dinamik diziler için başlangıç kapasitesi

//├───────────────────────────────┤ GRAF TEMEL FONKSİYONLARI ├───────────────────────────────┤

// Graf yapısını başlangıç kapasitesiyle oluşturup boş olarak hazırlayan fonksiyon.
int graph_init(Graph *g) {
    if (g == NULL) return ERR_NULL;

    g->building_count = 0;
    g->edge_count = 0;
    g->building_capacity = INITIAL_CAPACITY;
    g->edge_capacity = INITIAL_CAPACITY;

    g->buildings = malloc(g->building_capacity * sizeof(Building));
    if (g->buildings == NULL) {
        g->edges = NULL;
        g->building_capacity = 0;
        g->edge_capacity = 0;
        return ERR_MEM;
    }

    g->edges = malloc(g->edge_capacity * sizeof(Edge));
    if (g->edges == NULL) {
        // İkinci bellek tahsisi başarısız olursa ilk açılan alanı sızıntı olmaması için serbest bırak.
        free(g->buildings);
        g->buildings = NULL;
        g->building_capacity = 0;
        g->edge_capacity = 0;
        return ERR_MEM;
    }

    return SUC_FUNCTION;
}

// Graf için ayrılan tüm dinamik bellekleri serbest bırakıp alanları sıfırlayan fonksiyon.
int graph_free(Graph *g) {
    if (g == NULL) return ERR_NULL;

    free(g->buildings);
    g->buildings = NULL;
    free(g->edges);
    g->edges = NULL;
    g->building_count = 0;
    g->edge_count = 0;
    g->building_capacity = 0;
    g->edge_capacity = 0;
    return SUC_FUNCTION;
}

// Ayrılan belleği bozmadan sadece bina ve hat sayaçlarını sıfırlayan fonksiyon.
int graph_reset(Graph *g) {
    if (g == NULL) return ERR_NULL;

    g->building_count = 0;
    g->edge_count = 0;
    return SUC_FUNCTION;
}

//├───────────────────────────────┤ BİNA İŞLEMLERİ ├───────────────────────────────┤

// Grafa yeni bir bina ekleyen ve atanan bina ID'sini döndüren fonksiyon.
int graph_add_building(Graph *g, const char *name) {
    if (g == NULL || name == NULL || name[0] == '\0') return ERR_NULL;

    // Kapasite dolduysa diziyi iki katına çıkar.
    if (g->building_count == g->building_capacity) {
        int new_capacity;
        if (g->building_capacity == 0) {
            new_capacity = INITIAL_CAPACITY;
        } else {
            new_capacity = g->building_capacity * 2;
        }
        void *temp = realloc(g->buildings, new_capacity * sizeof(Building));
        if (temp == NULL) {
            return ERR_MEM;
        } else {
            g->buildings = temp;
            g->building_capacity = new_capacity;
        }
    }

    strcpy(g->buildings[g->building_count].name, name);
    int building_id = g->building_count;
    g->building_count++;
    return building_id;
}

// Belirtilen binayı ve ona bağlı tüm hatları silip sonraki bina ID'lerini kaydıran fonksiyon.
int graph_remove_building(Graph *g, int building_id) {
    if (g == NULL) return ERR_NULL;
    if (building_id < 0 || building_id >= g->building_count) return ERR_INVALID_ID;

    // Silinen binaya bağlı hatları sondaki hatla yer değiştirerek çıkar, diğer ID'leri 1 azalt.
    for (int i = 0; i != g->edge_count; i++) {
        if (g->edges[i].u == building_id || g->edges[i].v == building_id) {
            g->edges[i] = g->edges[g->edge_count - 1];
            g->edge_count--;
            i--; // Yerine gelen son elemanı da kontrol etmek için indeksi geri al.
        } else {
            if (g->edges[i].u > building_id) {
                g->edges[i].u--;
            }
            if (g->edges[i].v > building_id) {
                g->edges[i].v--;
            }
        }
    }

    // Silinen binadan sonraki binaları bir indeks sola kaydır.
    for (int i = building_id; i != g->building_count - 1; i++) {
        g->buildings[i] = g->buildings[i + 1];
    }
    g->building_count--;
    return SUC_FUNCTION;
}

//├───────────────────────────────┤ FİBER HAT İŞLEMLERİ ├───────────────────────────────┤

// İki bina arasında mevcut bir fiber hat olup olmadığını kontrol eden fonksiyon (yönsüz).
int graph_edge_exists(const Graph *g, int u, int v) {
    if (g == NULL) return ERR_NULL;

    for (int i = 0; i != g->edge_count; i++) {
        if ((g->edges[i].u == u && g->edges[i].v == v) || (g->edges[i].u == v && g->edges[i].v == u)) {
            return SUC_FUNCTION;
        }
    }
    return ERR_NOT_FOUND;
}

// İki bina arasına verilen maliyetle yeni bir fiber hat ekleyen fonksiyon.
int graph_add_edge(Graph *g, int u, int v, double cost) {
    if (g == NULL) return ERR_NULL;
    if (u < 0 || u >= g->building_count || v < 0 || v >= g->building_count) return ERR_INVALID_ID;
    if (u == v) return ERR_SELF_LOOP;
    if (cost <= 0) return ERR_INVALID_COST;
    if (graph_edge_exists(g, u, v) == SUC_FUNCTION) return ERR_EDGE_EXISTS;

    // Kapasite dolduysa hat dizisini iki katına çıkar.
    if (g->edge_count == g->edge_capacity) {
        int new_capacity;
        if (g->edge_capacity == 0) {
            new_capacity = INITIAL_CAPACITY;
        } else {
            new_capacity = g->edge_capacity * 2;
        }
        void *temp = realloc(g->edges, new_capacity * sizeof(Edge));
        if (temp == NULL) {
            return ERR_MEM;
        } else {
            g->edges = temp;
            g->edge_capacity = new_capacity;
        }
    }

    g->edges[g->edge_count].u = u;
    g->edges[g->edge_count].v = v;
    g->edges[g->edge_count].cost = cost;
    g->edge_count++;

    return SUC_FUNCTION;
}

// Verilen iki bina arasındaki fiber hattı silen fonksiyon.
int graph_remove_edge(Graph *g, int u, int v) {
    if (g == NULL) return ERR_NULL;
    if (u < 0 || u >= g->building_count || v < 0 || v >= g->building_count) return ERR_INVALID_ID;
    if (u == v) return ERR_SELF_LOOP;

    // Hat bulunduğunda sondaki elemanla yer değiştirerek O(1) silme uygula.
    for (int i = 0; i != g->edge_count; i++) {
        if ((g->edges[i].u == u && g->edges[i].v == v) || (g->edges[i].u == v && g->edges[i].v == u)) {
            g->edges[i] = g->edges[g->edge_count - 1];
            g->edge_count--;
            return SUC_FUNCTION;
        }
    }
    return ERR_NOT_FOUND;
}

//├───────────────────────────────┤ MALİYET HESAPLAMA ├───────────────────────────────┤

// Graftaki tüm fiber hatların toplam maliyetini hesaplayan fonksiyon.
double graph_total_cost(const Graph *g) {
    if (g == NULL) return ERR_NULL;

    double total = 0.0;
    for (int i = 0; i != g->edge_count; i++) {
        total += g->edges[i].cost;
    }
    return total;
}
