# StackCell

Sistem Penyusunan Kardus Otomatis Berbasis Lengan Robot.

StackCell adalah prototipe lengan robot 4 DOF untuk menyusun kardus yang
berserakan ke rak gudang 6 slot (A1-A3 dan B1-B3). Repo ini berisi program
controller arm untuk mata kuliah Pemrograman Berorientasi Objek (PBO).

## Anggota

- Ridho Rahmatullah (011250029P) - program dan laporan
- Gilang Pratama - Arduino dan hardware

## Program controller

Program ditulis dengan C++ dan disusun memakai lima class:

- `ServoMotor` - satu servo MG90S, mengatur gerakan ke sudut tujuan dengan
  batas aman.
- `Gripper` - turunan `ServoMotor`, khusus menjepit dan melepas kardus.
- `RobotArm` - lengan robot 4 DOF (base, shoulder, elbow, gripper), berisi
  gerakan mengambil dan menaruh kardus.
- `SlotRak` - satu slot rak dengan status terisi atau kosong.
- `Rak` - rak 6 slot, mencari slot kosong berikutnya.

Saat ini program berjalan sebagai simulasi gerakan. Kode yang sama menjadi
dasar controller ESP32, tinggal disesuaikan pin servonya untuk Arduino.

## Menjalankan simulasi

```bash
g++ -std=c++17 -o stackcell main.cpp
./stackcell
```

Program akan menyusun 3 kardus ke slot A1, A2, dan A3, lalu menampilkan
status rak setelah setiap penataan.
