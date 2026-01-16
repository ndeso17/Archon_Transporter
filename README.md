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
    - [1. Tombol \& Fungsi (Mapping)](#1-tombol--fungsi-mapping)
    - [2. Mode Robot (State Machine)](#2-mode-robot-state-machine)
    - [3. Fitur Keselamatan (Assistive Control)](#3-fitur-keselamatan-assistive-control)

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

Berikut adalah cara driver mengendalikan robot menggunakan Stick PS3 alias **Controller**.

### 1. Tombol & Fungsi (Mapping)

| Tombol PS3        | Fungsi Utama            | Keterangan                                     |
| :---------------- | :---------------------- | :--------------------------------------------- |
| **Analog Kiri**   | Gerak Robot             | Y: Maju/Mundur, X: Geser Kiri/Kanan (Strafing) |
| **Analog Kanan**  | Putar Robot             | X: Putar Poros (Rotating)                      |
| **Segitiga (△)**  | Angkat Lengan           | Naikkan Manipulator                            |
| **Silang (X)**    | Turunin Lengan          | Turunkan Manipulator                           |
| **Kotak (□)**     | Tutup Capit             | Jepit Objek (Close Gripper)                    |
| **Lingkaran (O)** | Buka Capit              | Lepas Objek (Open Gripper)                     |
| **R1**            | Mode Manual / Transport | Pindah mode (tergantung kondisi)               |
| **L1**            | Mode Pick / Drop        | Pindah mode presisi (tergantung kondisi)       |
| **L2**            | Mode Transport          | Dari Manual ke Transport                       |
| **SELECT**        | Reset / Standby         | Kembali ke Mode READY                          |

### 2. Mode Robot (State Machine)

Robot ini punya beberapa "Kepribadian" atau Mode biar gampang dikendaliin sesuai situasi:

1.  **State BOOT**: Baru nyala. Nunggu sistem siap.
2.  **State WAIT CONTROLLER**: Nunggu koneksi stick PS3. Kalau stick putus, robot otomatis masuk sini demi keamanan.
3.  **State READY (Standby)**: Robot diem & aman. Mode awal setelah konek.
4.  **State MOVE MANUAL**: Mode Balap! Kecepatan penuh (`Speed 1.0`). Rotasi bebas.
5.  **State PICK HUMAN**: Mode Hati-Hati. Kecepatan pelan (`Speed 0.4`) biar presisi pas ngambil korban.
6.  **State TRANSPORT**: Mode Bawa Beban. Kecepatan sedang (`Speed 0.6`) dan stabil.
7.  **State DROP HUMAN**: Mode Naruh. Sangat pelan (`Speed 0.3`) biar korban gak kebanting.
8.  **State ERROR**: Kalau ada sensor bahaya (misal mau ngeguling), robot mati total disini. Reset pake tombol SELECT.

### 3. Fitur Keselamatan (Assistive Control)

Robot ini pinter, dia bakal bantuin kamu:

- **Anti-Nabrak**: Kalau sensor depan liat tembok deket (< 15cm) pas lagi maju, robot otomatis ngerem (Speed 50%) & bunyi alarm.
- **Anti-Guling**: Kalau robot miring banget (deteksi IMU), robot langsung mati total biar gak kebalik.
- **Failsafe Koneksi**: Kalau bluetooth stick putus, robot langsung berhenti. Gak bakal lari sendiri.

---

_Dokumentasi By Gemini_
