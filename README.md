# 👋 Halo! Selamat Datang di Proyek Robot Archon 🤖

Halo developer! Ini adalah dokumentasi resmi untuk sistem kontrol **Robot Archon**. Robot ini menggunakan otak **ESP32**, dikendalikan pake **Stick PS3**, dan punya roda **Mecanum** yang super keren (bisa gerak ke segala arah!).

> **⚠️ INFO PENTING:**
> Robot ini sifatnya **Semi-Otomatis / Teleoperasi**.
> Artinya, robot ini **TIDAK** jalan sendiri (bukan full autonomous). Kamu adalah pilotnya! Robot ini butuh kendali manual dari kamu lewat Stick PS3 biar bisa melaju. Tapi tenang aja, ada fitur keamanan anti-nabrak kok biar robotnya awet.

---

## � Mau Cari Apa?

- [👋 Halo! Selamat Datang di Proyek Robot Archon 🤖](#-halo-selamat-datang-di-proyek-robot-archon-)
  - [� Mau Cari Apa?](#-mau-cari-apa)
  - [⚙️ Variabel yang Bisa Diatur](#️-variabel-yang-bisa-diatur)
    - [1. Masalah Kabel-Kabel (Pinout)](#1-masalah-kabel-kabel-pinout)
    - [2. Nyalain / Matiin Fitur](#2-nyalain--matiin-fitur)
  - [🔌 Cara Nyambungin Kabel (Wiring)](#-cara-nyambungin-kabel-wiring)
  - [🚗 Cara Pakai Driver Motor (L298N)](#-cara-pakai-driver-motor-l298n)
    - [Skema Nyambunginnya (Per Driver)](#skema-nyambunginnya-per-driver)
  - [🎮 Cara Konek Stick PS3](#-cara-konek-stick-ps3)
  - [📡 Sensor-Sensor Canggih](#-sensor-sensor-canggih)
  - [🕹️ Kendali \& Operasi Robot](#️-kendali--operasi-robot)
    - [1. Tombol \& Fungsi (Keypad Lengkap)](#1-tombol--fungsi-keypad-lengkap)
    - [2. Mode Operasi](#2-mode-operasi)
    - [3. Fitur Debugging \& Setup](#3-fitur-debugging--setup)
    - [4. Fitur Keselamatan (Safety)](#4-fitur-keselamatan-safety)

---

## ⚙️ Variabel yang Bisa Diatur

Biar gampang, kami sudah pisahin pengaturan penting. Jadi kamu gak perlu ngudek-ngudek kode yang rumit kalau cuma mau ganti pin atau nyalain fitur.

### 1. Masalah Kabel-Kabel (Pinout)

Semua urusan pin mikrokontroler ada di file bernama **`RobotConfig.h`**.
Kalau kamu ubah colokan kabel di robot, **WAJIB** ubah juga di file ini ya!

**Cek File:** `RobotConfig.h`

```cpp
// Contoh: Kalau kamu pindahin kabel motor kiri depan
#define LF_IN1 26
#define LF_IN2 27
#define LF_EN  14
```

### 2. Nyalain / Matiin Fitur

Nyalain atau matiin sensor cukup dengan ganti `true` atau `false`.
Pengaturan sensor di file **`Archon.ino`**.

**Cek File:** `Archon.ino`

```cpp
bool ENABLE_DISTANCE_SENSOR = true; // Mau pake sensor jarak? (biar gak nabrak)
bool ENABLE_TACTILE = true;         // Mau pake limit switch?
bool ENABLE_ENCODER = true;         // Mau pake encoder motor? (biar gerakan presisi)
bool ENABLE_IMU = true;             // Mau pake gyroscope? (biar robot tau kemiringan)
```

- **true**: "Gas! Pake fiturnya."
- **false**: "Jangan dulu deh, sensornya belum dipasang / lagi rusak."

---

## 🔌 Cara Nyambungin Kabel (Wiring)

Daftar pin default ESP32 yang kita pakai:

| Komponen                 | Fungsinya Buat Apa? | Kodenya        | Colok ke Pin ESP32 |
| :----------------------- | :------------------ | :------------- | :----------------- |
| **Motor Kiri Depan**     | Roda Kiri Depan     | `LF_IN1` ...   | 26 / 27 / 14       |
| **Motor Kiri Belakang**  | Roda Kiri Belakang  | `LB_IN1` ...   | 25 / 33 / 32       |
| **Motor Kanan Depan**    | Roda Kanan Depan    | `RF_IN1` ...   | 16 / 17 / 4        |
| **Motor Kanan Belakang** | Roda Kanan Belakang | `RB_IN1` ...   | 18 / 19 / 2        |
| **Lifter**               | Naik Turunin Barang | `LIFT_IN1` ... | 5 / 23 / 13        |
| **Gripper**              | Capit Barang        | `GRIPPER_PIN`  | 15                 |
| **Layar OLED**           | Nampilin Tulisan    | `I2C_SDA` ...  | 21 / 22            |
| **Buzzer**               | Bunyi Tit-Tit       | `BUZZER_PIN`   | 12                 |

> **⚠️ PERHATIAN:**
>
> - Pin Aman buat Motor/Servo: 2, 4, 12, 13, 14, 15, 25, 26, 27, 32, 33.
> - **JANGAN** pake pin 34, 35, 36, 39 buat output (motor/lampu). Ini lebih cocok untuk input.

---

## 🚗 Cara Pakai Driver Motor (L298N)

Kita pake driver L298N.

### Skema Nyambunginnya (Per Driver)

Satu driver L298N bisa buat 2 motor sekaligus (Motor A dan Motor B).

1.  **Urusan Power (Listrik)**:

    - **12V**: Colok ke Positif Baterai robot (Baterai LiPo / Aki).
    - **GND**: Colok ke Negatif Baterai **DAN WAJIB** disambung juga ke GND ESP32. (Namanya _Common Ground_, biar sinyalnya nyambung).
    - **5V**: Kalau jumper 5V terpasang, ini bisa keluar listrik 5V. Supply ESP32.

2.  **Kabel Data (Logic)**:

    - **ENA / ENB**: Cabut jumper hitam kecilnya, terus colok ke pin PWM ESP32 (Contoh: `LF_EN`). Ini buat atur kecepatan (gas).
    - **IN1 / IN2**: Colok ke pin GPIO ESP32. Ini buat atur arah (maju/mundur).

3.  **Kabel Motor**:
    - **OUT1 / OUT2**: Sambung ke kabel Motor A.
    - **OUT3 / OUT4**: Sambung ke kabel Motor B.

> **Tips Pro:** Kalau pas dites maju rodanya malah mundur. Tuker aja posisi kabel motor di OUT1 dan OUT2.

---

## 🎮 Cara Konek Stick PS3

Library **Bluepad32**.

1.  **Upload Dulu**: Pastikan program `Archon.ino` udah sukses diupload ke ESP32.
2.  **Nyalain Robot**:
    - Layar OLED bakal nyala nampilin Logo.
    - Buzzer bunyi _Beep_ tanda robot bangun.
    - Layar menampilkan**"Wait Controller"** atau **"Pairing..."**.
3.  **Nyalain Stick PS3**: Tekan tombol tengah (**PS**) di stick.
4.  **Tunggu Bentar**:
    - Lampu kedip-kedip di stick bakal berhenti (biasanya di angka 1).
    - Robot bunyi **Bip-Bip (2x)**.
    - Layar OLED menampilkan **"Ready"** atau **"Connected"**.
    - **Selesai!** Robot siap.

**Masalah Koneksi?**

- Kalau susah konek, coba tekan tombol **RESET (EN)** di board ESP32.
- Atau reset Stick PS3.

---

## 📡 Sensor-Sensor Canggih

Biar robotnya gak "buta", kita pasangin beberapa sensor:

1.  **Layar OLED (128x64)**

    - Buat "wajah" robot. Nampilin status kayak "Lagi Ngangkat", "Lagi Jalan Manual", atau kalau ada Error.
    - Pake jalur I2C (Pin 21 & 22).

2.  **Buzzer**
    - Buat "suara" robot. Bunyi pas nyala, pas konek stick, atau pas mau nabrak (beep peringatan).
3.  **Sensor Jarak (Ultrasonic / ToF)**

    - "Mata" robot. Biar gak nabrak tembok kalau kamu lagi asyik ngebut.

4.  **Gyroscope (IMU)**

    - "Keseimbangan" robot. Kalau robotnya miring banget (mau jatuh), dia bakal otomatis matiin motor biar gak rusak parah.

5.  **Limit Switch**
    - "Perasa" di capit (gripper). Kalau capit udah megang barang, dia bakal tau dan berhenti neken biar barangnya gak remuk / motornya gak panas.

---

## 🕹️ Kendali & Operasi Robot

Berikut adalah mapping tombol untuk **Robot Archon V1**.

### 1. Tombol & Fungsi (Keypad Lengkap)

| Tombol            | Fungsi                | Keterangan                                                                                                   |
| :---------------- | :-------------------- | :----------------------------------------------------------------------------------------------------------- |
| **L1**            | **GANTI MODE**        | Tombol sakti. Tekan untuk pindah **MANUAL <-> AUTO**. _Catatan: Auto hanya bisa aktif jika SEMUA sensor OK._ |
| **R1**            | **GAS CEPAT**         | Maju kecepatan penuh (Turbo).                                                                                |
| **R2**            | **GAS LAMBAT**        | Maju kecepatan rendah (Presisi).                                                                             |
| **L2**            | **REM / MUNDUR**      | Rem Analog. Makin dalam ditekan, makin kencang mundurnya.                                                    |
| **Analog Kiri**   | **MANUVER**           | Bergerak Maju, Mundur, Geser Kanan/Kiri.                                                                     |
| **Analog Kanan**  | **ROTAI / KOMBINASI** | Putar poros robot atau kombinasi serong.                                                                     |
| **Segitiga (△)**  | **LIFT NAIK**         | _Hold-to-Run_. Tahan untuk menaikkan, lepas untuk berhenti.                                                  |
| **Silang (X)**    | **LIFT TURUN**        | _Hold-to-Run_. Tahan untuk menurunkan.                                                                       |
| **Kotak (□)**     | **GRIPPER TUTUP**     | _Hold-to-Run_. Tahan untuk menjepit.                                                                         |
| **Lingkaran (O)** | **GRIPPER BUKA**      | _Hold-to-Run_. Tahan untuk melepas.                                                                          |
| **SELECT**        | **RESET / PANIC**     | Tombol darurat. Reset sistem kembali ke mode MANUAL/READY dan stop semua motor.                              |

### 2. Mode Operasi

Robot ini sekarang lebih simpel dengan 2 mode utama:

1.  **MANUAL MODE (Default)**
    - Pilot memegang kendali penuh.
    - Semua tombol fungsi di atas aktif.
2.  **AUTO MODE**
    - Robot bergerak sendiri sesuai algoritma (Placeholder).
    - **Syarat Masuk**: Semua sensor (Jarak, Limit, Encoder, IMU) **HARUS AKTIF**. Jika ada satu saja yang mati/false, robot akan menolak masuk mode Auto.
    - **Cara Keluar**: Tekan **L1** atau **SELECT** untuk membatalkan dan kembali ke Manual.

### 3. Fitur Debugging & Setup

- **Setup Awal**: Saat robot nyala, cek Serial Monitor. Ketik `1` untuk reset pairing (ganti stick), atau biarkan 5 detik untuk lanjut (reconnect stick lama).
- **Serial Log**: Semua aksi tercatat di Serial Monitor dengan bahasa manusia (Contoh: "Drive: MAJU CEPAT", "Analog: SERONG KANAN").

### 4. Fitur Keselamatan (Safety)

- **Anti-Auto**: Mencegah mode otomatis jalan jika sensor rusak/mati.
- **Auto-Stop**: Lengan & Capit otomatis berhenti jika tombol dilepas (mencegah motor burnout).
- **Failsafe**: Jika koneksi stick putus, robot mati total.

---

_Dokumentasi By Gemini_
