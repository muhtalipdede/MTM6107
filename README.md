# 🖼️ Huffman + LZW Tabanlı Görüntü Sıkıştırma Sistemi

Bu proje, C++ programlama dili kullanılarak geliştirilen ve **LZW (Lempel-Ziv-Welch)** ile **Huffman Coding** algoritmalarını birlikte kullanan **kayıpsız (lossless) görüntü sıkıştırma sistemidir**. Sistem, OpenCV kütüphanesi yardımıyla BMP ve PNG formatındaki görüntüleri sıkıştırır ve tekrar hatasız şekilde geri oluşturur.

---

## 🚀 Özellikler

* 🔹 **Kayıpsız sıkıştırma** (Lossless Compression)
* 🔹 **Çift aşamalı algoritma**:

  * LZW → tekrar eden verileri azaltır
  * Huffman → istatistiksel sıkıştırma sağlar
* 🔹 **BMP ve PNG desteği**
* 🔹 **Komut satırı arayüzü (CLI)**
* 🔹 **Binary dosya formatı**
* 🔹 **PSNR hesaplama (kalite analizi)**
* 🔹 **Bit-level (gerçek) sıkıştırma**

---

## 🧠 Sistem Mimarisi

### 📦 Sıkıştırma Süreci

```
Image → Pixel Data → LZW → Huffman → Binary File (.bin)
```

### 📂 Açma (Decompression)

```
.bin → Huffman Decode → LZW Decode → Image Reconstruction
```

---

## ⚙️ Gereksinimler

* C++ (g++)
* OpenCV 4.x
* pkg-config

---

## 💻 Kurulum

### macOS

```bash
brew install opencv
```

### Ubuntu / Debian

```bash
sudo apt update
sudo apt install libopencv-dev
```

---

## 🛠️ Derleme

```bash
g++ -std=c++11 main.cpp lzw.cpp huffman.cpp -o compress `pkg-config --cflags --libs opencv4`
```

---

## ▶️ Kullanım

### 🔹 Sıkıştırma

```bash
./compress -c input.png output-png.bin
./compress -c input.bmp output-bmp.bin
```

---

### 🔹 Açma (Decompression)

```bash
./compress -d output-png.bin output.png input.png
./compress -d output-bmp.bin output.bmp input.bmp
```

Örnek çıktı:


## 📊 Performans Metrikleri

### 🔸 Compression Ratio

```
Compression Ratio = Compressed Size / Original Size
```

* 1’den küçük → başarılı sıkıştırma
* 1’den büyük → veri büyümüş

---

### 🔸 PSNR (Peak Signal-to-Noise Ratio)

```
PSNR = 10 * log10(MAX² / MSE)
```

* Kayıpsız sıkıştırmada → **PSNR = ∞**
* Bu projede beklenen sonuç: **Infinite PSNR**

---

## ⚠️ Önemli Notlar

* PNG formatı zaten sıkıştırılmıştır → ekstra sıkıştırma çoğu zaman düşük verim sağlar
* BMP formatı ham veri içerdiği için daha iyi sıkışır
* Bit-level yazım sayesinde veri şişmesi minimize edilmiştir

---

## 📁 Proje Yapısı

```
project/
│
├── main.cpp          # Ana program (CLI)
├── lzw.cpp/h         # LZW algoritması
├── huffman.cpp/h     # Huffman algoritması
├── utils.h           # Yardımcı fonksiyonlar
```

---

## 📌 Sonuç

Bu proje kapsamında:

* LZW ve Huffman algoritmaları başarıyla entegre edilmiştir
* Kayıpsız görüntü sıkıştırma gerçekleştirilmiştir
* BMP görüntülerde yüksek performans elde edilmiştir
* PNG formatında sınırlı iyileştirme gözlemlenmiştir

---

## 🔮 Geliştirme Önerileri

* 🔹 RLE veya Arithmetic Coding eklenebilir
* 🔹 RGB kanallar ayrı sıkıştırılabilir
* 🔹 GUI (Qt / OpenCV) eklenebilir
* 🔹 Multithreading ile hız artırılabilir
* 🔹 JPEG formatı ile karşılaştırma yapılabilir

---

## 👨‍💻 Geliştirici

**Muhtalip Dede**
Yıldız Teknik Üniversitesi
Matematik Mühendisliği

---

## 📄 Lisans

Bu proje akademik amaçlı geliştirilmiştir.
