# Smart-Parking-System-with-Automated-Barrier-Gate-
 
Prototipe sistem parkir otomatis berbasis Arduino Uno. Sistem memantau dua slot parkir, menampilkan statusnya di LCD, dan mengendalikan palang masuk serta keluar secara otomatis.
 
Proyek akhir mata kuliah **Embedded System**, Semester Genap 2025/2026, Teknik Komputer, Fakultas Ilmu Komputer, Universitas Brawijaya.
 
## Fitur
 
- Deteksi keterisian slot A1 dan A2 secara real-time (TCRT5000)
- Deteksi kendaraan di pintu masuk dan keluar (HC-SR04, ambang ≤ 3 cm)
- Palang masuk hanya terbuka jika masih ada slot kosong
- Palang keluar terbuka otomatis saat ada kendaraan
- Informasi slot dan peringatan "SLOT PENUH!" pada LCD 16x2
- Watchdog Timer 8 detik untuk reset otomatis saat program macet
- Timeout sensor ultrasonik agar program tetap berjalan bila echo tidak diterima
 
## Komponen
 
| Komponen | Jumlah | Fungsi |
|---|---|---|
| Arduino Uno R3 | 1 | Pengendali utama |
| Sensor ultrasonik HC-SR04 | 2 | Deteksi kendaraan di pintu masuk dan keluar |
| Modul sensor IR TCRT5000 | 2 | Deteksi slot A1 dan A2 |
| Servo SG90 | 2 | Palang masuk dan keluar |
| LCD 16x2 + modul I2C (`0x27`) | 1 | Tampilan status |
 
## Wiring
 
| Pin Arduino | Terhubung ke |
|---|---|
| D2 | HC-SR04 masuk – Trig |
| D3 | HC-SR04 masuk – Echo |
| D4 | HC-SR04 keluar – Trig |
| D5 | HC-SR04 keluar – Echo |
| D6 | Servo palang keluar |
| D7 | Servo palang masuk |
| D8 | TCRT5000 slot A1 |
| D9 | TCRT5000 slot A2 |
| A4 | LCD I2C – SDA |
| A5 | LCD I2C – SCL |
 
![Diagram koneksi komponen](docs/images/diagram-koneksi.png)
 
## Cara Kerja
 
```mermaid
flowchart TD
    A[Baca jarak pintu masuk dan keluar] --> B{Masuk ≤ 3 cm<br>dan slot belum penuh?}
    B -- Ya --> C[Buka palang masuk 3 detik]
    B -- Tidak --> D{Keluar ≤ 3 cm?}
    C --> D
    D -- Ya --> E[Buka palang keluar 3 detik]
    D -- Tidak --> F[Perbarui status slot dan LCD]
    E --> F
    F --> G[Reset watchdog, jeda 500 ms]
    G --> A
```
 
## Tampilan LCD
 
| Slot tersedia | Parkir penuh |
|---|---|
| ![LCD saat slot tersedia](docs/images/lcd-tersedia.png) | ![LCD saat parkir penuh](docs/images/lcd-penuh.png) |
 
## Diagram Perancangan
 
<details>
<summary>Use case dan sequence diagram</summary>
 
### Use Case
![Use case diagram](docs/images/use-case.png)
 
### Sequence: kendaraan masuk
![Sequence diagram kendaraan masuk](docs/images/sequence-masuk.png)
 
### Sequence: kendaraan keluar
![Sequence diagram kendaraan keluar](docs/images/sequence-keluar.png)
 
</details>
 
## Tim
 
| Nama | Peran |
|---|---|
| Wiratirta Tuhu Alirkahuripan | Wiring dan penyusunan laporan |
| Rafael Prima Sirait | Penempatan sensor dan wiring |
| M. Musawwirul Husna | Wiring dan penyusunan laporan |
| Dillon Imtitsal Pratama | Pemrograman |
| I Gede Tio Pradipta Jasapada | Wiring serta pengadaan alat dan bahan |
 
**Dosen pengampu:** Nur Hazbiy Shaffan, S.T., M.T.
 
