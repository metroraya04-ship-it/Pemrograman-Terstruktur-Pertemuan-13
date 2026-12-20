#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>

using namespace std;

const int MAKS = 50;

struct Mahasiswa {
    string nama;
    string npm;
    double nilai_akhir;
    string huruf;
};

int bacaJumlah();
string bacaNama();
double bacaKomponen(string label);

void bacaData(string& nama, string& npm,
              double& kehadiran, double& mingguan,
              double& uts, double& uas);

Mahasiswa bacaMahasiswa();

double hitungNilaiAkhir(double kehadiran, double mingguan,
                        double uts, double uas);
string hurufMutu(double nilai);

void cetakBaris(string nama, double nilai,
                string huruf, bool lulus);

void perbaruiPenghitung(char awal,
                        int& a, int& b, int& c,
                        int& d, int& e);

void cetakSebaran(int a, int b, int c, int d, int e);

double rerataKelas(const Mahasiswa daftar[], int jumlah);
int hitungLulus(const Mahasiswa daftar[], int jumlah);
int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah);

void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b);
void urutkanMenurun(Mahasiswa daftar[], int jumlah);
void cetakPeringkat(const Mahasiswa daftar[], int jumlah);
void hitungSebaran(const Mahasiswa daftar[], int jumlah);

int main() {
    cout << fixed << setprecision(2);

    cout << "SiNilai v1.0\n";

    int jumlah_mahasiswa = bacaJumlah();

    Mahasiswa daftar[MAKS] = {};

    for (int i = 0; i < jumlah_mahasiswa; i++) {
        cout << "\n--- Mahasiswa ke-" << i + 1
             << " dari " << jumlah_mahasiswa << " ---\n";

        daftar[i] = bacaMahasiswa();
    }

    urutkanMenurun(daftar, jumlah_mahasiswa);
    cetakPeringkat(daftar, jumlah_mahasiswa);

    double rata_rata = rerataKelas(daftar, jumlah_mahasiswa);
    int jumlah_lulus = hitungLulus(daftar, jumlah_mahasiswa);
    int tertinggi = indeksTertinggi(daftar, 0, jumlah_mahasiswa);

    cout << "         Laporan Kelas\n";
    cout << left << setw(19) << "Jumlah mahasiswa"
         << ": " << jumlah_mahasiswa << '\n';

    cout << left << setw(19) << "Lulus"
         << ": " << jumlah_lulus << '\n';

    cout << left << setw(19) << "Belum lulus"
         << ": " << jumlah_mahasiswa - jumlah_lulus << '\n';

    cout << left << setw(19) << "Rata-rata kelas"
         << ": " << rata_rata << '\n';

    cout << left << setw(19) << "Nilai tertinggi"
         << ": " << daftar[tertinggi].nama
         << " (" << daftar[tertinggi].nilai_akhir << ")\n";

    cout << "\nSebaran Huruf Mutu:\n";
    hitungSebaran(daftar, jumlah_mahasiswa);

    cout << "\nProgram Selesai\n";

    return 0;
}

int bacaJumlah() {
    int jumlah = 0;

    cout << "Jumlah mahasiswa (1 sampai 50): ";
    cin >> jumlah;

    while (cin.fail() || jumlah < 1 || jumlah > MAKS) {
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Itu bukan angka. ";
        }
        else {
            cin.ignore(1000, '\n');
            cout << "Jumlah harus 1 sampai 50. ";
        }

        cout << "Coba lagi: ";
        cin >> jumlah;
    }

    cin.ignore(1000, '\n');
    return jumlah;
}

string bacaNama() {
    string nama;
    bool sah = false;

    do {
        cout << "Nama      : ";
        getline(cin, nama);

        bool ada_huruf = false;
        bool ada_angka = false;

        for (size_t i = 0; i < nama.length(); i++) {
            if (nama[i] != ' ') {
                ada_huruf = true;
            }

            if (isdigit(static_cast<unsigned char>(nama[i]))) {
                ada_angka = true;
            }
        }

        if (!ada_huruf) {
            cout << "Nama tidak boleh kosong.\n";
        }
        else if (ada_angka) {
            cout << "Nama tidak boleh mengandung angka.\n";
        }
        else {
            sah = true;
        }
    } while (!sah);

    bool awal_kata = true;

    for (size_t i = 0; i < nama.length(); i++) {
        if (nama[i] == ' ') {
            awal_kata = true;
        }
        else if (awal_kata) {
            nama[i] = static_cast<char>(
                toupper(static_cast<unsigned char>(nama[i]))
            );
            awal_kata = false;
        }
        else {
            nama[i] = static_cast<char>(
                tolower(static_cast<unsigned char>(nama[i]))
            );
        }
    }

    return nama;
}

double bacaKomponen(string label) {
    double nilai = 0;

    cout << label << " (0-100): ";
    cin >> nilai;

    while (cin.fail() || nilai < 0 || nilai > 100) {
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Itu bukan angka. ";
        }
        else {
            cin.ignore(1000, '\n');
            cout << "Harus angka 0 sampai 100. ";
        }

        cout << "Coba lagi: ";
        cin >> nilai;
    }

    return nilai;
}

void bacaData(string& nama, string& npm,
              double& kehadiran, double& mingguan,
              double& uts, double& uas) {
    nama = bacaNama();

    cout << "NPM       : ";
    getline(cin, npm);

    kehadiran = bacaKomponen("Kehadiran");
    mingguan = bacaKomponen("Mingguan ");
    uts = bacaKomponen("UTS      ");
    uas = bacaKomponen("UAS      ");

    cin.ignore(1000, '\n');
}

Mahasiswa bacaMahasiswa() {
    Mahasiswa m = {};

    double kehadiran = 0;
    double mingguan = 0;
    double uts = 0;
    double uas = 0;

    bacaData(m.nama, m.npm,
             kehadiran, mingguan, uts, uas);

    m.nilai_akhir = hitungNilaiAkhir(
        kehadiran, mingguan, uts, uas
    );

    m.huruf = hurufMutu(m.nilai_akhir);

    return m;
}

double hitungNilaiAkhir(double kehadiran,
                        double mingguan,
                        double uts,
                        double uas) {
    double hasil =
        kehadiran * 0.10 +
        mingguan * 0.45 +
        uts * 0.25 +
        uas * 0.20;

    return hasil;
}

string hurufMutu(double nilai) {
    if (nilai >= 85) {
        return "A";
    }
    else if (nilai >= 80) {
        return "B+";
    }
    else if (nilai >= 70) {
        return "B";
    }
    else if (nilai >= 60) {
        return "C";
    }
    else if (nilai >= 50) {
        return "D";
    }
    else {
        return "E";
    }
}

void cetakBaris(string nama, double nilai,
                string huruf, bool lulus) {
    cout << "\nHasil Mahasiswa:\n";

    cout << left << setw(20) << "Nama"
         << ": " << nama << '\n';

    cout << left << setw(20) << "Nilai Akhir"
         << ": " << nilai << '\n';

    cout << left << setw(20) << "Huruf Mutu"
         << ": " << huruf << '\n';

    cout << left << setw(20) << "Status"
         << ": " << (lulus ? "Lulus" : "Belum lulus")
         << '\n';
}

void perbaruiPenghitung(char awal,
                        int& a, int& b, int& c,
                        int& d, int& e) {
    switch (awal) {
        case 'A':
            a++;
            break;
        case 'B':
            b++;
            break;
        case 'C':
            c++;
            break;
        case 'D':
            d++;
            break;
        case 'E':
            e++;
            break;
    }
}

void cetakSebaran(int a, int b, int c, int d, int e) {
    for (char huruf = 'A'; huruf <= 'E'; huruf++) {
        int jumlah = 0;

        if (huruf == 'A') {
            jumlah = a;
        }
        else if (huruf == 'B') {
            jumlah = b;
        }
        else if (huruf == 'C') {
            jumlah = c;
        }
        else if (huruf == 'D') {
            jumlah = d;
        }
        else if (huruf == 'E') {
            jumlah = e;
        }

        cout << huruf << " | ";

        for (int j = 0; j < jumlah; j++) {
            cout << "#";
        }

        cout << " " << jumlah << '\n';
    }
}

double rerataKelas(const Mahasiswa daftar[], int jumlah) {
    double total = 0;

    for (int i = 0; i < jumlah; i++) {
        total += daftar[i].nilai_akhir;
    }

    return total / jumlah;
}

int hitungLulus(const Mahasiswa daftar[], int jumlah) {
    int lulus = 0;

    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nilai_akhir >= 60) {
            lulus++;
        }
    }

    return lulus;
}

int indeksTertinggi(const Mahasiswa daftar[],
                    int mulai, int jumlah) {
    int tertinggi = mulai;

    for (int i = mulai + 1; i < jumlah; i++) {
        if (daftar[i].nilai_akhir > daftar[tertinggi].nilai_akhir) {
            tertinggi = i;
        }
    }

    return tertinggi;
}

void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b) {
    Mahasiswa sementara = a;
    a = b;
    b = sementara;
}

void urutkanMenurun(Mahasiswa daftar[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        int tertinggi = indeksTertinggi(daftar, i, jumlah);

        if (tertinggi != i) {
            tukarMahasiswa(daftar[i], daftar[tertinggi]);
        }
    }
}

void cetakPeringkat(const Mahasiswa daftar[], int jumlah) {
    cout << "\n=== Peringkat Kelas ===\n";

    for (int i = 0; i < jumlah; i++) {
        cout << right << setw(2) << i + 1 << ". ";
        cout << left << setw(12) << daftar[i].npm;
        cout << left << setw(24) << daftar[i].nama;
        cout << right << setw(6) << daftar[i].nilai_akhir;
        cout << "   " << daftar[i].huruf << '\n';
    }
}

void hitungSebaran(const Mahasiswa daftar[], int jumlah) {
    int jumlah_A = 0;
    int jumlah_B = 0;
    int jumlah_C = 0;
    int jumlah_D = 0;
    int jumlah_E = 0;

    for (int i = 0; i < jumlah; i++) {
        perbaruiPenghitung(
            daftar[i].huruf[0],
            jumlah_A,
            jumlah_B,
            jumlah_C,
            jumlah_D,
            jumlah_E
        );
    }

    cetakSebaran(
        jumlah_A,
        jumlah_B,
        jumlah_C,
        jumlah_D,
        jumlah_E
    );
}