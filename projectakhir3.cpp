#include <bits/stdc++.h>
#include <iomanip>
using namespace std;

/*
  Aplikasi Kasir Kantin (Console GUI)
  - Support load data dengan format:
    JumlahWarung
    NamaWarung1
    JumlahMenu
    Menu1;Harga;Kategori
    Menu2;Harga;Kategori
    ...
  - Pilih warung berdasarkan nomor
  - Pilih menu, jumlah -> tambah ke pesanan
  - Pembayaran Cash / QRIS
*/

// ---------------------------------
// Class Menu
// ---------------------------------
class Menu {
private:
    string nama;
    int harga;
    string kategori;
public:
    Menu() : nama(""), harga(0), kategori("") {}
    Menu(const string &n, int h, const string &k) : nama(n), harga(h), kategori(k) {}

    string getNama() const { return nama; }
    int getHarga() const { return harga; }
    string getKategori() const { return kategori; }

    void setNama(const string &n) { nama = n; }
    void setHarga(int h) { harga = h; }
    void setKategori(const string &k) { kategori = k; }
};

// ---------------------------------
// Class Warung
// ---------------------------------
class Warung {
private:
    string nama;
    vector<Menu> menuList;
public:
    Warung() : nama("") {}
    Warung(const string &n) : nama(n) {}

    string getNama() const { return nama; }
    void setNama(const string &n) { nama = n; }

    void addMenu(const Menu &m) { menuList.push_back(m); }
    void editMenu(int idx, const Menu &m) {
        if (idx >= 0 && idx < (int)menuList.size()) menuList[idx] = m;
    }
    void removeMenu(int idx) {
        if (idx >= 0 && idx < (int)menuList.size()) menuList.erase(menuList.begin() + idx);
    }
    int menuCount() const { return (int)menuList.size(); }
    const vector<Menu>& getMenuList() const { return menuList; }
    vector<Menu>& getMenuList() { return menuList; }

    void listMenu() const {
        if (menuList.empty()) {
            cout << "  (Belum ada menu di warung ini)\n";
            return;
        }
        cout << "  Daftar Menu:\n";
        for (int i = 0; i < (int)menuList.size(); ++i) {
        cout << "   " << setw(2) << right << i+1 << ". "
         << left  << setw(20) << menuList[i].getNama()      // kolom Nama
         << " | Rp" << setw(7) << right << menuList[i].getHarga() // kolom Harga
         << " | " << left << setw(10) << menuList[i].getKategori() // kolom Kategori
         << "\n";
        }
    }
};

// ---------------------------------
// ItemPesanan & Pesanan
// ---------------------------------
struct ItemPesanan {
    Menu menu;
    int jumlah;
    ItemPesanan(const Menu &m, int j) : menu(m), jumlah(j) {}
    int subtotal() const { return menu.getHarga() * jumlah; }
};

class Pesanan {
private:
    int noMeja;
    vector<ItemPesanan> items;
public:
    Pesanan(int meja = 0) : noMeja(meja) {}
    void tambahItem(const Menu &m, int j) { items.emplace_back(m, j); }
    int totalHarga() const {
        int t = 0;
        for (const auto &it : items) t += it.subtotal();
        return t;
    }
    bool empty() const { return items.empty(); }

    void cetakNota(const string &metodeBayar) const {
        cout << "\n====== NOTA ======\n";
        cout << "Meja: " << noMeja << "\n";
        for (const auto &it : items) {
            cout << it.menu.getNama() << " x" << it.jumlah
                 << " = Rp" << it.subtotal() << "\n";
        }
        cout << "------------------\n";
        cout << "TOTAL: Rp" << totalHarga() << "\n";
        cout << "Metode: " << metodeBayar << "\n";
        auto t = std::time(nullptr);
        cout << "Waktu: " << std::asctime(std::localtime(&t));
        cout << "==================\n\n";
    }
};

// ---------------------------------
// KantinApp: core aplikasi
// ---------------------------------
class KantinApp {
private:
    vector<Warung> daftarWarung;
    vector<Pesanan> semuaPesanan;

    static string trim(const string &s) {
        size_t a = s.find_first_not_of(" \t\r\n");
        if (a == string::npos) return "";
        size_t b = s.find_last_not_of(" \t\r\n");
        return s.substr(a, b - a + 1);
    }

    static vector<string> split(const string &s, char delim) {
        vector<string> res;
        string cur;
        stringstream ss(s);
        while (getline(ss, cur, delim)) res.push_back(trim(cur));
        return res;
    }

public:
    KantinApp() {
        daftarWarung.clear();
    }

    // Load data dengan format seperti program pertama:
    // Baris 1: jumlah warung
    // Per warung:
    //   - Nama warung
    //   - Jumlah menu
    //   - Menu (NamaMenu;Harga;Kategori)
    void loadData(const string &filename = "data_kantin.txt") {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Tidak menemukan file " << filename << "\n";
            cout << "\nPastikan:\n";
            cout << "1. File sudah dibuat dengan format yang benar\n";
            cout << "2. Masukkan path lengkap file jika perlu\n";
            cout << "3. File ada di folder yang sama dengan program\n\n";
            return;
        }

        daftarWarung.clear();

        int jumlahWarung;
        file >> jumlahWarung;
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        for (int i = 0; i < jumlahWarung; i++) {
            string namaWarung;
            getline(file, namaWarung);
            namaWarung = trim(namaWarung);

            int jumlahMenu;
            file >> jumlahMenu;
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            Warung w(namaWarung);

            for (int j = 0; j < jumlahMenu; j++) {
                string line;
                getline(file, line);

                if (trim(line).empty()) { 
                    j--; 
                    continue; 
                }

                auto parts = split(line, ';');
                if (parts.size() < 3) continue;
                
                string namaMenu = parts[0];
                int harga = 0;
                try { harga = stoi(parts[1]); } catch (...) { harga = 0; }
                string kategori = parts[2];

                w.addMenu(Menu(namaMenu, harga, kategori));
            }

            daftarWarung.push_back(w);
        }

        file.close();
        cout << "Data berhasil dimuat! Total " << jumlahWarung << " warung.\n";
    }

    // Save data dengan format yang sama
    void saveData(const string &filename = "output.txt") {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Gagal membuat file " << filename << "\n";
            return;
        }

        file << daftarWarung.size() << "\n";

        for (const auto &w : daftarWarung) {
            file << w.getNama() << "\n";
            file << w.menuCount() << "\n";

            for (const auto &m : w.getMenuList()) {
                file << m.getNama() << ";" << m.getHarga() << ";" << m.getKategori() << "\n";
            }
        }

        file.close();
        cout << "Data disimpan ke " << filename << "\n";
    }

    // Buat file contoh otomatis
    void buatFileContoh() {
        string filename = "data_kantin.txt";
        ofstream file(filename);
        
        if (!file.is_open()) {
            cout << "Gagal membuat file!\n";
            return;
        }
        
        file << "3\n";
        file << "Warung Makan Bu Ida\n";
        file << "5\n";
        file << "Nasi Goreng;15000;Makanan\n";
        file << "Mie Goreng;12000;Makanan\n";
        file << "Ayam Geprek;20000;Makanan\n";
        file << "Es Teh Manis;5000;Minuman\n";
        file << "Jus Jeruk;8000;Minuman\n";
        file << "Kantin Teknik\n";
        file << "4\n";
        file << "Nasi Uduk;10000;Makanan\n";
        file << "Soto Ayam;15000;Makanan\n";
        file << "Bakso;13000;Makanan\n";
        file << "Kopi Hitam;5000;Minuman\n";
        file << "Warung Kopi Angkringan\n";
        file << "4\n";
        file << "Kopi Susu;6000;Minuman\n";
        file << "Kopi Hitam;4000;Minuman\n";
        file << "Nasi Kucing;3000;Makanan\n";
        file << "Gorengan;2000;Snack\n";
        
        file.close();
        
        cout << "File contoh 'data_kantin.txt' berhasil dibuat!\n";
        cout << "Sekarang Anda bisa load data dari file tersebut (pilih menu 6).\n";
    }

    void menuUtama() {
        int pilihan = -1;
        cout << "===========================================\n";
        cout << "  SELAMAT DATANG DI APLIKASI KASIR KANTIN\n";
        cout << "===========================================\n\n";
        
        while (true) {
            cout << "\n==== MENU UTAMA ====\n";
            cout << "1. Lihat Warung & Menu\n";
            cout << "2. Kelola Warung (Tambah/Edit/Hapus)\n";
            cout << "3. Kelola Menu Warung\n";
            cout << "4. Buat Pesanan (Transaksi)\n";
            cout << "5. Lihat History Pesanan\n";
            cout << "6. Load Data dari File\n";
            cout << "0. Keluar\n";
            cout << "Pilih: ";
            
            if (!(cin >> pilihan)) { 
                cin.clear(); 
                cin.ignore(10000,'\n'); 
                pilihan = -1; 
            }

            switch (pilihan) {
                case 1: tampilkanWarungDanMenu(); break;
                case 2: menuKelolaWarung(); break;
                case 3: menuKelolaMenu(); break;
                case 4: buatPesananFlow(); break;
                case 5: tampilkanSemuaPesanan(); break;
                case 6: {
                    cin.ignore(1000, '\n');
                    cout << "Masukkan nama file: ";
                    string fname;
                    getline(cin, fname);
                    fname = trim(fname);
                    if (fname.empty()) {
                        cout << "Nama file tidak boleh kosong!\n";
                        break;
                    }
                    loadData(fname);
                    break;
                }
                case 0:
                    cout << "Terima kasih telah menggunakan aplikasi!\n";
                    return;
                default:
                    cout << "Pilihan tidak valid.\n";
            }
        }
    }

    void tampilkanWarungDanMenu() const {
        if (daftarWarung.empty()) {
            cout << "\nBelum ada warung. Load data terlebih dahulu (menu 6)!\n";
            return;
        }
        
        cout << "\n--- Daftar Warung ---\n";
        for (int i = 0; i < (int)daftarWarung.size(); ++i) {
            cout << i+1 << ". " << daftarWarung[i].getNama() << " ("
                 << daftarWarung[i].menuCount() << " menu)\n";
        }
        cout << "Pilih nomor warung untuk melihat menu (0 = kembali): ";
        int idx; 
        if (!(cin >> idx)) { 
            cin.clear(); 
            cin.ignore(10000,'\n'); 
            return; 
        }
        if (idx <= 0 || idx > (int)daftarWarung.size()) return;
        cout << "\n== Menu " << daftarWarung[idx-1].getNama() << " ==\n";
        daftarWarung[idx-1].listMenu();
    }

    void menuKelolaWarung() {
        while (true) {
            cout << "\n-- Kelola Warung --\n";
            cout << "1. Tambah Warung\n";
            cout << "2. Edit Warung\n";
            cout << "3. Hapus Warung\n";
            cout << "4. Lihat Semua Warung\n";
            cout << "0. Kembali\n";
            cout << "Pilih: ";
            int p; 
            if (!(cin >> p)) { 
                cin.clear(); 
                cin.ignore(10000,'\n'); 
                p = -1; 
            }
            
            if (p == 1) {
                cin.ignore(1000,'\n');
                cout << "Nama Warung baru: ";
                string nama; 
                getline(cin, nama);
                daftarWarung.push_back(Warung(trim(nama)));
                cout << "Warung \"" << trim(nama) << "\" berhasil ditambahkan.\n";
            } else if (p == 2) {
                tampilkanDaftarWarung();
                if (daftarWarung.empty()) continue;
                cout << "Pilih nomor warung untuk edit (0 = batal): ";
                int id; 
                if (!(cin >> id)) { 
                    cin.clear(); 
                    cin.ignore(10000,'\n'); 
                    continue; 
                }
                if (id <= 0 || id > (int)daftarWarung.size()) continue;
                cin.ignore(1000,'\n');
                cout << "Nama baru: ";
                string nama; 
                getline(cin, nama);
                daftarWarung[id-1].setNama(trim(nama));
                cout << "Warung berhasil diedit.\n";
            } else if (p == 3) {
                tampilkanDaftarWarung();
                if (daftarWarung.empty()) continue;
                cout << "Pilih nomor warung untuk hapus (0 = batal): ";
                int id; 
                if (!(cin >> id)) { 
                    cin.clear(); 
                    cin.ignore(10000,'\n'); 
                    continue; 
                }
                if (id <= 0 || id > (int)daftarWarung.size()) continue;
                string namaWarung = daftarWarung[id-1].getNama();
                daftarWarung.erase(daftarWarung.begin() + (id-1));
                cout << "Warung \"" << namaWarung << "\" berhasil dihapus.\n";
            } else if (p == 4) {
                tampilkanDaftarWarung();
            } else if (p == 0) {
                break;
            } else {
                cout << "Pilihan tidak valid.\n";
            }
        }
    }

    void tampilkanDaftarWarung() const {
        if (daftarWarung.empty()) {
            cout << "\nBelum ada warung.\n";
            return;
        }
        cout << "\nDaftar Warung:\n";
        for (int i = 0; i < (int)daftarWarung.size(); ++i) {
            cout << " " << i+1 << ". " << daftarWarung[i].getNama()
                 << " (" << daftarWarung[i].menuCount() << " menu)\n";
        }
    }

    void menuKelolaMenu() {
        tampilkanDaftarWarung();
        if (daftarWarung.empty()) return;
        
        cout << "Pilih warung (0 = batal): ";
        int id; 
        if (!(cin >> id)) { 
            cin.clear(); 
            cin.ignore(10000,'\n'); 
            return; 
        }
        if (id <= 0 || id > (int)daftarWarung.size()) return;
        Warung &w = daftarWarung[id-1];

        while (true) {
            cout << "\n-- Kelola Menu Warung: " << w.getNama() << " --\n";
            cout << "1. Tambah Menu\n";
            cout << "2. Edit Menu\n";
            cout << "3. Hapus Menu\n";
            cout << "4. Lihat Menu\n";
            cout << "0. Kembali\n";
            cout << "Pilih: ";
            int p; 
            if (!(cin >> p)) { 
                cin.clear(); 
                cin.ignore(10000,'\n'); 
                p = -1; 
            }

            if (p == 1) {
                cin.ignore(1000,'\n');
                string nama, kat; 
                int harga;
                cout << "Nama menu: "; 
                getline(cin, nama);
                cout << "Harga (angka): "; 
                cin >> harga; 
                cin.ignore(1000,'\n');
                cout << "Kategori: "; 
                getline(cin, kat);
                w.addMenu(Menu(trim(nama), harga, trim(kat)));
                cout << "Menu \"" << trim(nama) << "\" berhasil ditambahkan.\n";
            } else if (p == 2) {
                w.listMenu();
                if (w.menuCount() == 0) continue;
                cout << "Pilih nomor menu untuk edit (0 = batal): ";
                int mid; 
                if (!(cin >> mid)) { 
                    cin.clear(); 
                    cin.ignore(10000,'\n'); 
                    continue; 
                }
                if (mid <= 0 || mid > w.menuCount()) continue;
                cin.ignore(1000,'\n');
                string nama, kat; 
                int harga;
                cout << "Nama menu baru: "; 
                getline(cin, nama);
                cout << "Harga baru: "; 
                cin >> harga; 
                cin.ignore(1000,'\n');
                cout << "Kategori baru: "; 
                getline(cin, kat);
                w.editMenu(mid-1, Menu(trim(nama), harga, trim(kat)));
                cout << "Menu berhasil diedit.\n";
            } else if (p == 3) {
                w.listMenu();
                if (w.menuCount() == 0) continue;
                cout << "Pilih nomor menu untuk hapus (0 = batal): ";
                int mid; 
                if (!(cin >> mid)) { 
                    cin.clear(); 
                    cin.ignore(10000,'\n'); 
                    continue; 
                }
                if (mid <= 0 || mid > w.menuCount()) continue;
                string namaMenu = w.getMenuList()[mid-1].getNama();
                w.removeMenu(mid-1);
                cout << "Menu \"" << namaMenu << "\" berhasil dihapus.\n";
            } else if (p == 4) {
                w.listMenu();
            } else if (p == 0) {
                break;
            } else {
                cout << "Pilihan tidak valid.\n";
            }
        }
    }

    void buatPesananFlow() {
        if (daftarWarung.empty()) {
            cout << "\nBelum ada warung. Load data terlebih dahulu!\n";
            return;
        }
        
        cout << "\n-- Buat Pesanan --\n";
        int meja;
        cout << "Nomor meja: ";
        if (!(cin >> meja)) { 
            cin.clear(); 
            cin.ignore(10000,'\n'); 
            cout << "Input invalid.\n"; 
            return; 
        }

        Pesanan pesanan(meja);

        while (true) {
            cout << "\nPilih Warung (0 untuk checkout):\n";
            for (int i = 0; i < (int)daftarWarung.size(); ++i) {
                cout << " " << i+1 << ". " << daftarWarung[i].getNama() << "\n";
            }
            cout << "Pilih: ";
            int pilihW; 
            if (!(cin >> pilihW)) { 
                cin.clear(); 
                cin.ignore(10000,'\n'); 
                continue; 
            }
            if (pilihW == 0) break;
            if (pilihW < 1 || pilihW > (int)daftarWarung.size()) {
                cout << "Pilihan warung tidak valid.\n";
                continue;
            }
            
            Warung &w = daftarWarung[pilihW-1];
            if (w.menuCount() == 0) {
                cout << "Warung ini belum punya menu.\n";
                continue;
            }
            
            cout << "\nMenu " << w.getNama() << ":\n";
            w.listMenu();
            cout << "Pilih nomor menu (0 = batal): ";
            int mid; 
            if (!(cin >> mid)) { 
                cin.clear(); 
                cin.ignore(10000,'\n'); 
                continue; 
            }
            if (mid == 0) continue;
            if (mid < 1 || mid > w.menuCount()) {
                cout << "Pilihan menu tidak valid.\n";
                continue;
            }
            
            cout << "Jumlah: ";
            int jumlah; 
            if (!(cin >> jumlah)) { 
                cin.clear(); 
                cin.ignore(10000,'\n'); 
                cout << "Jumlah invalid.\n"; 
                continue; 
            }
            if (jumlah <= 0) { 
                cout << "Jumlah harus > 0\n"; 
                continue; 
            }
            
            Menu chosen = w.getMenuList()[mid-1];
            pesanan.tambahItem(chosen, jumlah);
            cout << "\"" << chosen.getNama() << "\" x" << jumlah << " ditambah ke pesanan!\n";

            cout << "Tambah item lain? (y/n): ";
            char c; 
            cin >> c;
            if (c == 'n' || c == 'N') break;
        }

        if (pesanan.empty()) {
            cout << "Tidak ada item di pesanan. Transaksi dibatalkan.\n";
            return;
        }

        cout << "\n--- Checkout ---\n";
        cout << "Total yang harus dibayar: Rp" << pesanan.totalHarga() << "\n";
        cout << "Pilih metode pembayaran:\n";
        cout << "1. Cash\n2. QRIS\nPilih: ";
        int metode; 
        if (!(cin >> metode)) { 
            cin.clear(); 
            cin.ignore(10000,'\n'); 
            metode = 1; 
        }
        
        if (metode == 1) {
            cout << "Masukkan jumlah uang (Rp): ";
            int bayar; 
            if (!(cin >> bayar)) { 
                cin.clear(); 
                cin.ignore(10000,'\n'); 
                cout << "Input invalid.\n"; 
                return; 
            }
            int total = pesanan.totalHarga();
            if (bayar < total) {
                cout << "Uang tidak cukup. Transaksi dibatalkan.\n";
                return;
            }
            int kembalian = bayar - total;
            pesanan.cetakNota("Cash (bayar: Rp" + to_string(bayar) + ", kembali: Rp" + to_string(kembalian) + ")");
            cout << "Kembalian: Rp" << kembalian << "\n";
        } else {
            pesanan.cetakNota("QRIS");
            cout << "Scan QRIS selesai.\n";
        }

        semuaPesanan.push_back(pesanan);
        cout << "Transaksi selesai. Pesanan disimpan ke history.\n";
    }

    void tampilkanSemuaPesanan() const {
        if (semuaPesanan.empty()) {
            cout << "Belum ada pesanan.\n";
            return;
        }
        cout << "\n-- History Pesanan --\n";
        for (int i = 0; i < (int)semuaPesanan.size(); ++i) {
            cout << "\nPesanan ke-" << i+1 << ":\n";
            semuaPesanan[i].cetakNota("History");
        }
    }
};

// ---------------------------------
// main
// ---------------------------------
int main() {
    KantinApp app;
    app.menuUtama();
    return 0;
}