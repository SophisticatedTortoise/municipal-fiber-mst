#ifndef GRAPH_H
#define GRAPH_H

#define MAX_BUILDING_NAME 64

// UYARI KODLARI - FONKSİYONLARDAN SONRA RETURNLENECEK KODLAR -
// Graph.c dosyasında olan fonksiyonlar çalışırken hataları printlerse arayüzü bozacağından dolayı,
// sonradan ekleyeceğim graph_print_messages fonksiyonunda kafa karışıklığı yaratmasın diye her return kodunu defineladım.

#define SUC_FUNCTION         1  // Başarılı işlem
#define ERR_NULL           (-1) // Graph veya isim NULL (Boş) hatası.
#define ERR_MEM            (-2) // Bellek hatası.
#define ERR_INVALID_ID     (-3) // Geçersiz bina ID'si hatası.
#define ERR_SELF_LOOP      (-4) // Bir bina kendine bağlanmış. (u=v) hatası.
#define ERR_INVALID_COST   (-5) // Maliyet geçersiz hatası.
#define ERR_EDGE_EXISTS    (-6) // Varolan hat hatası.
#define ERR_NOT_FOUND      (-7) // Hat bulunamadı hatası.

typedef struct {
    char name[MAX_BUILDING_NAME];
} Building;

typedef struct {
    int u;        // Başlangıç bina ID'si (0 ... building_count - 1)
    int v;        // Bitiş bina ID'si (0 ... building_count - 1)
    double cost;  // Hat kurulum maliyeti (TL)
} Edge;

typedef struct {
    Building *buildings;
    int building_count;
    int building_capacity;

    Edge *edges;
    int edge_count;
    int edge_capacity;
} Graph;

// Graf temel fonksiyonları
int graph_init(Graph *g);
int graph_free(Graph *g);
int graph_reset(Graph *g);

//Bina işlemleri
int graph_add_building(Graph *g, const char *name);
int graph_remove_building(Graph *g, int building_id);

//Fiber hat - Edge işlemleri
int graph_add_edge(Graph *g, int u, int v, double cost);
int graph_remove_edge(Graph *g, int u, int v);
int graph_edge_exists(const Graph *g, int u, int v);

// Maliyet hesaplama
double graph_total_cost(const Graph *g);

#endif