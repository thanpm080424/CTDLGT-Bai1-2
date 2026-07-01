/*
    CAY NGHIENG (SKEW HEAP) - Bai 2 (tt) - CTDL&GT (STU)
    File nay gop chung Header.h + Source.cpp + Main.cpp.
    Da dien day du:
        - InOrder, PostOrder, PrintHeap
        - Ham "Khoi tao 2": NhapCayNghieng() - nhap day so, nhan 0 de dung  (bai tap tong hop)
        - DecreaseKey(S, p, k)                                             (bai tap tong hop)
    Quy uoc: day la max-heap (khoa lon nhat nam o goc) dung y giao trinh (DeleteMax).
    Bien dich: g++ CayNghieng.cpp -o CayNghieng
*/
#include <iostream>
using namespace std;

struct SkewHeap {
    int key;
    SkewHeap* left;
    SkewHeap* right;
};

/* ======================= KHAI BAO HAM ======================= */
void Init(SkewHeap*& sh);
SkewHeap* Merge(SkewHeap* h1, SkewHeap* h2);
SkewHeap* Insert(SkewHeap* root);                 // nhap tu ban phim
SkewHeap* Insert(SkewHeap* root, int value);       // chen truc tiep 1 gia tri
SkewHeap* DeleteMax(SkewHeap* root);
void PreOrder(SkewHeap* root);
void InOrder(SkewHeap* root);
void PostOrder(SkewHeap* root);
void PrintHeap(SkewHeap* root);
SkewHeap* NhapCayNghieng();                        // bai tap: khoi tao 2
SkewHeap* DecreaseKey(SkewHeap*& S, SkewHeap* p, int k); // bai tap: giam khoa

/* ======================= CAI DAT ======================= */
void Init(SkewHeap*& sh) {
    sh = NULL;   // cay nghieng rong: khong can cap phat node "gia"
}

// Hop nhat 2 cay nghieng theo giai thuat trong giao trinh (Bottom-Up)
SkewHeap* Merge(SkewHeap* h1, SkewHeap* h2) {
    if (h1 == NULL) return h2;
    if (h2 == NULL) return h1;

    // Buoc 1: dam bao h1 co khoa >= h2 (max-heap)
    if (h1->key < h2->key) {
        SkewHeap* temp = h1;
        h1 = h2;
        h2 = temp;
    }

    // Buoc 2: doi cho nhanh trai va nhanh phai cua h1
    SkewHeap* temp = h1->left;
    h1->left = h1->right;
    h1->right = temp;

    // Buoc 3: hop nhat nhanh trai moi cua h1 (chinh la nhanh phai cu) voi h2
    h1->left = Merge(h1->left, h2);

    return h1;
}

SkewHeap* Insert(SkewHeap* root) {
    int value;
    cout << "Nhap gia tri can chen: ";
    cin >> value;
    SkewHeap* temp = new SkewHeap;
    temp->key = value;
    temp->left = NULL;
    temp->right = NULL;
    return Merge(root, temp);
}

SkewHeap* Insert(SkewHeap* root, int value) {
    SkewHeap* temp = new SkewHeap;
    temp->key = value;
    temp->left = NULL;
    temp->right = NULL;
    return Merge(root, temp);
}

SkewHeap* DeleteMax(SkewHeap* root) {
    if (root == NULL) {
        cout << "Skew Heap rong!\n";
        return NULL;
    }
    SkewHeap* L = root->left;
    SkewHeap* R = root->right;
    delete root;
    return Merge(L, R);
}

void PreOrder(SkewHeap* root) {
    if (root == NULL) return;
    cout << root->key << " ";
    PreOrder(root->left);
    PreOrder(root->right);
}

void InOrder(SkewHeap* root) {
    if (root == NULL) return;
    InOrder(root->left);
    cout << root->key << " ";
    InOrder(root->right);
}

void PostOrder(SkewHeap* root) {
    if (root == NULL) return;
    PostOrder(root->left);
    PostOrder(root->right);
    cout << root->key << " ";
}

void PrintHeap(SkewHeap* root) {
    cout << "NLR: ";
    PreOrder(root);
    cout << endl;
}

/* ---- Bai tap tong hop 1: nhap 1 day so, ket thuc bang 0 ---- */
SkewHeap* NhapCayNghieng() {
    SkewHeap* root = NULL;
    int value;
    cout << "Nhap day so (nhap 0 de dung nhap): ";
    while (cin >> value) {
        if (value == 0) break;
        root = Insert(root, value);
    }
    return root;
}

/* ---- Bai tap tong hop 2: DecreaseKey(S, p, k) ---- */
// Cat nhanh chua node p ra khoi cay S (do khong luu con tro cha nen phai
// duyet toan cay de tim va thao nhanh chua p).
SkewHeap* CutBranch(SkewHeap* S, SkewHeap* p, SkewHeap*& cutTree) {
    if (S == NULL) return NULL;
    if (S == p) {
        cutTree = S;
        return NULL;
    }
    S->left = CutBranch(S->left, p, cutTree);
    S->right = CutBranch(S->right, p, cutTree);
    return S;
}

// Giam khoa cua phan tu chua trong dinh p cua cay nghieng S ve gia tri k
// Giai thuat: S1 la nhanh cat ra tai p (co goc la p), S2 la phan cay S con lai
// -> gan khoa moi k cho S1, roi hop nhat S1 va S2
SkewHeap* DecreaseKey(SkewHeap*& S, SkewHeap* p, int k) {
    SkewHeap* S1 = NULL;
    SkewHeap* S2 = CutBranch(S, p, S1);
    if (S1 == NULL) {
        cout << "Khong tim thay dinh p trong cay!\n";
        return S;
    }
    S1->key = k;
    S = Merge(S1, S2);
    return S;
}

/* ======================= MENU ======================= */
void InMenu(int& chon) {
    cout << "\n===== CAY NGHIENG (SKEW HEAP - MAX HEAP) =====";
    cout << "\n1. Nhap day so tao cay nghieng (nhap 0 de dung)";
    cout << "\n2. Chen 1 gia tri";
    cout << "\n3. Xoa phan tu lon nhat (DeleteMax)";
    cout << "\n4. Duyet NLR";
    cout << "\n5. Duyet LNR";
    cout << "\n6. Duyet LRN";
    cout << "\n0. Thoat";
    cout << "\nLua chon: ";
    cin >> chon;
}

int main() {
    SkewHeap* sh = NULL;
    Init(sh);
    int chon;

    // Demo nhanh voi vi du trong giao trinh: 6, 2, 10, 1, 5, 15
    int vidu[] = { 6, 2, 10, 1, 5, 15 };
    for (int v : vidu) sh = Insert(sh, v);
    cout << "Cay nghieng ban dau (chen 6,2,10,1,5,15): ";
    PrintHeap(sh);

    do {
        InMenu(chon);
        switch (chon) {
        case 1:
            sh = NhapCayNghieng();
            break;
        case 2:
            sh = Insert(sh);
            break;
        case 3:
            sh = DeleteMax(sh);
            break;
        case 4:
            cout << "NLR: "; PreOrder(sh); cout << endl;
            break;
        case 5:
            cout << "LNR: "; InOrder(sh); cout << endl;
            break;
        case 6:
            cout << "LRN: "; PostOrder(sh); cout << endl;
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
