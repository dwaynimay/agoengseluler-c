#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void LoginAdmin();
    void DashboardAdmin();
        void AksesEditUser();
            void TampilkanUser();
            void TambahkanUser();
            void CariUser();
            void EditUser();
                void UbahPassword();
                void HapusUser();
        void AksesEditBarang();
            void TampilkanBarang();
            void TambahkanBarang();
            void CariBarang();
            void EditBarang();
                void UbahHarga();
                void HapusBarang();
            void Pembayaran();

void BubbleSortUser();
void PenampilBubbleSortUser();

void BubbleSortBarang();
void PenampilBubbleSortBarang();

void SequentialSearch();

void LoginUser();
    void DashboardUser();
        void ListStockBarang();
            void BeliBarang();
                void TambahkanKeranjang();
            void KeranjangBarang();
            void EditKeranjangBarang();


FILE *DaftarAkunUser;
FILE *DaftarAkunUser_backup;

FILE *DaftarStockBarang;
FILE *DaftarStockBarang_backup;

FILE *DaftarStockBarang_Keranjang;
FILE *DaftarStockBarang_Keranjang_backup;

struct DataUser// untuk user
{
    char nama[50], username[50], password[50];
}AkunUser[1000];

struct DataBarang// untuk barang
{
    char id[50];
    char nama[50];
    long int harga, jumlah;
}StockBarang[1000];

struct DataUser Temp;
struct DataUser User;

struct DataBarang Temp2;
struct DataBarang Barang;

char IdBarang[50];

int main (){//manu utama pertama kali masuk
    system("cls");

    int menu;

    printf("===============================\n");
    printf("===== ~~ AGOENG SELULER ~~ =====\n");
    printf("===============================\n\n");
    printf("  1. Login sebagai ADMIN\n");
    printf("  2. Login sebagai USER\n\n");
    printf("  00. Keluar\n\n");
    printf("===============================\n");
    printf("pilih menu /> "); scanf("%d", &menu); getchar();

    switch (menu)
    {
    case 1:
        system("cls");
        LoginAdmin(1);
        break;
    case 2:
        system("cls");
        LoginUser(1);
        break;
    default:
        printf("===============================\n");
        printf("Anda telah keluar dari Program\n\tTerimakasih!!\n");
        exit(EXIT_SUCCESS);
        break;
    }

    return 0;
}

void LoginAdmin(int percobaan) {//login sebagai admin cabang dari menu utama
    char username[50], password[50];

    printf("===== ~~ AGOENG SELULER ~~ =====\n");
    printf("===     ~ Login Admin ~     ===\n\n");
    printf("Username: "); gets(username);
    printf("Password: "); gets(password);

    if (strcmp(username, "username")==0 && strcmp(password, "password")==0)
    {
        printf("\n===============================\n");
        printf("Anda berhasil login sebagai Admin!!\n");
        system("pause");
        system("cls");
        DashboardAdmin();
    } else
    {
        printf("\n===============================\n");
        printf("Anda gagal login!! %d Lagi!!\nUsername atau Password salah!!\n", 3-percobaan);
        if (percobaan < 3)
        {
            system("pause");
            system("cls");
            LoginAdmin(percobaan+1);
        } else
        {
            printf("===============================\n");
            printf("Anda telah terlalu banyak mencoba untuk login\nAkun anda telah diamankan. Terimakasih!!\n");
            system("pause");
            main();
        }
    }
}

void DashboardAdmin() {//menu admin untuk menyeting user dan barang
    int menu;

    printf("\n===== ~~ AGOENG SELULER ~~ =====\n");
    printf("===   ~ Dashboard Admin ~   ===\n\n");
    printf("  1. User Setup\n");
    printf("  2. Stock Barang Setup\n\n");
    printf("  00. Keluar\n\n");;
    printf("===============================\n");
    printf("pilih menu /> "); scanf("%d", &menu); getchar();

    switch (menu)
    {
    case 1:
        AksesEditUser();
        break;
    case 2:
        AksesEditBarang();
        break;
    case 00:
        printf("===============================\n");
        printf("Anda telah keluar dari Program\n\tTerimakasih!!\n");
        exit(EXIT_SUCCESS);
        break;
    default:
        printf("Inputan anda tidak ada dalam menu!!");
        system("pause");
        system("cls");
        DashboardAdmin();
        break;
    }
}

void AksesEditUser() {///menu untuk mengedit user cabang dari login admin
    int menu;

    printf("\n===== ~~ AGOENG SELULER ~~ =====\n");
    printf("===     ~ User  Setup ~     ===\n\n");
    printf("  1. Tampilkan User\n");
    printf("  2. Tambahkan User\n");
    printf("  3. Cari User\n");
    printf("  4. Edit User\n\n");
    printf("  99. Kembali\n");
    printf("  00. Keluar\n\n");
    printf("===============================\n");
    printf("pilih menu /> "); scanf("%d", &menu); getchar();

    switch (menu)
    {
    case 1:
        TampilkanUser();
        break;
    case 2:
        TambahkanUser();
        break;
    case 3:
        CariUser();
        break;
    case 4:
        EditUser();
        break;
    case 00:
        printf("===============================\n");
        printf("Anda telah keluar dari Program\n\tTerimakasih!!\n");
        exit(EXIT_SUCCESS);
        break;
    default:
        system("cls");
        DashboardAdmin();
        break;
    }
}

void TampilkanUser() {//menampilkan akun user secara terurut dengan bubblesort
    int banyakuser = 0;

    DaftarAkunUser = fopen("Daftar Akun User.dat", "rb");
    
    if (DaftarAkunUser == NULL)
    {
        printf("User Belum diTambahkan!!!\n");
        system("pause");
        AksesEditUser();
    }

    while (fread(&AkunUser[banyakuser],sizeof(struct DataUser), 1, DaftarAkunUser)==1)
    { 
        banyakuser++;
    }
    
    fclose(DaftarAkunUser);

    BubbleSortUser(banyakuser, AkunUser);
    printf("\n       Daftar Akun User\n");
    PenampilBubbleSortUser(banyakuser, AkunUser);
    system("pause");
    AksesEditUser();
}

void TambahkanUser() {//menambahkan akun user
    DaftarAkunUser = fopen("Daftar Akun User.dat", "ab");
    
    printf("\nMasukan Biodata User\n");
    printf("Nama     : "); gets(User.nama);
    printf("Username : "); gets(User.username);
    printf("Password : "); gets(User.password);
    printf("\n");
    
    fwrite(&User, sizeof(struct DataUser), 1, DaftarAkunUser);

    fclose(DaftarAkunUser);

    printf("===============================\n");
    printf("Akun User berhasil ditamahkan!!\n");
    system("pause");
    AksesEditUser();
}

void CariUser() {//mencari akun user
    char cariakun[50];
    int ditemukan = 0;

    DaftarAkunUser = fopen("Daftar Akun User.dat", "rb");
    
    printf("\nMasukkan Username yang Ingin Dicari\n"); 
    printf("/> "); gets(cariakun);

    while (fread(&User,sizeof(struct DataUser), 1, DaftarAkunUser)==1)
    { 
        if (strcmp(User.username, cariakun) ==0)
        {
            ditemukan = 1;
            printf("\n-------------------------\n");
            printf("Nama     : %s\n", User.nama);
            printf("Username : %s\n", User.username);
            printf("Password : %s\n", User.password);
            printf("-------------------------\n");
            printf("\n ");
            break;
        }
    }

    if (ditemukan != 1)
    {
        printf("\n===============================\n");
        printf("Akun User %s tidak ditemukan!!\n", cariakun);
    }

    fclose(DaftarAkunUser);
    system("pause");
    AksesEditUser(); 
}

void EditUser() {//menedit akun user dapat mengapus atau mengganti password
    int menu;

    printf("\n===== ~~ AGOENG SELULER ~~ =====\n");
    printf("===      ~ Edit User ~      ===\n\n");
    printf("  1. Ubah Password\n");
    printf("  2. Hapus User\n\n");
    printf("  99. Kembali\n");
    printf("  00. Keluar\n\n");
    printf("===============================\n");
    printf("pilih menu /> "); scanf("%d", &menu); getchar();

    switch (menu)
    {
    case 1:
        UbahPassword();
        break;
    case 2:
        HapusUser();
        break;
    case 00:
        printf("===============================\n");
        printf("Anda telah keluar dari Program\n\tTerimakasih!!\n");
        exit(EXIT_SUCCESS);
        break;
    default:
        AksesEditUser();
        break;
    }
}

void UbahPassword(){//mengubah password user
    DaftarAkunUser = fopen("Daftar Akun User.dat", "rb+");

    char cariakun[50], passwordbaru[50];
    int ditemukan = 0;

    printf("\nMasukkan Username yang Ingin Diubah Passwordnya\n"); 
    printf("/> "); gets(cariakun);
    
    while (fread(&User,sizeof(struct DataUser), 1, DaftarAkunUser)==1)
    { 
        if (strcmp(User.username, cariakun) ==0)
        {
            ditemukan = 1;
            printf("\n-------------------------\n");
            printf("Nama     : %s\n", User.nama);
            printf("Username : %s\n", User.username);
            printf("Password : "); gets(passwordbaru);

            fseek(DaftarAkunUser, -(long long)sizeof(struct DataUser), SEEK_CUR);
            strcpy(User.password, passwordbaru);
            fwrite(&User, sizeof(struct DataUser), 1, DaftarAkunUser);

            printf("-------------------------\n");
            break;
        }
    }

    fclose(DaftarAkunUser);
        
    if (ditemukan==1)
    {
        printf("\n===============================\n");
        printf("Akun User %s berhasil diubah!!\n", cariakun);
    } else
    {
        printf("\n===============================\n");
        printf("Akun User %s tidak ditemukan dalam database!!\n", cariakun);
    }
    system("pause");
    AksesEditUser();
}

void HapusUser() {//menghapus password user
    char hapusakun[50];
    int ditemukan = 0;

    DaftarAkunUser = fopen("Daftar Akun User.dat", "rb");
    DaftarAkunUser_backup= fopen("Daftar Akun User Backup.dat", "wb");

    printf("\nMasukkan Username Akun yang Ingin dihapus\n"); 
    printf("/> "); gets(hapusakun);
    
    while (fread(&User,sizeof(struct DataUser), 1, DaftarAkunUser)==1)
    {
        if (strcmp(User.username, hapusakun) !=0)
        {
            fwrite(&User, sizeof(struct DataUser), 1, DaftarAkunUser_backup);
        } else
        {
            ditemukan = 1;
        }
    }

    fclose(DaftarAkunUser);
    fclose(DaftarAkunUser_backup);

    remove("Daftar Akun User.dat");
    rename("Daftar Akun User Backup.dat", "Daftar Akun User.dat");
        
    if (ditemukan==1)
    {
        printf("\n===============================\n");
        printf("Akun User %s berhasil dihapus!!\n", hapusakun);
    } else
    {
        printf("\n===============================\n");
        printf("Akun User %s tidak ditemukan dalam database!!\n", hapusakun);
    }

    system("pause");
    AksesEditUser();
}

void BubbleSortUser(int banyakuser, struct DataUser AkunUser[]) {// bubblesort uuntuk menampilkan akun user
    int i, j;

    for (i = 0; i < banyakuser; i++)
    {
        for (j = 0; j < banyakuser -i -1; j++)
        {
            if (strcmp(AkunUser[j].nama, AkunUser[j +1].nama) >0)
            {
                Temp = AkunUser[j];
                AkunUser[j] = AkunUser[j +1];
                AkunUser[j +1] = Temp;
            }
        }
    }
}

void PenampilBubbleSortUser(int banyakuser, struct DataUser AkunUser[]) {//menampilkan hasil bubblesort akun user
    int i;

    for (i = 0; i < banyakuser; i++)
    {
        printf("\n%d. -------------------------\n", i +1);
        printf("Nama     : %s\n", AkunUser[i].nama);
        printf("Username : %s\n", AkunUser[i].username);
        printf("Password : %s\n", AkunUser[i].password);
        printf("\n");
    }
}


void AksesEditBarang() {//menu untuk mengedit barang yang dijual
    int menu;

    printf("\n===== ~~ AGOENG SELULER ~~ =====\n");
    printf("===    ~ Barang  Setup ~    ===\n\n");
    printf("  1. Tampilkan Barang\n");
    printf("  2. Tambahkan Barang\n");
    printf("  3. Cari Barang\n");
    printf("  4. Edit Barang\n\n");
    printf("  99. Kembali\n");
    printf("  00. Keluar\n\n");
    printf("===============================\n");
    printf("pilih menu /> "); scanf("%d", &menu); getchar();

    switch (menu)
    {
    case 1:
        TampilkanBarang();
        break;
    case 2:
        TambahkanBarang();
        break;
    case 3:
        CariBarang();
        break;
    case 4:
        EditBarang();
        break;
    case 00:
        printf("===============================\n");
        printf("Anda telah keluar dari Program\n\tTerimakasih!!\n");
        exit(EXIT_SUCCESS);
        break;
    default:
        system("cls");
        DashboardAdmin();
        break;
    }
}

void TampilkanBarang() {//menamilkan secara terurut barang menggunakan bubble sort
    int banyakbarang = 0, i, j;

    DaftarStockBarang = fopen("Daftar Stock Barang.dat", "rb");
    
    if (DaftarStockBarang == NULL)
    {
        printf("Barang Belum diTambahkan!!!\n");
        system("pause");
        AksesEditBarang();
    }

    while (fread(&StockBarang[banyakbarang],sizeof(struct DataBarang), 1, DaftarStockBarang)==1)
    { 
        banyakbarang++;
    }
        
    fclose(DaftarStockBarang);

    BubbleSortBarang(banyakbarang, StockBarang);
    printf("\n       Daftar Barang\n");
    PenampilBubbleSortBarang(banyakbarang, StockBarang);
    system("pause");
    AksesEditBarang();
}

void TambahkanBarang() {//menambahkan barang ke stok yang ingin di jual
    DaftarStockBarang = fopen("Daftar Stock Barang.dat", "ab");

    printf("\nMasukan Biodata Barang\n");
    printf("Nama     : "); gets(Barang.nama);
    printf("Harga    : Rp."); scanf("%ld", &Barang.harga); getchar();
    // printf("Jumlah   : "); scanf("%ld", &Barang.jumlah); getchar();
    printf("\n");

    fwrite(&Barang, sizeof(struct DataBarang), 1, DaftarStockBarang);

    fclose(DaftarStockBarang);

    printf("===============================\n");
    printf("Stock Barang berhasil ditambahkan!!\n");
    system("pause");
    AksesEditBarang();
}

void CariBarang() {//mencari barang dalam stok yang ada
    char caribarang[50];
    int ditemukan = 0;

    DaftarStockBarang = fopen("Daftar Stock Barang.dat", "rb");

    printf("\nMasukkan Nama Barang yang Ingin Dicari\n"); 
    printf("/> "); gets(caribarang);

    while (fread(&Barang,sizeof(struct DataBarang), 1, DaftarStockBarang)==1)
    { 
        if (strcmp(Barang.nama, caribarang) ==0)
        {
            printf("\n-------------------------\n");
            printf("Nama     : %s\n", Barang.nama);
            printf("Harga    : Rp. %ld\n", Barang.harga);
            printf("Jumlah   : %ld\n", Barang.jumlah);
            printf("\n-------------------------\n");
            printf("\n");
            ditemukan = 1;
        }
        
    }
        if (!ditemukan)
    {
        printf("\n===============================\n");
        printf("Stock Barang %s tidak ditemukan!!\n", caribarang);

        system("pause");;
        AksesEditBarang();
    }

    fclose(DaftarStockBarang);
    system("pause");
    AksesEditBarang();  
}

void EditBarang() {//menedit barang yang ingin dijual
    int menu;

    printf("\n===== ~~ AGOENG SELULER ~~ =====\n");
    printf("===     ~ Edit Barang ~     ===\n\n");
    printf("  1. Ubah Harga\n");
    printf("  2. Hapus Barang\n\n");
    printf("  99. Kembali\n");
    printf("  00. Keluar\n\n");
    printf("===============================\n");
    printf("pilih menu /> "); scanf("%d", &menu); getchar();

    switch (menu)
    {
    case 1:
        UbahHarga();
        break;
    case 2:
        HapusBarang();
        break;
    case 00:
        printf("===============================\n");
        printf("Anda telah keluar dari Program\n\tTerimakasih!!\n");
        exit(EXIT_SUCCESS);
        break;
    default:
        AksesEditBarang();
        break;
    }
}

void UbahHarga(){//mengubah harga barang
    char caribarang[50];
    int ditemukan = 0;

    DaftarStockBarang = fopen("Daftar Stock Barang.dat", "rb+");

    printf("\nMasukkan Nama Barang yang Ingin Diubah Harganya\n"); 
    printf("/> "); gets(caribarang);
    
    while (fread(&Barang,sizeof(struct DataBarang), 1, DaftarStockBarang)==1)
    { 
        if (strcmp(Barang.nama, caribarang) ==0)
        {
            ditemukan = 1;
            printf("\n-------------------------\n");
            printf("Nama     : %s\n", Barang.nama);
            printf("Harga    : Rp."); scanf("%ld", &Barang.harga); getchar();
            printf("jumlah   : %ld\n", Barang.jumlah);

            fseek(DaftarStockBarang, -(long long)sizeof(struct DataBarang), SEEK_CUR);
            fwrite(&Barang, sizeof(struct DataBarang), 1, DaftarStockBarang);

            printf("-------------------------\n");
            break;
        }
    }
    
    fclose(DaftarStockBarang);
        
    if (ditemukan==1)
    {
        printf("\n===============================\n");
        printf("Stock Barang %s berhasil diubah!!\n", caribarang);
    } else
    {
        printf("\n===============================\n");
        printf("Stock Barang %s tidak ditemukan dalam database!!\n", caribarang);
    }
    
    system("pause");
    AksesEditBarang();
}

void HapusBarang() {//menghapus barang yang ingin dijual
    char hapusbarang[50];
    int ditemukan = 0;

    DaftarStockBarang = fopen("Daftar Stock Barang.dat", "rb");
    DaftarStockBarang_backup= fopen("Daftar Stock Barang Backup.dat", "wb");

    printf("\nMasukkan Nama Barang Stock yang Ingin dihapus\n"); 
    printf("/> "); gets(hapusbarang);
    
    while (fread(&Barang,sizeof(struct DataBarang), 1, DaftarStockBarang)==1)
    {
        if (strcmp(Barang.nama, hapusbarang) !=0)
        {
            fwrite(&Barang, sizeof(struct DataBarang), 1, DaftarStockBarang_backup);
        } else
        {
            ditemukan = 1;
        }
    }

    fclose(DaftarStockBarang);
    fclose(DaftarStockBarang_backup);

    remove("Daftar Stock Barang.dat");
    rename("Daftar Stock Barang Backup.dat", "Daftar Stock Barang.dat");
        
    if (ditemukan==1)
    {
        printf("\n===============================\n");
        printf("Stock Barang %s berhasil dihapus!!\n", hapusbarang);
    } else
    {
        printf("\n===============================\n");
        printf("Stock Barang %s tidak ditemukan dalam database!!\n", hapusbarang);
    }
    
    system("pause");
    AksesEditBarang();
}

void BubbleSortBarang(int banyakbarang, struct DataBarang StockBarang[]) {//bubblesort untuk menamilkan barang
    int i, j;

    for (i = 0; i < banyakbarang; i++)
    {
        for (j = 0; j < banyakbarang -i -1; j++)
        {
            if (strcmp(StockBarang[j].nama, StockBarang[j +1].nama) >0)
            {
                Temp2 = StockBarang[j];
                StockBarang[j] = StockBarang[j +1];
                StockBarang[j +1] = Temp2;
            }
        }
    }
}

void PenampilBubbleSortBarang(int banyakbarang, struct DataBarang StockBarang[]) {//penampil hasil bubblesort barang
    int i;

    for (i = 0; i < banyakbarang; i++)
    {
        printf("\n%d. -------------------------\n", i +1);
        printf("Nama     : %s\n", StockBarang[i].nama);
        printf("harga    : Rp.%ld\n", StockBarang[i].harga);
        printf("Jumlah   : %ld\n", StockBarang[i].jumlah);
        // printf("ID       : %s\n", StockBarang[i].id);
        printf("\n");
    }
}

void LoginUser(int percobaan) {//menu login user cabang dari menu utama
    DaftarAkunUser = fopen("Daftar Akun User.dat", "rb");
    
    char username[50], password[50];
    int banyakuser = 0, berhasil = 0, i;

    if (DaftarAkunUser == NULL)
    {
        printf("Database Akun Pengguna Tidak ditemukan!!!\n");
        printf("Lakukan Regristrasi melalui Admin Agoeng Seluler!!\n");
        system("pause");
    }

    printf("===== ~~ AGOENG SELULER ~~ =====\n");
    printf("===     ~ Login User ~     ===\n\n");
    printf("Username: "); gets(username);
    printf("Password: "); gets(password);

    while (fread(&AkunUser[banyakuser],sizeof(struct DataUser), 1, DaftarAkunUser)==1)
    { 
        banyakuser++;
    }
        
    for (i = 0; i < banyakuser; i++)
    {
        if (strcmp(AkunUser[i].username, username)==0 && strcmp(AkunUser[i].password, password)==0)
        {
            strcpy(IdBarang,username);
            berhasil = 1;
        } 
    } 

    fclose(DaftarAkunUser);

    if (berhasil == 1)
    {
        printf("\n===============================\n");
        printf("Anda berhasil login sebagai User!!\n");
        system("pause");
        system("cls");
        DashboardUser();
    } else
    {
        printf("\n===============================\n");
        printf("Anda gagal login!! %d Lagi!!\nUsername atau Password salah!!\n", 3-percobaan);

        if (percobaan < 3)
        {
            system("pause");
            system("cls");
            LoginUser(percobaan+1);
        } else
        {
            printf("===============================\n");
            printf("Anda telah terlalu banyak mencoba untuk login\nAkun anda telah diamankan. Terimakasih!!\n");
            system("pause");
            main();
        }
    }
}

void DashboardUser() {//menu user untuk membeli barang
    int menu;

    printf("\n===== ~~ AGOENG SELULER ~~ =====\n");
    printf("===   ~ Dashboard user ~   ===\n\n");
    printf("## selamat datang di Agoeng Seluler jual beli hp dan aksesoris gedget ##\n\n");
    printf("  1. List Stock Barang\n");
    printf("  2. Keranjang\n");
    printf("  3. Kurangi Barang di Keranjang\n");
    printf("  4. Pembayaran\n\n");
    printf("  00. Keluar\n\n");;
    printf("===============================\n");
    printf("pilih menu /> "); scanf("%d", &menu); getchar();

    switch (menu)
    {
    case 1:
        ListStockBarang();
        break;
    case 2:
        KeranjangBarang();
        DashboardUser();
        break;
    case 3:
        EditKeranjangBarang();
        break;
    case 4:
        Pembayaran();
        break;
    case 00:
        printf("===============================\n");
        printf("Anda telah keluar dari Program\n\tTerimakasih!!\n");
        exit(EXIT_SUCCESS);
        break;
    default:
        printf("Inputan anda tidak ada dalam menu!!");
        system("pause");
        system("cls");
        DashboardUser();
        break;
    }
}

void ListStockBarang() {//untuk menampilkan barang yang dijual dan dilanjutkan ke pilihan mau menambahkan barang kekeranjang tau tidak
    int banyakbarang = 0, i, j;

    DaftarStockBarang = fopen("Daftar Stock Barang.dat", "rb");\
    
    if (DaftarStockBarang == NULL)
    {
        printf("Barang Belum diTambahkan!!!\n");
        system("pause");
        DashboardUser();
    }

    while (fread(&StockBarang[banyakbarang],sizeof(struct DataBarang), 1, DaftarStockBarang)==1)
    { 
        banyakbarang++;
    }
    
    fclose (DaftarStockBarang);

    BubbleSortBarang(banyakbarang, StockBarang);
    printf("\n       Daftar Barang\n");
    PenampilBubbleSortBarang(banyakbarang, StockBarang);
    system("pause");
    BeliBarang();
}

void BeliBarang() {//pilihan menambahkan keranjang atau tidak
    int menu;
    printf("\n===== ~~ Beli Barang ~~ =====\n\n");
    printf("  1. Tambahkan Ke Keranjang\n\n");
    printf("  00. Kembali\n\n");;
    printf("===============================\n");
    printf("pilih menu /> "); scanf("%d", &menu); getchar();

    switch (menu)
    {
    case 1:
        TambahkanKeranjang();
        break;
    default:
        system("pause");
        system("cls");
        DashboardUser();
        break;
    }
}

void TambahkanKeranjang(){//memasukkan barang yang ingin di beli
    int ditemukan = 0, i =0;
    char caribarang[50];

    DaftarStockBarang = fopen("Daftar Stock Barang.dat", "rb");
    DaftarStockBarang_Keranjang= fopen("Daftar Stock Barang Keranjang.dat", "ab");

    printf("\nMasukkan Nama Untuk dimasukkan ke keranjang\n");
    printf("/> "); gets(caribarang); 

    while (fread(&Barang,sizeof(struct DataBarang), 1, DaftarStockBarang)==1)
    {
        if (strcmp(Barang.nama, caribarang) ==0)
        {
            ditemukan = 1;
            printf("Banyak Barang: "); scanf("%ld", &Barang.jumlah); getchar();
            fseek(DaftarStockBarang, -(long long)sizeof(struct DataBarang), SEEK_CUR);
            strcpy(Barang.id, IdBarang);
            fwrite(&Barang, sizeof(struct DataBarang), 1, DaftarStockBarang_Keranjang);
            break;
        } 

    }

    fclose(DaftarStockBarang);
    fclose(DaftarStockBarang_Keranjang);

    if (ditemukan==1)
    {
        printf("\n===============================\n");
        printf("Stock Barang %s dimasukkan ke keranjang!!\n", caribarang);
    } else 
    {
        printf("Stock Barang %s dimasukkan tidak ada dalam menu!!\n", caribarang);
        TambahkanKeranjang();
    }
    
    system("pause");   
    DashboardUser();
}

void KeranjangBarang() {//menmpilkan barang yang telah di masukkan kekeranjang
    DaftarStockBarang_Keranjang = fopen("Daftar Stock Barang Keranjang.dat", "rb");

    int banyakbarang = 0, i, j;
    
    if (DaftarStockBarang_Keranjang == NULL)
    {
        printf("Barang Belum diTambahkan!!!\n");
        system("pause");
        DashboardUser();
    }

    while (fread(&StockBarang[banyakbarang],sizeof(struct DataBarang), 1, DaftarStockBarang_Keranjang)==1)
    {
        if (strcmp(StockBarang[banyakbarang].id, IdBarang) == 0)
        {
            banyakbarang++;
        }
    }

    fclose (DaftarStockBarang_Keranjang);

    BubbleSortBarang(banyakbarang, StockBarang);
    printf("\n   Daftar Barang Di Keranjang\n");
    PenampilBubbleSortBarang(banyakbarang, StockBarang);
    system("pause");
    DashboardUser();
}

void EditKeranjangBarang() {//user dapat memghapus barang yang dibeli
    char hapusbarang[50];
    int ditemukan = 0,banyakbarang;

    DaftarStockBarang_Keranjang = fopen("Daftar Stock Barang Keranjang.dat", "rb");
    DaftarStockBarang_Keranjang_backup= fopen("Daftar Stock Barang Keranjang Backup.dat", "wb");

    printf("\nMasukkan Nama Barang Stock yang Ingin dihapus\n"); 
    printf("/> "); gets(hapusbarang);
    
    while (fread(&Barang,sizeof(struct DataBarang), 1, DaftarStockBarang_Keranjang)==1)
    {        
        if (strcmp(StockBarang[banyakbarang].id, IdBarang) == 0)
        {
            if (strcmp(Barang.nama, hapusbarang) !=0)
            {
                fwrite(&Barang, sizeof(struct DataBarang), 1, DaftarStockBarang_Keranjang_backup);
            } else
            {
                ditemukan = 1;
            }
        }
    }

    fclose(DaftarStockBarang_Keranjang);
    fclose(DaftarStockBarang_Keranjang_backup);

    remove("Daftar Stock Barang Keranjang.dat");
    rename("Daftar Stock Barang Keranjang Backup.dat", "Daftar Stock Barang Keranjang.dat");
        
    if (ditemukan==1)
    {
        printf("\n===============================\n");
        printf("Stock Barang %s berhasil dihapus!!\n", hapusbarang);
    } else
    {
        printf("\n===============================\n");
        printf("Stock Barang %s tidak ditemukan dalam database!!\n", hapusbarang);
    }
    
    system("pause");
    KeranjangBarang();
}

void Pembayaran() {//untuk menampilkan barang yang telah dibeli dan menampilkan jumlah harga
    int TotalHarga = 0, banyakbarang = 0, SubHarga, i;

    DaftarStockBarang_Keranjang = fopen("Daftar Stock Barang Keranjang.dat", "rb");

    while (fread(&StockBarang[banyakbarang], sizeof(struct DataBarang), 1, DaftarStockBarang_Keranjang)==1) 
    {
    if (strcmp(StockBarang[banyakbarang].id, IdBarang) == 0)
        {
            banyakbarang++;
        }
    }

    fclose(DaftarStockBarang_Keranjang);

    BubbleSortBarang(banyakbarang, StockBarang);
    printf("\n   Daftar Barang di Keranjang\n");
    PenampilBubbleSortBarang(banyakbarang, StockBarang);

    for (i = 0; i < banyakbarang; i++) {
        SubHarga = StockBarang[i].harga * StockBarang[i].jumlah;
        TotalHarga += SubHarga;
    }

    printf("===============================\n");
    printf("Total Yang Harus Dibayarkan: Rp.%d \n", TotalHarga);

    printf("===============================\n");
    printf("Anda telah keluar dari Program\nTerimakasih telah menggunakan layanan kami!!\n");
    exit(EXIT_SUCCESS);
}
