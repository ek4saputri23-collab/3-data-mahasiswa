#include <iostream>
#include <fstream>
using namespace std;

// === Bagian 1: Data Siswa ===
struct Nilai {
    float uts;
    float uas;
    float tugas;
};

struct Siswa {
    string nama;
    string jurusan;
    string tanggalLahir;
    Nilai nilai;
};

// prosedur input data siswa
void inputDataSiswa(Siswa &s) {
    cout << "Nama Siswa : ";
    getline(cin, m.nama);

    cout << "Jurusan        : ";
    getline(cin, m.jurusan);

    cout << "Tanggal Lahir  : ";
    getline(cin, m.tanggalLahir);
}

// prosedur input nilai siswa
void inputNilai(Nilai &n) {
    cout << "Nilai UTS   : ";
    cin >> n.uts;

    cout << "Nilai UAS   : ";
    cin >> n.uas;

    cout << "Nilai Tugas : ";
    cin >> n.tugas;
    cin.ignore();
}

// fungsi hitung nilai akhir
float hitungNilaiAkhir(Nilai n) {
    return (n.uas * 0.40) + (n.uts * 0.35) + (n.tugas * 0.25);
}

// prosedur tampilkan data mahasiswa
void tampilkanDataSiswa(const Siswa &m, float nilaiAkhir) {
    cout << "\n=== Data Siswa ===\n";
    cout << "Nama           : " << m.nama << endl;
    cout << "Jurusan        : " << m.jurusan << endl;
    cout << "Tanggal Lahir  : " << m.tanggalLahir << endl;
    cout << "Nilai Akhir    : " << nilaiAkhir << endl;
    cout << "-----------------------------\n";
}

// === Bagian 2: Data Siswa ===
struct nilai {
    float Mtk;
    float BIn;
    float Big;
    float IPA;
};

struct siswa {
    string nama;
    string NISN;
    string jurusan;
    nilai Nilai; // struct in struct
    float total; // tambahan biar bisa ranking
};

// fungsi hitung nilai akhir siswa
float nilaiAkhir(nilai n) {
    return (n.Mtk * 0.35) + (n.IPA * 0.25) + (n.BIn * 0.20) + (n.Big * 0.10);
}

// menambahkan data siswa ke file
void tambahDataSiswa() {
    ofstream file("siswa.txt", ios::app);
    siswa s;
    cin.ignore();
    cout << "\n=== Input Data Siswa ===\n";
    cout << "Nama Siswa : ";
    getline(cin, s.nama);
    cout << "NISN       : ";
    getline(cin, s.NISN);
    cout << "Jurusan    : ";
    getline(cin, s.jurusan);

    cout << "\nMasukkan Nilai:\n";
    cout << "Matematika  : "; cin >> s.Nilai.Mtk;
    cout << "B. Indonesia: "; cin >> s.Nilai.BIn;
    cout << "B. Inggris  : "; cin >> s.Nilai.Big;
    cout << "IPA         : "; cin >> s.Nilai.IPA;

    s.total = nilaiAkhir(s.Nilai);

    file << s.nama << "|" << s.NISN << "|" << s.jurusan << "|"
         << s.Nilai.Mtk << "|" << s.Nilai.BIn << "|" << s.Nilai.Big << "|"
         << s.Nilai.IPA << "|" << s.total << endl;

    file.close();
    cout << "\nData berhasil disimpan ke file siswa.txt!\n";
}

// menampilkan semua data siswa
void tampilDataSiswa() {
    ifstream file("siswa.txt");
    if (!file.is_open()) {
        cout << "\nFile belum ada.\n";
        return;
    }

    siswa s;
    cout << "\n=== Data Siswa ===\n";
    while (file >> ws && getline(file, s.nama, '|')) {
        getline(file, s.NISN, '|');
        getline(file, s.jurusan, '|');
        file >> s.Nilai.Mtk;
        file.ignore();
        file >> s.Nilai.BIn;
        file.ignore();
        file >> s.Nilai.Big;
        file.ignore();
        file >> s.Nilai.IPA;
        file.ignore();
        file >> s.total;

        cout << "\nNama       : " << s.nama
             << "\nNISN       : " << s.NISN
             << "\nJurusan    : " << s.jurusan
             << "\nMatematika : " << s.Nilai.Mtk
             << "\nB. Indo    : " << s.Nilai.BIn
             << "\nB. Inggris : " << s.Nilai.Big
             << "\nIPA        : " << s.Nilai.IPA
             << "\nNilai Akhir: " << s.total << endl;
    }
    file.close();
}

// cari siswa berdasarkan NISN
void cariSiswa() {
    ifstream file("siswa.txt");
    if (!file.is_open()) {
        cout << "\nFile belum ada.\n";
        return;
    }

    string cari;
    cout << "\nMasukkan NISN yang dicari: ";
    cin.ignore();
    getline(cin, cari);

    siswa s;
    bool ketemu = false;

    while (file >> ws && getline(file, s.nama, '|')) {
        getline(file, s.NISN, '|');
        getline(file, s.jurusan, '|');
        file >> s.Nilai.Mtk;
        file.ignore();
        file >> s.Nilai.BIn;
        file.ignore();
        file >> s.Nilai.Big;
        file.ignore();
        file >> s.Nilai.IPA;
        file.ignore();
        file >> s.total;

        if (s.NISN == cari) {
            cout << "\n=== Data Ditemukan ===\n";
            cout << "Nama       : " << s.nama << endl;
            cout << "NISN       : " << s.NISN << endl;
            cout << "Jurusan    : " << s.jurusan << endl;
            cout << "Nilai Akhir: " << s.total << endl;
            ketemu = true;
            break;
        }
    }

    if (!ketemu) {
        cout << "\nData dengan NISN tersebut tidak ditemukan.\n";
    }

    file.close();
}

// tampilkan data ranking dari file (nilai tertinggi)
void ranking() {
    ifstream file("siswa.txt");
    if (!file.is_open()) {
        cout << "\nFile belum ada.\n";
        return;
    }

    siswa data[100];
    int n = 0;

    while (file >> ws && getline(file, data[n].nama, '|')) {
        getline(file, data[n].NISN, '|');
        getline(file, data[n].jurusan, '|');
        file >> data[n].Nilai.Mtk;
        file.ignore();
        file >> data[n].Nilai.BIn;
        file.ignore();
        file >> data[n].Nilai.Big;
        file.ignore();
        file >> data[n].Nilai.IPA;
        file.ignore();
        file >> data[n].total;
        n++;
    }
    file.close();

    // urutkan berdasarkan nilai akhir (descending)
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (data[i].total < data[j].total) {
                siswa temp = data[i];
                data[i] = data[j];
                data[j] = temp;
            }
        }
    }

    cout << "\n=== Ranking Siswa Berdasarkan Nilai Akhir ===\n";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". " << data[i].nama
             << " (" << data[i].total << ")\n";
    }
}

// === Main Program Gabungan ===
int main() {
    int pilihan;
    do {
        cout << "\n===== MENU PROGRAM =====\n";
        cout << "1. Input Data Siswa\n";
        cout << "2. Input Data Siswa\n";
        cout << "3. Tampilkan Data Siswa\n";
        cout << "4. Cari Siswa\n";
        cout << "5. Tampilkan Ranking\n";
        cout << "6. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: {
                const int jumlahMhs = 4;
                Siswa mhs[jumlahMhs];
                cin.ignore();
                for (int i = 0; i < jumlahMhs; i++) {
                    cout << "\nInput Data Siswa ke-" << i + 1 << endl;
                    inputDataSiswa(mhs[i]);
                    inputNilai(mhs[i].nilai);
                }
                cout << "\n=== Hasil Nilai Akhir Siswa ===\n";
                for (int i = 0; i < jumlahMhs; i++) {
                    float nilaiAkhir = hitungNilaiAkhir(mhs[i].nilai);
                    tampilkanDataSiswa(mhs[i], nilaiAkhir);
                }
                break;
            }
            case 2:
                tambahDataSiswa();
                break;
            case 3:
                tampilDataSiswa();
                break;
            case 4:
                cariSiswa();
                break;
            case 5:
                ranking();
                break;
            case 6:
                cout << "\nProgram selesai.\n";
                break;
            default:
                cout << "\nPilihan tidak valid!\n";
        }
    } while (pilihan != 6);

    return 0;
}
