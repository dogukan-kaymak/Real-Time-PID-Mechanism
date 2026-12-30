# Gerçek Zamanlı PID Mekanizma Kontrolü ⚙️

*Bunu [İngilizce (English)](README.md) olarak okuyun*

Bu depo, tamamen sıfırdan tasarlanmış hareketli bir mekanizmanın (Dört çubuk mekanizması) gerçek zamanlı olarak (Real-Time) kontrol edildiği sistemin mekanik, yazılım ve arayüz (GUI) dosyalarını barındırmaktadır. Proje, ileri düzey **Model Tabanlı Tasarım (Model-Based Design)** tekniklerini sergilemektedir.

<img src="photos/Four_Bar_Mechanism_Hardware.png" width="500" alt="Dört çubuk mekanizması ve MATLAB arayüzü">

## 🌟 Anahtar Özellikler

* **Model Tabanlı Tasarım (MBD):** Sistemin kapalı çevrim PID denetleyicisi tamamen **MATLAB Simulink** üzerinde modellenmiş ve Embedded Coder (Gömülü Kodlayıcı) sayesinde manuel kod yazılmadan doğrudan donanıma aktarılmıştır.
* **Gerçek Zamanlı UI (Arayüz):** **MATLAB App Designer** ile tasarlanan arayüz (`RealTime_Control_GUI.mlapp`), donanım ile gerçek zamanlı haberleşerek anlık pozisyon okuması, canlı PID ayarı (Tuning) ve hata izlemesi yapar.
* **Dijital İkiz (Digital Twin):** Arayüz üzerinde çalışan özel kinematik çözücüler (`fsolve`) sayesinde, fiziksel mekanizmanın anlık pozisyonu milisaniyeler içinde arayüzdeki grafikte görselleştirilir.
* **Özel 3D Mekanik Tasarım:** Dört çubuk mekanizmasının kolları (A, B, C) ve motor tutucuları **Autodesk Inventor** ile tasarlanıp 3D yazıcı ile üretilmiştir.

## 🛠️ Sistem Mimarisi

### 1. Mekanik Tasarım (`CAD_Models`)
* Özel tasarlanmış dört çubuk mekanizması.
* Pololu 37D redüktörlü motor ve 608ZZ rulmanlar için milimetrik tasarlanmış özel donanım yuvaları (`MotorTutucu`, `PinTutucu`).
* Mekanizmanın fiziksel sıkışmasını engellemek için tüm sarkaç (rocker) sınırları (104° - 147°) matematiksel olarak hesaplanmış ve yazılıma kısıtlama olarak eklenmiştir.

### 2. Kontrol Sistemi (`Simulink_Model`)
* **Simulink_PID_Controller.slx:** Sistemin kalbi. Enkoder verilerini okur, PID algoritmalarını işletir ve motor sürücüsüne uygun PWM sinyalini üretir.
* Donanımın gerçek zamanlı kararlılığını sağlamak için `Fixed-step` (Sabit adımlı) modunda (`ode3` çözücüsü ile) `0.01s` hassasiyetle çalışır.

### 3. Kullanıcı Arayüzü (`MATLAB_App`)
* **Canlı Telemetri:** Anlık motor açısını, hata payını ve mekanizma kollarının matematiksel açılarını canlı takip eder.
* Acil durdurma (STOP), başlangıç pozisyonuna dönme (Homing) ve manuel hedef açı (SET) komutlarını saniyede 5 kez (0.2s timer) Simulink'e aktarır.

## 🚀 Kurulum & Çalıştırma

1. **Donanım Kurulumu:** Pololu 37D motorunu, enkoder pinlerini ve motor sürücüyü `Documentation` klasöründeki şemalara göre bağlayın.
2. **Modeli Gömme:** MATLAB'de `Simulink_PID_Controller.slx` dosyasını açın. Simulink Hardware Support eklentisi ile modeli doğrudan donanıma yükleyin (Build & Deploy).
3. **Arayüzü Başlatma:** MATLAB App Designer üzerinde `RealTime_Control_GUI.mlapp` dosyasını çalıştırın. İlgili COM portunu girerek mekanizmayı gerçek zamanlı yönetmeye başlayın.
