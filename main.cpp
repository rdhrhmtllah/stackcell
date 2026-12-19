// StackCell - Program controller lengan robot
// Ridho Rahmatullah (011250029P) - PBO Malam
// Simulasi gerakan arm 4 DOF untuk menyusun kardus ke rak 6 slot.
// Kode yang sama dipakai sebagai dasar controller ESP32 (C++ Arduino).

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Satu servo MG90S. Sudut dibatasi supaya gerakan tetap aman.
class ServoMotor {
protected:
    string nama;
    int pin;
    int sudut;
    int sudutMin;
    int sudutMax;

public:
    ServoMotor(string nama, int pin, int sudutAwal, int sudutMin, int sudutMax)
        : nama(nama), pin(pin), sudut(sudutAwal),
          sudutMin(sudutMin), sudutMax(sudutMax) {}

    virtual ~ServoMotor() {}

    virtual void gerakKe(int tujuan) {
        if (tujuan < sudutMin) tujuan = sudutMin;
        if (tujuan > sudutMax) tujuan = sudutMax;
        sudut = tujuan;
        cout << "  " << nama << " (pin " << pin << ") bergerak ke "
             << sudut << " derajat" << endl;
    }

    int getSudut() const { return sudut; }
    string getNama() const { return nama; }
};

// Gripper adalah servo khusus untuk menjepit dan melepas kardus.
class Gripper : public ServoMotor {
public:
    Gripper(int pin) : ServoMotor("Gripper", pin, 30, 10, 90) {}

    void jepit() {
        gerakKe(70);
        cout << "  Gripper menjepit kardus" << endl;
    }

    void lepas() {
        gerakKe(30);
        cout << "  Gripper melepas kardus" << endl;
    }
};

// Satu slot pada rak.
class SlotRak {
private:
    string kode;
    bool terisi;

public:
    SlotRak(string kode) : kode(kode), terisi(false) {}

    string getKode() const { return kode; }
    bool isTerisi() const { return terisi; }
    void isi() { terisi = true; }
};

// Rak 2 tingkat x 3 kolom = 6 slot (A1-A3 bawah, B1-B3 atas).
class Rak {
private:
    vector<SlotRak> daftarSlot;

public:
    Rak() {
        daftarSlot.push_back(SlotRak("A1"));
        daftarSlot.push_back(SlotRak("A2"));
        daftarSlot.push_back(SlotRak("A3"));
        daftarSlot.push_back(SlotRak("B1"));
        daftarSlot.push_back(SlotRak("B2"));
        daftarSlot.push_back(SlotRak("B3"));
    }

    SlotRak* slotKosongBerikutnya() {
        for (size_t i = 0; i < daftarSlot.size(); i++) {
            if (!daftarSlot[i].isTerisi()) return &daftarSlot[i];
        }
        return nullptr;
    }

    void tampilkanStatus() const {
        cout << "Status rak:";
        for (size_t i = 0; i < daftarSlot.size(); i++) {
            cout << " " << daftarSlot[i].getKode() << "="
                 << (daftarSlot[i].isTerisi() ? "terisi" : "kosong");
        }
        cout << endl;
    }
};

// Lengan robot 4 DOF: base, shoulder, elbow, gripper.
class RobotArm {
private:
    ServoMotor base;
    ServoMotor shoulder;
    ServoMotor elbow;
    Gripper gripper;

public:
    RobotArm()
        : base("Base", 13, 90, 0, 180),
          shoulder("Shoulder", 12, 90, 20, 160),
          elbow("Elbow", 14, 90, 20, 160),
          gripper(27) {}

    void posisiAwal() {
        cout << "Arm kembali ke posisi awal" << endl;
        base.gerakKe(90);
        shoulder.gerakKe(90);
        elbow.gerakKe(90);
    }

    void ambilKardus(int nomor) {
        cout << "Mengambil kardus " << nomor << endl;
        base.gerakKe(45);
        shoulder.gerakKe(120);
        elbow.gerakKe(60);
        gripper.jepit();
        shoulder.gerakKe(90);
    }

    void taruhKeSlot(SlotRak* slot) {
        cout << "Menaruh kardus ke slot " << slot->getKode() << endl;
        base.gerakKe(135);
        shoulder.gerakKe(110);
        elbow.gerakKe(70);
        gripper.lepas();
        slot->isi();
    }
};

int main() {
    cout << "=== StackCell: Penyusunan Kardus Otomatis ===" << endl;

    RobotArm arm;
    Rak rak;
    rak.tampilkanStatus();

    for (int kardus = 1; kardus <= 3; kardus++) {
        SlotRak* tujuan = rak.slotKosongBerikutnya();
        if (tujuan == nullptr) {
            cout << "Rak sudah penuh" << endl;
            break;
        }
        arm.ambilKardus(kardus);
        arm.taruhKeSlot(tujuan);
        arm.posisiAwal();
        rak.tampilkanStatus();
        cout << endl;
    }

    cout << "Penyusunan selesai." << endl;
    return 0;
}
