#include <iostream>
#include <fstream>

using namespace std;

// Struct Barang
struct Barang{
    string kode;
    string nama;
    int stok;
    int harga;
};

Barang gudang[100];
int jumlahBarang = 0;

string namaFile = "data_gudang.txt";

// Membaca data dari file
int bacaData(){

    ifstream file(namaFile.c_str());

    jumlahBarang = 0;

    while(file >> gudang[jumlahBarang].kode){

        file.ignore();

        getline(file, gudang[jumlahBarang].nama);

        file >> gudang[jumlahBarang].stok;
        file >> gudang[jumlahBarang].harga;

        jumlahBarang++;
    }

    file.close();

    return jumlahBarang;
}

// Menyimpan data ke file
void simpanData(){

    ofstream file(namaFile.c_str());

    for(int i=0;i<jumlahBarang;i++){

        file << gudang[i].kode << endl;
        file << gudang[i].nama << endl;
        file << gudang[i].stok << endl;
        file << gudang[i].harga << endl;
    }

    file.close();
}

// Bubble Sort berdasarkan kode
void bubbleSort(){

    Barang temp;

    for(int i=0;i<jumlahBarang-1;i++){

        for(int j=0;j<jumlahBarang-i-1;j++){

            if(gudang[j].kode > gudang[j+1].kode){

                temp = gudang[j];
                gudang[j] = gudang[j+1];
                gudang[j+1] = temp;
            }
        }
    }
}

// Tambah Barang
void tambahBarang(){

    char lagi;

    do{

        cout << "\n=== Tambah Barang ===\n";

        cin.ignore();

        cout << "Kode Barang : ";
        getline(cin,gudang[jumlahBarang].kode);

        cout << "Nama Barang : ";
        getline(cin,gudang[jumlahBarang].nama);

        cout << "Stok : ";
        cin >> gudang[jumlahBarang].stok;

        cout << "Harga : ";
        cin >> gudang[jumlahBarang].harga;

        jumlahBarang++;

        cout << "\nTambah lagi? (y/n) : ";
        cin >> lagi;

    }while(lagi=='y' || lagi=='Y');

    simpanData();

    cout << "\nData berhasil disimpan!\n";
}

// Tampilkan Barang
void tampilBarang(){

    bacaData();

    if(jumlahBarang==0){

        cout << "\nData masih kosong!\n";
        return;
    }

    Barang *ptr = gudang;

    cout << "\n===== DATA BARANG =====\n";

    for(int i=0;i<jumlahBarang;i++){

        cout << "\nData Ke-" << i+1 << endl;
        cout << "Kode  : " << (ptr+i)->kode << endl;
        cout << "Nama  : " << (ptr+i)->nama << endl;
        cout << "Stok  : " << (ptr+i)->stok << endl;
        cout << "Harga : " << (ptr+i)->harga << endl;
    }
}

// Cari Barang (Binary Search)
void cariBarang(){

    bacaData();

    if(jumlahBarang==0){

        cout << "\nData masih kosong!\n";
        return;
    }

    bubbleSort();

    string target;

    cin.ignore();

    cout << "\nMasukkan Kode Barang : ";
    getline(cin,target);

    int kiri = 0;
    int kanan = jumlahBarang - 1;
    int ketemu = -1;

    while(kiri <= kanan){

        int tengah = (kiri + kanan)/2;

        if(gudang[tengah].kode == target){

            ketemu = tengah;
            break;
        }

        else if(gudang[tengah].kode < target){

            kiri = tengah + 1;
        }

        else{

            kanan = tengah - 1;
        }
    }

    if(ketemu == -1){

        cout << "\nBarang tidak ditemukan!\n";
    }

    else{

        cout << "\nBarang ditemukan!\n";
        cout << "Kode  : " << gudang[ketemu].kode << endl;
        cout << "Nama  : " << gudang[ketemu].nama << endl;
        cout << "Stok  : " << gudang[ketemu].stok << endl;
        cout << "Harga : " << gudang[ketemu].harga << endl;
    }
}

// Sort Data
void sortBarang(){

    bacaData();

    if(jumlahBarang==0){

        cout << "\nData masih kosong!\n";
        return;
    }

    bubbleSort();

    cout << "\n===== DATA TERURUT =====\n";

    for(int i=0;i<jumlahBarang;i++){

        cout << "\nKode  : " << gudang[i].kode << endl;
        cout << "Nama  : " << gudang[i].nama << endl;
        cout << "Stok  : " << gudang[i].stok << endl;
        cout << "Harga : " << gudang[i].harga << endl;
    }
}

// Barang Keluar
void barangKeluar(){

    bacaData();

    string kode;

    int keluar;

    cin.ignore();

    cout << "\nKode Barang : ";
    getline(cin,kode);

    bool ditemukan = false;

    for(int i=0;i<jumlahBarang;i++){

        if(gudang[i].kode == kode){

            ditemukan = true;

            cout << "Jumlah Keluar : ";
            cin >> keluar;

            if(keluar > gudang[i].stok){

                cout << "\nStok tidak cukup!\n";
                return;
            }

            gudang[i].stok -= keluar;

            simpanData();

            cout << "\nBarang berhasil keluar!\n";
        }
    }

    if(!ditemukan){

        cout << "\nBarang tidak ditemukan!\n";
    }
}

// Rekursif Total Stok
int totalStok(int index){

    if(index == jumlahBarang){

        return 0;
    }

    return gudang[index].stok + totalStok(index+1);
}

int main(){

    int pilih;

    do{

        cout << "\n=======================================";
        cout << "\n SISTEM MANAJEMEN GUDANG SPPG SLEMAN 1 ";
        cout << "\n=======================================";
        cout << "\n1. Tambah Barang";
        cout << "\n2. Tampilkan Barang";
        cout << "\n3. Cari Barang";
        cout << "\n4. Urutkan Barang";
        cout << "\n5. Barang Keluar";
        cout << "\n6. Total Stok";
        cout << "\n7. Exit";
        cout << "\nPilihan : ";

        if(!(cin >> pilih)){

            cin.clear();
            cin.ignore(1000,'\n');

            cout << "\nInput harus angka!\n";
            continue;
        }

        switch(pilih){

        case 1:
            tambahBarang();
            break;

        case 2:
            tampilBarang();
            break;

        case 3:
            cariBarang();
            break;

        case 4:
            sortBarang();
            break;

        case 5:
            barangKeluar();
            break;

        case 6:
            bacaData();
            cout << "\nTotal Stok : "
                 << totalStok(0) << endl;
            break;

        case 7:
            cout << "\nProgram selesai...\n";
            break;

        default:
            cout << "\nMenu tidak tersedia!\n";
        }

    }while(pilih != 7);

    return 0;
}
