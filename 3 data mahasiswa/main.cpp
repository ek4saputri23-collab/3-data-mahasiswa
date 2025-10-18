#include <iostream>
using namespace std;

struct Nilai {
    float uts;
    float uas;
    float tugas;
};

struct Mahasiswa {
    string nama;
    string jurusan;
    string tanggalLahir;
    Nilai nilai;
};

// prosedur input data mahasiswa
void inputDataMahasiswa(Mahasiswa &m) {
    cout << "Nama Mahasiswa : ";
    getline(cin, m.nama);

    cout << "Jurusan        : ";
    getline(cin, m.jurusan);

    cout << "Tanggal Lahir  : ";
    getline(cin, m.tanggalLahir);
}

// prosedur input nilai mahasiswa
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
void tampilkanDataMahasiswa(const Mahasiswa &m, float nilaiAkhir) {
    cout << "\n=== Data Mahasiswa ===\n";
    cout << "Nama           : " << m.nama << endl;
    cout << "Jurusan        : " << m.jurusan << endl;
    cout << "Tanggal Lahir  : " << m.tanggalLahir << endl;
    cout << "Nilai Akhir    : " << nilaiAkhir << endl;
    cout << "-----------------------------\n";
}

int main() {
    const int jumlahMhs = 3;
    Mahasiswa mhs[jumlahMhs];

    for (int i = 0; i < jumlahMhs; i++) {
        cout << "\nInput Data Mahasiswa ke-" << i + 1 << endl;
        inputDataMahasiswa(mhs[i]);
        inputNilai(mhs[i].nilai);
    }

    cout << "\n=== Hasil Nilai Akhir ===\n";
    for (int i = 0; i < jumlahMhs; i++) {
        float nilaiAkhir = hitungNilaiAkhir(mhs[i].nilai);
        tampilkanDataMahasiswa(mhs[i], nilaiAkhir);
    }

    return 0;
}
