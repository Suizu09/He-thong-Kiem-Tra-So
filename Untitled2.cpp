
#include <stdio.h>
#include <string.h>

#define MAX_TK 100
#define MAX_MANG 100


typedef struct {
    char username[30];
    char password[30];
    char answer[50];
    int role; 
} TaiKhoan;

TaiKhoan ds[MAX_TK];
int soLuong = 0;

void khoiTaoAdmin();
int timTaiKhoan(char tk[]);
void dangky();
int dangnhap();
void doimatkhau(int id);
void quenmatkhau();
void xemDanhSachTaiKhoan();
void xoaTaiKhoan();
void menuTaiKhoan();
void menuAdmin(int id);
void menuUser(int id);


void nhap(int a[], int n);
void xuat(int a[], int n);
void sochan(int a[], int n);
void sole(int a[], int n);
int tangdan(int a[], int n);
void sapxeptang(int a[], int n);
void sapxepgiam(int a[], int n);
void them(int a[], int *n, int vitri, int x);
void menuKiemTraSo();


int nhapSoNguyen(char thongBao[]);



int nhapSoNguyen(char thongBao[]) {
    int x;
    int ketQua;

    do {
        printf("%s", thongBao);
        ketQua = scanf("%d", &x);

        if(ketQua != 1) {
            printf("Du lieu khong hop le! Hay nhap so.\n");

            while(getchar() != '\n');
        }

    } while(ketQua != 1);

    return x;
}



void khoiTaoAdmin() {
    strcpy(ds[0].username, "admin");
    strcpy(ds[0].password, "admin123");
    strcpy(ds[0].answer, "admin");
    ds[0].role = 1;

    soLuong = 1;
}



int timTaiKhoan(char tk[]) {
    for(int i = 0; i < soLuong; i++) {
        if(strcmp(ds[i].username, tk) == 0) {
            return i;
        }
    }

    return -1;
}



void dangky() {
    if(soLuong >= MAX_TK) {
        printf("\nDanh sach tai khoan da day!");
        return;
    }

    TaiKhoan t;

    printf("\n========== DANG KY TAI KHOAN ==========\n");

    printf("Nhap ten tai khoan: ");
    scanf("%29s", t.username);

    if(timTaiKhoan(t.username) != -1) {
        printf("\nTai khoan da ton tai!");
        return;
    }

    if(strcmp(t.username, "admin") == 0) {
        printf("\nTen tai khoan khong hop le!");
        return;
    }

    printf("Nhap mat khau: ");
    scanf("%29s", t.password);

    if(strlen(t.password) < 6) {
        printf("\nMat khau phai co it nhat 6 ky tu!");
        return;
    }

    printf("Nhap cau tra loi bao mat: ");
    scanf(" %49[^\n]", t.answer);

    t.role = 0;

    ds[soLuong] = t;
    soLuong++;

    printf("\nDang ky tai khoan thanh cong!");
}



int dangnhap() {
    char tk[30], mk[30];

    printf("\n========== DANG NHAP ==========\n");

    printf("Nhap tai khoan: ");
    scanf("%29s", tk);

    printf("Nhap mat khau: ");
    scanf("%29s", mk);

    int id = timTaiKhoan(tk);

    if(id != -1 && strcmp(ds[id].password, mk) == 0) {
        printf("\nDang nhap thanh cong!");
        printf("\nXin chao: %s", ds[id].username);

        return id;
    }

    printf("\nSai tai khoan hoac mat khau!");

    return -1;
}



void doimatkhau(int id) {
    char mkcu[30], mkmoi[30];

    printf("\n========== DOI MAT KHAU ==========\n");

    printf("Nhap mat khau cu: ");
    scanf("%29s", mkcu);

    if(strcmp(mkcu, ds[id].password) != 0) {
        printf("\nMat khau cu khong dung!");
        return;
    }

    printf("Nhap mat khau moi: ");
    scanf("%29s", mkmoi);

    if(strlen(mkmoi) < 6) {
        printf("\nMat khau moi phai co it nhat 6 ky tu!");
        return;
    }

    if(strcmp(mkcu, mkmoi) == 0) {
        printf("\nMat khau moi phai khac mat khau cu!");
        return;
    }

    strcpy(ds[id].password, mkmoi);

    printf("\nDoi mat khau thanh cong!");
}



void quenmatkhau() {
    char tk[30], traloi[50], mkmoi[30];

    printf("\n========== QUEN MAT KHAU ==========\n");

    printf("Nhap ten tai khoan: ");
    scanf("%29s", tk);

    int id = timTaiKhoan(tk);

    if(id == -1) {
        printf("\nTai khoan khong ton tai!");
        return;
    }

    printf("Nhap cau tra loi bao mat: ");
    scanf(" %49[^\n]", traloi);

    if(strcmp(traloi, ds[id].answer) != 0) {
        printf("\nCau tra loi khong chinh xac!");
        return;
    }

    printf("Nhap mat khau moi: ");
    scanf("%29s", mkmoi);

    if(strlen(mkmoi) < 6) {
        printf("\nMat khau phai co it nhat 6 ky tu!");
        return;
    }

    strcpy(ds[id].password, mkmoi);

    printf("\nKhoi phuc mat khau thanh cong!");
}



void xemDanhSachTaiKhoan() {
    printf("\n========== DANH SACH TAI KHOAN ==========\n");

    printf("%-5s %-25s %-15s\n",
           "STT", "USERNAME", "QUYEN");

    for(int i = 0; i < soLuong; i++) {
        printf("%-5d %-25s %-15s\n",
               i + 1,
               ds[i].username,
               ds[i].role == 1 ? "ADMIN" : "USER");
    }
}



void xoaTaiKhoan() {
    char tk[30];

    printf("\n========== XOA TAI KHOAN ==========\n");

    printf("Nhap tai khoan can xoa: ");
    scanf("%29s", tk);

    int id = timTaiKhoan(tk);

    if(id == -1) {
        printf("\nTai khoan khong ton tai!");
        return;
    }

    if(ds[id].role == 1) {
        printf("\nKhong the xoa tai khoan Admin!");
        return;
    }

    for(int i = id; i < soLuong - 1; i++) {
        ds[i] = ds[i + 1];
    }

    soLuong--;

    printf("\nXoa tai khoan thanh cong!");
}



void menuAdmin(int id) {
    int chon;

    do {
        printf("\n\n====================================\n");
        printf("          MENU QUAN TRI ADMIN       \n");
        printf("====================================\n");
        printf("1. Kiem tra day so\n");
        printf("2. Doi mat khau\n");
        printf("3. Xem danh sach tai khoan\n");
        printf("4. Xoa tai khoan\n");
        printf("5. Dang xuat\n");

        chon = nhapSoNguyen("Chon: ");

        switch(chon) {
            case 1:
                menuKiemTraSo();
                break;

            case 2:
                doimatkhau(id);
                break;

            case 3:
                xemDanhSachTaiKhoan();
                break;

            case 4:
                xoaTaiKhoan();
                break;

            case 5:
                printf("\nDang xuat thanh cong!");
                break;

            default:
                printf("\nLua chon khong hop le!");
        }

    } while(chon != 5);
}



void menuUser(int id) {
    int chon;

    do {
        printf("\n\n====================================\n");
        printf("             MENU USER              \n");
        printf("====================================\n");
        printf("Xin chao: %s\n", ds[id].username);
        printf("1. Kiem tra day so\n");
        printf("2. Doi mat khau\n");
        printf("3. Dang xuat\n");

        chon = nhapSoNguyen("Chon: ");

        switch(chon) {
            case 1:
                menuKiemTraSo();
                break;

            case 2:
                doimatkhau(id);
                break;

            case 3:
                printf("\nDang xuat thanh cong!");
                break;

            default:
                printf("\nLua chon khong hop le!");
        }

    } while(chon != 3);
}



void menuTaiKhoan() {
    int chon, id;

    do {
        printf("\n\n====================================\n");
        printf("        HE THONG QUAN LY TAI KHOAN  \n");
        printf("====================================\n");
        printf("1. Dang ky tai khoan\n");
        printf("2. Dang nhap\n");
        printf("3. Quen mat khau\n");
        printf("0. Thoat chuong trinh\n");

        chon = nhapSoNguyen("Chon: ");

        switch(chon) {
            case 1:
                dangky();
                break;

            case 2:
                id = dangnhap();

                if(id != -1) {
                    if(ds[id].role == 1) {
                        menuAdmin(id);
                    }
                    else {
                        menuUser(id);
                    }
                }
                break;

            case 3:
                quenmatkhau();
                break;

            case 0:
                printf("\nDa thoat chuong trinh!");
                break;

            default:
                printf("\nLua chon khong hop le!");
        }

    } while(chon != 0);
}



void nhap(int a[], int n) {
    for(int i = 0; i < n; i++) {
        printf("Nhap a[%d]: ", i);
        scanf("%d", &a[i]);
    }
}



void xuat(int a[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d  ", a[i]);
    }
}



void sochan(int a[], int n) {
    int dem = 0;

    for(int i = 0; i < n; i++) {
        if(a[i] % 2 == 0) {
            printf("%d  ", a[i]);
            dem++;
        }
    }

    if(dem == 0) {
        printf("Khong co so chan!");
    }
}



void sole(int a[], int n) {
    int dem = 0;

    for(int i = 0; i < n; i++) {
        if(a[i] % 2 != 0) {
            printf("%d  ", a[i]);
            dem++;
        }
    }

    if(dem == 0) {
        printf("Khong co so le!");
    }
}



int tangdan(int a[], int n) {
    for(int i = 0; i < n - 1; i++) {
        if(a[i] > a[i + 1]) {
            return 0;
        }
    }

    return 1;
}



void sapxeptang(int a[], int n) {
    for(int i = 0; i < n - 1; i++) {
        for(int j = i + 1; j < n; j++) {
            if(a[i] > a[j]) {
                int temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
        }
    }
}



void sapxepgiam(int a[], int n) {
    for(int i = 0; i < n - 1; i++) {
        for(int j = i + 1; j < n; j++) {
            if(a[i] < a[j]) {
                int temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
        }
    }
}



void them(int a[], int *n, int vitri, int x) {
    if(*n >= MAX_MANG ||
       vitri < 0 ||
       vitri > *n) {
        printf("\nVi tri khong hop le!");
        return;
    }

    for(int i = *n; i > vitri; i--) {
        a[i] = a[i - 1];
    }

    a[vitri] = x;
    (*n)++;

    printf("\nThem phan tu thanh cong!");
}



void menuKiemTraSo() {
    int a[MAX_MANG];
    int n, chon;
    int vitri, x;

    do {
        printf("\n\n====================================\n");
        printf("          HE THONG KIEM TRA SO      \n");
        printf("====================================\n");
        printf("1. Nhap va kiem tra day so\n");
        printf("2. Them phan tu vao mang\n");
        printf("0. Quay lai menu tai khoan\n");

        chon = nhapSoNguyen("Chon: ");

        switch(chon) {

            case 1:
                do {
                    n = nhapSoNguyen("Nhap n (1-100): ");
                } while(n <= 0 || n > MAX_MANG);

                nhap(a, n);

                printf("\n1. Day so vua nhap: ");
                xuat(a, n);

                printf("\n2. Cac so chan: ");
                sochan(a, n);

                printf("\n3. Cac so le: ");
                sole(a, n);

                if(tangdan(a, n)) {
                    printf("\n4. Day so dang tang dan");
                }
                else {
                    printf("\n4. Day so khong tang dan");
                }

                sapxeptang(a, n);
                printf("\n5. Sap xep tang dan: ");
                xuat(a, n);

                sapxepgiam(a, n);
                printf("\n6. Sap xep giam dan: ");
                xuat(a, n);

                break;

            case 2:
                do {
                    n = nhapSoNguyen("Nhap n (1-99): ");
                } while(n <= 0 || n >= MAX_MANG);

                nhap(a, n);

                vitri = nhapSoNguyen("Nhap vi tri can them (0 den n): ");
                x = nhapSoNguyen("Nhap gia tri can them: ");

                them(a, &n, vitri, x);

                printf("\nMang sau khi them: ");
                xuat(a, n);

                break;

            case 0:
                printf("\nQuay lai menu tai khoan!");
                break;

            default:
                printf("\nLua chon khong hop le!");
        }

    } while(chon != 0);
}



int main() {

    khoiTaoAdmin();

    menuTaiKhoan();

    return 0;
}

