# Proje Geliştirme Özeti ve Durum Raporu
**Proje:** MATLAB App Designer & Simulink Tabanlı Dört Çubuk Mekanizması Kontrol Arayüzü

## 1. Projenin Amacı
Bu projenin amacı, Simulink (`p428_simulink.slx`) üzerinde çalışan ve fiziksel donanımı (Arduino üzerinden) kontrol eden bir kapalı çevrim (PID) motor kontrol sistemini, MATLAB App Designer ile hazırlanan kullanıcı dostu bir arayüzden (`p428_app.mlapp`) gerçek zamanlı olarak izlemek ve yönetmektir.

## 2. Şu Ana Kadar Yapılan Geliştirmeler

### A. Arayüz (GUI) Tasarımı
- **Kontrol Paneli:** Motoru başlatma (START), durdurma (STOP), hedef açı belirleme (SET), anlık PID (P, I, D) değerlerini güncelleme butonları ve giriş kutuları eklendi.
- **Donanım Kurulumu (Hardware Setup):** Arduino COM Portu (örn. COM3), Encoder pinleri (A ve B), Yön (DIR) ve PWM pinlerinin girileceği alanlar tasarlandı.
- **Canlı İzleme:** `current` (Anlık motor açısı), `Real`, `Error`, `Angle1`, `Angle2` değerlerini anlık göstermek üzere labeller (etiketler) eklendi. Sistem durumunu gösteren yeşil/kırmızı bir uyarı lambası (Lamp) konuldu.
- **Grafik Animasyon:** Mekanizmanın anlık durumunu görselleştirmek için arayüze UIAxes (Eksen) eklendi ve 360 derecelik bir Slider yerleştirildi.

### B. Kodlama ve Entegrasyon
- **Dört Çubuk Kinematiği (draw4bar):** Slider veya gerçek motor verisinden gelen açıyı (`theta2`) kullanarak mekanizmanın kollarının anlık pozisyonunu hesaplayan ve UIAxes üzerine çizen özel bir fonksiyon yazıldı (Matematiksel olarak `fsolve` kullanıldı).
- **Dijital İkiz (Digital Twin) Özelliği:** Gerçek donanımdan veya simülasyondan gelen encoder değerini okuyarak, çizimi motorla senkronize hareket ettirecek altyapı kuruldu.
- **Timer (Sayacı) Kullanımı:** Saniyede 5 kez (0.2 saniye aralıklarla) çalışan bir arka plan sayacı (timer) oluşturuldu. Bu sayede Simulink içerisindeki bloklardan (`RuntimeObject` kullanarak) canlı veriler arayüze aktarıldı.

## 3. Karşılaşılan Hatalar ve Çözümleri

1. **İsim Gölgeleme (Shadowing) Hatası:**
   - *Hata:* `p428.slx shadows it.`
   - *Çözüm:* App Designer dosyasının adı ile Simulink dosyasının adı aynı olduğu için MATLAB karışıklık yaşıyordu. Uygulama ismi `p428_app.mlapp`, Simulink modeli `p428_simulink.slx` olarak değiştirilerek çözüldü.

2. **Derivative Bloğu Sonsuzluk (Infinity) Hatası:**
   - *Hata:* `Derivative of state '1' in block ... is not finite.`
   - *Sebebi:* Hedef açı aniden 0'dan zıplayınca Simulink'in sürekli (continuous) çözücüsü sonsuz bir türev algılayıp sistemi çökertti.
   - *Çözüm:* Simulink Model Ayarlarından Çözücü (Solver) tipi `Fixed-step` ve `ode3` olarak ayarlandı, adım aralığı `0.01` yapıldı. (Donanım testleri için bu zaten gerekli bir adımdı).

3. **Kinematik Kilitlenme (NaN) Hatası:**
   - *Hata:* Sistemin aniden durması ve arayüzde değerlerin `nan` çıkması.
   - *Sebebi:* Slider üzerinden veya Constant bloğunda hedef açı `0` veya `140` gibi değerlere çekildiğinde, `fourbar_solver` bloğunun bunu çözemeyip `NaN` (Not a Number) üretmesi ve PID kontrolcüsüne beslemesi.

## 4. Mevcut Son Durum ve Son Teşhis (Kritik Sorun)

Proje kusursuz bir şekilde haberleşmekte ve kodsal hiçbir hata bulunmamaktadır. Ancak fiziksel/matematiksel bir konsept uyuşmazlığı tespit edilmiştir:

**Sorun: Slider 360 derece dönebilirken sistem neden çöküyor?**
- **Arayüz (App Designer):** Slider'ı doğrudan **Motor Açısı (Krank / theta2)** olarak kabul edip 0-360 derece arasında çizim yapıyor.
- **Simulink:** Simulink içerisindeki ilk blok (`fourbar_solver`), gelen bu açıyı motor açısı değil, **Çıkış Kolu Açısı (Rocker / theta4)** olarak algılıyor.
- **Fiziksel Gerçeklik:** Krank (Motor) 360 derece dönebilirken, Çıkış kolu (Rocker) mekanik boyutları (r1=220, r2=60 vb.) sebebiyle sadece **104 ile 147 derece** arasında sarkaç gibi sallanabilir. Simulink'e "Çıkış kolunu 0'a veya 80'e getir" dendiği an fiziksel imkansızlık yüzünden formül tıkanır ve Simulink hata vererek durur.

## 5. Sonraki Adımlar (Karar Aşaması)

Sistemi hatasız çalıştırmak için aşağıdaki iki yoldan birine karar verilmelidir:

- **Seçenek A (Motoru Kontrol Etmek - Çoğu Projede İstenen Durum):**
  Eğer amaç Slider'dan doğrudan Motorun kendisini (0-360 derece) kontrol etmekse; Simulink içerisindeki "Hedef Açı" (Constant) bloğu `fourbar_solver`'dan çıkartılıp, **doğrudan PID Toplama bloğuna** bağlanmalıdır. Bu sayede motor 360 derece özgürce dönebilecektir. (Tavsiye edilen çözüm).

- **Seçenek B (Çıkış Kolunu Kontrol Etmek):**
  Eğer amaç gerçekten ucundaki sarkaç kolunun açısını belirlemekse; App Designer'da Slider'ın ve EditField'ın sınırları (Limits) `[105, 145]` olarak kilitlenmeli, böylece kullanıcının mekanizmayı çökertecek bir açı girmesi fiziksel olarak engellenmelidir.
