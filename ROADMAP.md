# Proje #106: Belediye Fiber-Optik Ağı MST Optimizasyon Sistemi

**Dil:** C

**Temel Veri Yapısı / Algoritma:** Yönsüz Ağırlıklı Graf (Undirected Weighted Graph) + Kruskal Algoritması (Union-Find ile)

## 1. Proje Mimarisi ve Dosya Yapısı

Kodun okunabilirliğini artırmak ve hata ayıklamayı kolaylaştırmak için projeyi sorumluluklarına göre modüllere ayır:

* **`graph.h` / `graph.c` (Çekirdek Veri Yapısı):** Binaların, fiber hatlarının ve ana graf yapısının tanımları; ekleme, silme, arama, doğrulama ve sıfırlama işlemleri.

* **`mst.h` / `mst.c` (Algoritma ve Hesaplama):** Union-Find (Disjoint Set) yapısı, Kruskal algoritması, bağlantılılık (connectivity) kontrolü, toplam maliyet ve tasarruf yüzdesi hesaplamaları.

* **`ui.h` / `ui.c` (Kullanıcı Arayüzü):** Ekran temizleme, üstteki canlı durum panelini (`[MEVCUT AĞ DURUMU]`) çizdirme, ana/alt menüleri gösterme ve güvenli kullanıcı girdisi alma.

* **`scenarios.h` / `scenarios.c` (Senaryo ve Benchmark):** Hazır belediye senaryosunu yükleme, rastgele bağlantılı graf üretme ve algoritma çalışma süresi ölçümü.

* **`main.c` (Giriş Noktası):** Ana `while` döngüsü ve `switch-case` ile menü yönlendirmeleri.

## 2. Veri Yapısı Tasarım Kararları

Koda başlamadan önce şu 3 temel kararı netleştir:

1. **Graf Temsili (Edge List):** Arayüzde binalar ve hatlar ayrı listeler halinde gösterildiği ve Kruskal algoritması doğrudan kenarları (hatları) sıraladığı için **Kenar Listesi (Edge List)** yaklaşımı en temiz çözümdür.

2. **Bellek Yönetimi:** 6. seçenekteki performans testinde yüzlerce bina ve binlerce hat üretileceği için sabit boyutlu diziler yerine dinamik bellek (`malloc` / `realloc` / `free`) kullanarak kapasiteyi gerektiğinde büyüt.

3. **Bina Silme Stratejisi:** Bir bina silindiğinde ona bağlı tüm hatlar da silinmelidir. Bunun için iki yöntemden birini seç:

   * *Yöntem (İndeks Kaydırma):* Binayı diziden sil, sonraki binaları sola kaydır ve tüm hatlardaki `kaynak` / `hedef` ID'lerini güncelle.

## 3. Adım Adım Geliştirme Yol Haritası (Roadmap)

### Faz 1: Çekirdek Veri Yapısı (CRUD İşlemleri)

**Hedef:** Arayüz olmadan arka planda çalışan, hatasız bir graf motoru kurmak.

* [X] **Veri Modelleri:**

  * `Building` (ID, İsim, Aktiflik Durumu)

  * `Edge` (Kaynak Bina ID, Hedef Bina ID, Maliyet)

  * `Graph` (Bina dizisi, bina sayısı/kapasitesi, hat dizisi, hat sayısı/kapasitesi)

* [X] **Graf Başlatma ve Sıfırlama:** Belleği güvenli şekilde ayırıp serbest bırakan (`init` ve `reset/free`) fonksiyonları yaz.

* [X] **Bina Ekleme:** Boş isim kontrolü yap, otomatik ID ata.

* [X] **Fiber Hattı Ekleme:**

  * Girilen iki bina ID'sinin mevcut ve aktif olduğunu doğrula.

  * Bir binanın kendisine hat çekilmesini (self-loop) engelle.

  * Aynı iki bina arasına zaten hat eklenmişse (yönsüz olduğu için `A-B` ile `B-A` aynıdır) tekrar eklenmesini engelle veya kullanıcıya maliyet güncelleme seçeneği sun.

  * Maliyetin $0$'dan büyük olmasını zorunlu tut.

* [X] **Silme İşlemleri:**

  * Hat silme: İki bina ID'sine veya hat indeksine göre listeden çıkar.

  * Bina silme: Binayı pasif/silinmiş yap ve bu binayı içeren tüm hatları listeden temizle.

### Faz 2: Canlı Dashboard ve Menü Sistemi

**Hedef:** İstediğin üstte durum paneli, altta işlem menüsü olan akıcı terminal deneyimini oluşturmak.

* [X] **Ekran Yenileme:** İşletim sistemine uygun ekran temizleme fonksiyonu ekle.

* [X] **Üst Panel (`[MEVCUT AĞ DURUMU]`):**

  * Aktif bina sayısını ve toplam olası hat sayısını başlıkta göster.

  * Binaları `[ID] Bina Adı` formatında listele.

  * Hatları `(ID1) Bina1 <---> (ID2) Bina2 : Maliyet TL` formatında hizalı şekilde listele.

  * *Büyük Ağ Koruması:* Bina sayısı belirli bir eşiği (örneğin 15) geçerse ekranın taşmaması için listeyi gizleyip sadece özet istatistik göster.

* [ ] **Güvenli Girdi (Input Validation):**

  * Sayı beklenen yerde harf girilirse sonsuz döngüye girmeyi önleyen girdi temizleme mekanizması kur.

  * Bina isimlerinde boşluk olabileceği için (örn. "Belediye Binası") satır bazlı okuma yap.

* [X] **Alt Menüler:**

  * [x] `1. Ekle` -> Alt menü: (1) Bina Ekle, (2) Fiber Hattı Ekle, (0) Ana Menü

  * [X] `2. Sil` -> Alt menü: (1) Bina Sil, (2) Fiber Hattı Sil, (0) Ana Menü

### Faz 3: MST Algoritması ve Maliyet Analizi

**Hedef:** Ödevin temel çıktıları olan seçilen hatları, toplam kurulum maliyetini ve tasarruf yüzdesini hesaplamak.

* [ ] **Union-Find (Disjoint Set) Modülü:**

  * `find` fonksiyonunu *Path Compression* ile kur.

  * `union` fonksiyonunu *Union by Rank* ile kur.

* [ ] **Kruskal Algoritması:**

  * Orijinal hat listesini bozmamak için geçici bir kopyasını oluştur.

  * Kopya listeyi maliyete göre küçükten büyüğe sırala.

  * Her hat için iki binanın köklerini kontrol et; farklı kümelerdeyseler hattı MST sonucuna ekle ve kümeleri birleştir.

  * Seçilen hat sayısı `(Aktif Bina Sayısı - 1)` olduğunda döngüyü erken bitir.

* [ ] **Bağlantılılık (Connectivity) Kontrolü:**

  * Algoritma bittiğinde seçilen hat sayısı `(Aktif Bina Sayısı - 1)` değerinden küçükse graf bağlantısızdır. Kullanıcıya izole binalar olduğunu ve tam bir MST kurulamadığını bildir.

* [ ] **Maliyet ve Tasarruf Hesabı:**

  * Tüm olası hatların toplam maliyeti: $M_{\text{toplam}}$

  * MST'de seçilen hatların toplam maliyeti: $M_{\text{mst}}$

  * Tasarruf Tutarı: $M_{\text{tasarruf}} = M_{\text{toplam}} - M_{\text{mst}}$

  * Tasarruf Yüzdesi:

    $$
    \text{Tasarruf (\%)} = \left( \frac{M_{\text{toplam}} - M_{\text{mst}}}{M_{\text{toplam}}} \right) \times 100
    $$

* [ ] **Sonuç Raporu Ekranı:** Seçilen fiber hatlarını, toplam kurulum maliyetini, kurtarılan tutarı ve tasarruf yüzdesini düzenli bir tablo olarak bas.

### Faz 4: Hazır Senaryo ve Performans Testi (Benchmark)

**Hedef:** Sunum ve test aşamasını hızlandırmak, algoritmanın ölçeklenebilirliğini kanıtlamak.

* [ ] **Seçenek 5 (Rastgele Belediye Senaryosu):**

  * Kullanıcıdan hedef bina sayısı ( $V$ ) ve hat sayısı ( $E$ ) al.

  * Eğer input girilmezse 10-15 arası bina ve ona göre rastele bir hat sayısı ver.
    
  * *Kısıt Kontrolü:* $E$ değeri en az $V - 1$ (bağlantılı olması için) ve en fazla $\frac{V(V-1)}{2}$ (tam graf limiti) olmalıdır.
    
  * **Bağlantılı Rastgele Graf Üretimi:** Önce her yeni binayı rastgele bir önceki binaya bağlayarak garantili bir iskelet (spanning tree) oluştur, ardından kalan ekstra hatları rastgele çiftler arasında üret.

  * **Zaman Ölçümü:** Sadece MST algoritmasının başlangıç ve bitişi arasındaki süreyi ölçüp milisaniye cinsinden ekrana yazdır.



## 4. Test ve Uç Durumlar (Edge Cases) Kontrol Listesi

Projeyi teslim etmeden önce şu senaryoların programını çökertmediğinden emin ol:

* [ ] **Boş Ağ:** 0 bina varken "MST Hesapla" seçildiğinde uygun uyarı veriyor mu?

* [ ] **Tek Bina:** 1 bina ve 0 hat varken MST maliyeti 0 ve bölme hatası (`0/0` NaN) olmadan çalışıyor mu?

* [ ] **Kopuk (Disconnected) Ağ:** 4 bina var ama 3. bina hiçbir yere bağlı değilse bunu tespit edip uyarıyor mu?

* [ ] **Aynı Maliyetli Hatlar:** Birden fazla hattın maliyeti eşitse algoritma sorunsuz bir geçerli MST seçiyor mu?

* [ ] **Bina Silme Sonrası MST:** Ortadaki bir binayı sildikten sonra kalan ağda MST doğru hesaplanıyor mu?

* [ ] **Bellek Sızıntısı (Memory Leak):** Ağı birkaç kez sıfırlayıp yeniden yüklediğinde veya programdan çıkarken ayrılan tüm dinamik bellekler serbest bırakılıyor mu?

## 5. Akademik Dürüstlük ve Yapay Zeka Kullanım Beyanı

Bu dönem ödevi kapsamında yapay zeka araçlarından (Gemini) **yalnızca proje planlama, sistem mimarisi tasarımı, modül yapısının belirlenmesi ve test edilecek uç durumların (edge cases) listelenmesi** aşamalarında fikir alışverişi amacıyla faydalanılmıştır.

Projenin C programlama dili ile gerçekleştirilen tüm kaynak kodları, veri yapılarının implementasyonu, algoritma yazımı ve hata ayıklama (debugging) süreçleri **tamamen öğrenci tarafından özgün olarak geliştirilmiştir**; yapay zekadan herhangi bir kod üretimi talep edilmemiş ve alınmamıştır.
