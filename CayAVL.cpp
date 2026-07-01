/*
    CAY AVL - Bai 1 (CTDL&GT - STU)
    File nay gop chung thuvien_bai1_AVL.h + caidat_bai1_AVL.cpp + chuongtrinh_bai1_AVL.cpp
    de tien bien dich mot file duy nhat. Da dien day du cac ham con thieu:
        - RotateRight, RotateLeft, RotateRightLeft, RotateLeftRight
        - search, InsertNode, DeleteNode
        - NLR, LNR, LRN
    Bien dich: g++ CayAVL.cpp -o CayAVL  (hoac mo bang Visual Studio/Dev-C++)
*/
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int TYPEINFO;

typedef struct NODEAVL {
    TYPEINFO info;
    struct NODEAVL* left;
    struct NODEAVL* right;
    int height;
} NODEAVL;

typedef NODEAVL* AVLTREE;

/* ======================= KHAI BAO HAM ======================= */
void init(AVLTREE& T);
AVLTREE CreateNodeAVL(int info);
void NLR(AVLTREE T);
void LNR(AVLTREE T);
void LRN(AVLTREE T);
int Max(int a, int b);
int height(AVLTREE T);
int getCB(AVLTREE T);
void updateHeight(AVLTREE T);
void RotateRight(AVLTREE& T);
void RotateLeft(AVLTREE& T);
void RotateRightLeft(AVLTREE& T);
void RotateLeftRight(AVLTREE& T);
void reBalance(AVLTREE& T);
AVLTREE search(AVLTREE T, int x);
AVLTREE minValueNODEAVL(AVLTREE T);
AVLTREE InsertNode(AVLTREE& T, int x);
int DeleteNode(AVLTREE& T, int x);
void InMenu(int& chon);

/* ======================= CAI DAT ======================= */
void init(AVLTREE& T) {
    T = NULL;
}

AVLTREE CreateNodeAVL(int info) {
    AVLTREE p = new NODEAVL;
    p->info = info;
    p->left = NULL;
    p->right = NULL;
    p->height = 1;
    return p;
}

/* ---- Cac phep duyet ---- */
void NLR(AVLTREE T) {
    if (T != NULL) {
        cout << T->info << " ";
        NLR(T->left);
        NLR(T->right);
    }
}
void LNR(AVLTREE T) {
    if (T != NULL) {
        LNR(T->left);
        cout << T->info << " ";
        LNR(T->right);
    }
}
void LRN(AVLTREE T) {
    if (T != NULL) {
        LRN(T->left);
        LRN(T->right);
        cout << T->info << " ";
    }
}

int Max(int a, int b) {
    return (a > b) ? a : b;
}

// Lay chieu cao O(1) nho field height duoc cap nhat san (thay vi de quy lai tu dau)
int height(AVLTREE T) {
    if (T == NULL) return 0;
    return T->height;
}

// GetBalance(T) = height(trai) - height(phai) dung theo bang trong giao trinh
int getCB(AVLTREE T) {
    if (T == NULL) return 0;
    return height(T->left) - height(T->right);
}

void updateHeight(AVLTREE T) {
    if (T != NULL)
        T->height = 1 + Max(height(T->left), height(T->right));
}

/* ---- Phep quay don ---- */
// Quay phai: dung khi T lech trai (T1 = T->left)
void RotateRight(AVLTREE& T) {
    if (T == NULL || T->left == NULL) return;
    AVLTREE T1 = T->left;
    T->left = T1->right;
    T1->right = T;
    updateHeight(T);   // cap nhat T truoc (vi T da xuong duoi T1)
    updateHeight(T1);
    T = T1;
}

// Quay trai: dung khi T lech phai (T1 = T->right)
void RotateLeft(AVLTREE& T) {
    if (T == NULL || T->right == NULL) return;
    AVLTREE T1 = T->right;
    T->right = T1->left;
    T1->left = T;
    updateHeight(T);
    updateHeight(T1);
    T = T1;
}

/* ---- Phep quay kep ---- */
// Left-Right: quay trai tai T->left de dua ve truong hop Left-Left, roi quay phai tai T
void RotateLeftRight(AVLTREE& T) {
    RotateLeft(T->left);
    RotateRight(T);
}

// Right-Left: quay phai tai T->right de dua ve truong hop Right-Right, roi quay trai tai T
void RotateRightLeft(AVLTREE& T) {
    RotateRight(T->right);
    RotateLeft(T);
}

// Kiem tra can bang va tai can bang lai tai T (goi sau moi lan them/xoa)
void reBalance(AVLTREE& T) {
    updateHeight(T);
    int cb = getCB(T);
    if (cb > 1) {                       // T mat can bang trai
        if (getCB(T->left) >= 0)
            RotateRight(T);             // Left-Left / Left-Equal
        else
            RotateLeftRight(T);         // Left-Right
    }
    else if (cb < -1) {                 // T mat can bang phai
        if (getCB(T->right) <= 0)
            RotateLeft(T);              // Right-Right / Right-Equal
        else
            RotateRightLeft(T);         // Right-Left
    }
}

/* ---- Tim kiem ---- */
AVLTREE search(AVLTREE T, int x) {
    if (T == NULL) return NULL;
    if (T->info == x) return T;
    if (x < T->info) return search(T->left, x);
    return search(T->right, x);
}

AVLTREE minValueNODEAVL(AVLTREE T) {
    AVLTREE current = T;
    while (current->left != NULL)
        current = current->left;
    return current;
}

/* ---- Chen ---- */
// Tra ve: NULL neu da co du lieu (them that bai), nguoc lai tra ve node vua them
AVLTREE InsertNode(AVLTREE& T, int x) {
    if (T == NULL) {
        T = CreateNodeAVL(x);
        return T;
    }
    AVLTREE result;
    if (x == T->info) {
        return NULL;
    }
    else if (x < T->info) {
        result = InsertNode(T->left, x);
    }
    else {
        result = InsertNode(T->right, x);
    }
    reBalance(T);
    return result;
}

/* ---- Xoa ---- */
// Tra ve: 0 neu khong co du lieu can xoa, 1 neu xoa thanh cong
int DeleteNode(AVLTREE& T, int x) {
    if (T == NULL) return 0;
    int result = 1;

    if (x < T->info) {
        result = DeleteNode(T->left, x);
    }
    else if (x > T->info) {
        result = DeleteNode(T->right, x);
    }
    else {
        // T chinh la node can xoa
        if (T->left == NULL || T->right == NULL) {
            AVLTREE temp = T->left ? T->left : T->right;
            delete T;
            T = temp;
        }
        else {
            // co du 2 con -> thay bang phan tu lon nhat ben cay con trai
            AVLTREE temp = T->left;
            while (temp->right != NULL) temp = temp->right;
            T->info = temp->info;
            DeleteNode(T->left, temp->info);
        }
    }

    if (T != NULL) reBalance(T);
    return result;
}

/* ---- Menu ---- */
void InMenu(int& chon) {
    cout << "\n-------MENU-------\n";
    cout << "\n Cac thao tac tren cay AVL";
    cout << "\n 1. Them NODEAVL vao cay AVL";
    cout << "\n 2. Loai NODEAVL tren cay AVL";
    cout << "\n 3. Tim NODEAVL tren cay AVL";
    cout << "\n 4. Duyet theo thu tu truoc (NLR)";
    cout << "\n 5. Duyet theo thu tu giua (LNR)";
    cout << "\n 6. Duyet theo thu tu sau (LRN)";
    cout << "\n 7. Chieu cao cua cay AVL";
    cout << "\n 0. Thoat khoi chuong trinh";
    cout << "\n------------------------\n";
    cout << "\n Dua vao lua chon: ";
    cin >> chon;
}

int main() {
    AVLTREE T;
    init(T);
    int chon, x;

    do {
        InMenu(chon);
        switch (chon) {
        case 1:
            cout << "Nhap gia tri can them: ";
            cin >> x;
            if (InsertNode(T, x) == NULL)
                cout << "Gia tri da ton tai trong cay!\n";
            else
                cout << "Them thanh cong!\n";
            break;
        case 2:
            cout << "Nhap gia tri can xoa: ";
            cin >> x;
            if (DeleteNode(T, x))
                cout << "Xoa thanh cong!\n";
            else
                cout << "Khong tim thay gia tri can xoa!\n";
            break;
        case 3:
            cout << "Nhap gia tri can tim: ";
            cin >> x;
            if (search(T, x) != NULL)
                cout << "Tim thay!\n";
            else
                cout << "Khong tim thay!\n";
            break;
        case 4:
            cout << "NLR: ";
            NLR(T);
            cout << endl;
            break;
        case 5:
            cout << "LNR: ";
            LNR(T);
            cout << endl;
            break;
        case 6:
            cout << "LRN: ";
            LRN(T);
            cout << endl;
            break;
        case 7:
            cout << "Chieu cao cua cay: " << height(T) << endl;
            break;
        case 0:
            cout << "Ket thuc chuong trinh.\n";
            break;
        default:
            cout << "Lua chon khong hop le!\n";
        }
    } while (chon != 0);

    return 0;
}
