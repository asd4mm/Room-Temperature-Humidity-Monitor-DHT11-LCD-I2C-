<img width="960" height="1280" alt="WhatsApp Image 2026-11-29 at 15 49 12" src="https://github.com/user-attachments/assets/08adc2b5-3933-4b1c-af3d-7f483a3ed28f" />



https://github.com/user-attachments/assets/d32e7c64-f305-4647-9e54-af85b1b58cc4



# Room Temperature & Humidity Monitor (DHT11 + LCD I2C)

Sistem pemantauan suhu dan kelembapan udara ruangan secara *real-time* menggunakan mikrokontroler Arduino, sensor DHT11, dan layar LCD 16x2 I2C (alamat `0x27`) dengan pembaaan terjadwal menggunakan `millis()` agar tampilan lebih responsif.

## Komponen yang digunakan
* Mikrokontroler Arduino (misalnya Arduino Uno)
* Sensor Suhu & Kelembapan DHT11 (modul 3-pin)
* LCD 16x2 dengan modul I2C (alamat `0x27`)
* Kabel Jumper & Breadboard

## Cara Kerja
1. **Inisialisasi:** Arduino menginisialisasi sensor DHT11 dan LCD I2C 16x2, lalu menampilkan status awal pada layar.
2. **Pembacaan Berkala (`millis()`):** Program memeriksa kondisi DHT11 secara non-blokir sesuai `intervalBaca` (misalnya `1500 ms`), mengambil nilai suhu (`°C`) dan kelembapan (`%`), lalu memperbarui tampilan LCD.
3. **Penanganan Error:** Jika pembacaan sensor gagal (`NaN`), LCD menampilkan pesan peringatan untuk memeriksa koneksi sensor.

## Pengkabelan / Pin
* **DHT11 `+` (VCC)** -> `5V` Arduino
* **DHT11 `out` (DATA)** -> Pin `2` Arduino
* **DHT11 `-` (GND)** -> `GND` Arduino
* **LCD I2C `VCC`** -> `5V` Arduino
* **LCD I2C `GND`** -> `GND` Arduino
* **LCD I2C `SDA`** -> Pin `A4` Arduino
* **LCD I2C `SCL`** -> Pin `A5` Arduino
