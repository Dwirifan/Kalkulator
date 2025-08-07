#include <iostream>
#include <string>
#include <limits>

using namespace std;

struct Buku {
    int kodeB;
    string judul;
    int stock;
};

struct Anggota {
    int kodeP;
    string nama;
    string tlp;
};

struct Peminjaman {
    int kp;
    int kb;
    int noPinjam;
    string tglP;
    string tglU;
};

class Perpustakaan {
private:
    Buku daftarBuku[100];
    Anggota dataAnggota[100];
    Peminjaman transaksiPeminjaman[100];
    int jumlahBuku;
    int jumlahAnggota;
    int jumlahPeminjaman;

public:
    Perpustakaan() : jumlahBuku(0), jumlahAnggota(0), jumlahPeminjaman(0) {}

    void garis() {
        cout << "\t======================================================\n";
    }

    void login() {
        string user, pass;
        do {
            cout << "Silakan Login terlebih dahulu\n";
            cout << "Username : ";
            cin >> user;
            cout << "Password : ";
            cin >> pass;
        } while (pass != "1234");
        cout << "User Berhasil Login\n";
        garis();
        cout << endl;
    }

    void menuUtama() {
        int pilihan;
        do {
            garis();
            cout << "\t\tPilihan Menu Peminjaman\n";
            cout << "1. Input Data Buku\n";
            cout << "2. Daftar Buku\n";
            cout << "3. Pendaftaran Anggota\n";
            cout << "4. Data Anggota\n";
            cout << "5. Peminjaman Buku\n";
            cout << "6. Pengembalian Buku\n";
            cout << "7. Rekap Buku\n";
            cout << "8. Keluar\n";
            cout << "Masukkan Pilihan Anda : ";
            cin >> pilihan;
            // system("cls"); // Commented out for portability
            switch (pilihan) {
                case 1:
                    inputBuku();
                    break;
                case 2:
                    daftarBuku();
                    break;
                case 3:
                    pendaftaranAnggota();
                    break;
                case 4:
                    dataAnggota();
                    break;
                case 5:
                    peminjamanBuku();
                    break;
                case 6:
                    pengembalianBuku();
                    break;
                case 7:
                    rekapBuku();
                    break;
                case 8:
                    cout << "Terimakasih Telah menggunakan aplikasi ini\n\n";
                    break;
                default:
                    cout << "Pilihan tidak tersedia\n\n";
            }
        } while (pilihan != 8);
    }

    void inputBuku() {
        int banyaknyaBuku;
        cout << "Masukkan Banyaknya buku yang akan diinputkan : ";
        cin >> banyaknyaBuku;
        for (int i = jumlahBuku; i < jumlahBuku + banyaknyaBuku; ++i) {
            cout << "Masukkan data buku ke-" << i + 1 << endl;
            cout << "Kode buku: ";
            cin >> daftarBuku[i].kodeB;
            cout << "Judul buku: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, daftarBuku[i].judul);
            cout << "Jumlah buku: ";
            cin >> daftarBuku[i].stock;
            cout << endl;
        }
        jumlahBuku += banyaknyaBuku;
        // system("cls"); // Commented out for portability
    }

    void daftarBuku() {
        garis();
        cout << "======================Daftar Buku=====================\n";
        garis();
        cout << "| Kode Buku | Judul Buku | Jumlah |\n";
        garis();
        for (int i = 0; i < jumlahBuku; ++i) {
            cout << "| " << daftarBuku[i].kodeB << "\t| " << daftarBuku[i].judul << "\t\t|\t" << daftarBuku[i].stock << endl;
        }
        garis();
        cout << endl;
    }

    void pendaftaranAnggota() {
        do {
            cout << "Masukkan data anggota baru:\n";
            cout << "Kode Anggota (angka): ";
            cin >> dataAnggota[jumlahAnggota].kodeP;
            cout << "Nama : ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, dataAnggota[jumlahAnggota].nama);
            cout << "Nomor Telepon : ";
            cin >> dataAnggota[jumlahAnggota].tlp;
            cout << endl;
            ++jumlahAnggota;
            cout << "Ingin menginputkan data lagi? (y/n) : ";
            char status;
            cin >> status;
            if (status != 'Y' && status != 'y') {
                // system("cls"); // Commented out for portability
                break;
            }
        } while (true);
    }

    void dataAnggota() {
        garis();
        cout << "==================Data Nama Anggota===================\n";
        garis();
        cout << "| Kode Peminjaman | Nama | No. Telepon |\n";
        garis();
        for (int i = 0; i < jumlahAnggota; ++i) {
            cout << "| " << dataAnggota[i].kodeP << "\t| " << dataAnggota[i].nama << "\t\t|\t" << dataAnggota[i].tlp << endl;
        }
        cout << endl;
    }

    void peminjamanBuku() {
        do {
            cout << "Nomor Peminjaman : ";
            cin >> transaksiPeminjaman[jumlahPeminjaman].noPinjam;
            cout << "Kode Peminjam : ";
            cin >> transaksiPeminjaman[jumlahPeminjaman].kp;
            bool anggotaDitemukan = false;
            for (int j = 0; j < jumlahAnggota; ++j) {
                if (dataAnggota[j].kodeP == transaksiPeminjaman[jumlahPeminjaman].kp) {
                    cout << "Nama peminjam : " << dataAnggota[j].nama << endl;
                    anggotaDitemukan = true;
                    break;
                }
            }
            if (!anggotaDitemukan) {
                cout << "Data tidak ditemukan\n";
                return;
            }
            cout << "Kode buku : ";
            cin >> transaksiPeminjaman[jumlahPeminjaman].kb;
            bool bukuDitemukan = false;
            for (int k = 0; k < jumlahBuku; ++k) {
                if (daftarBuku[k].kodeB == transaksiPeminjaman[jumlahPeminjaman].kb) {
                    cout << "Judul buku : " << daftarBuku[k].judul << endl;
                    bukuDitemukan = true;
                    break;
                }
            }
            if (!bukuDitemukan) {
                cout << "Data tidak ditemukan\n";
                return;
            }
            cout << "Tanggal Pinjam : ";
            cin >> transaksiPeminjaman[jumlahPeminjaman].tglP;
            cout << "Tanggal Kembali : ";
            cin >> transaksiPeminjaman[jumlahPeminjaman].tglU;
            cout << endl;
            ++jumlahPeminjaman;
            cout << "Ingin menginputkan data lagi? (y/n) : ";
            char status;
            cin >> status;
            if (status != 'Y' && status != 'y') {
                break;
            }
        } while (true);
    }

    void pengembalianBuku() {
        int balik;
        cout << "Masukan kode peminjaman : ";
        cin >> balik;
        bool peminjamanDitemukan = false;
        for (int i = 0; i < jumlahPeminjaman; ++i) {
            if (transaksiPeminjaman[i].kp == balik) {
                cout << "Kode buku : " << transaksiPeminjaman[i].kb << endl;
                cout << "Tanggal Pinjam : " << transaksiPeminjaman[i].tglP << endl;
                cout << "Tanggal Kembali : " << transaksiPeminjaman[i].tglU << endl;
                peminjamanDitemukan = true;
                break;
            }
        }
        if (!peminjamanDitemukan) {
            cout << "Kode yang anda masukan salah\n";
        }
        cout << endl;
    }

    void rekapBuku() {
        cout << endl;
        for (int i = 0; i < jumlahPeminjaman; ++i) {
            cout << "Nomor Peminjaman : " << transaksiPeminjaman[i].noPinjam << endl;
            cout << "Kode Peminjam : " << transaksiPeminjaman[i].kp << endl;
            for (int j = 0; j < jumlahAnggota; ++j) {
                if (dataAnggota[j].kodeP == transaksiPeminjaman[i].kp) {
                    cout << "Nama Peminjam : " << dataAnggota[j].nama << endl;
                }
            }
            cout << "Kode Buku : " << transaksiPeminjaman[i].kb << endl;
            for (int k = 0; k < jumlahBuku; ++k) {
                if (daftarBuku[k].kodeB == transaksiPeminjaman[i].kb) {
                    cout << "Judul Buku : " << daftarBuku[k].judul << endl;
                }
            }
            cout << "Tanggal Pinjam : " << transaksiPeminjaman[i].tglP << endl;
            cout << "Tanggal Kembali : " << transaksiPeminjaman[i].tglU << endl << endl;
        }
        cout << "Ingin Kembali Ke Menu Utama? <Y/n> ";
        char status;
        cin >> status;
        if (status == 'Y' || status == 'y') {
            // system("cls"); // Commented out for portability
            menuUtama();
        } else {
            rekapBuku();
        }
    }
};

int main() {
    Perpustakaan perpustakaan;
    perpustakaan.garis();
    cout << "\tSelamat Datang Di Aplikasi Peminjaman Buku Perpustakaan\n";
    perpustakaan.garis();
    cout << endl;
    perpustakaan.login();
    perpustakaan.menuUtama();
    return 0;
}

