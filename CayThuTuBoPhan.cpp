/*
    CAY THU TU BO PHAN (PARTIALLY ORDERED TREE / BINARY HEAP)
    Bai 2 (tt) - CTDL&GT (STU) - cai dat hang uu tien bang mang.
    File nay gop chung Header.h + Source.cpp + Main.cpp.
    Da dien day du:
        - insertKey, deleteKey
        - shiftUp (phien ban KHONG de quy, dung vong lap - theo dung yeu cau bai tap tong hop)
    Day la min-heap: phan tu co khoa NHO NHAT nam o goc (dung mo ta trong giao trinh).
    Bien dich: g++ CayThuTuBoPhan.cpp -o CayThuTuBoPhan
*/
#include <iostream>
using namespace std;

const int MAX = 100;

struct PriQueue {
    int list[MAX];
    int count;
};

/* ======================= KHAI BAO HAM ======================= */
void init(PriQueue& pq);
bool isEmpty(PriQueue pq);
bool isFull(PriQueue pq);
void insertKey(PriQueue& pq, int key);
void deleteKey(PriQueue& pq);
int getFirst(PriQueue pq);
int getParent(int i);
int getLeft(int i);
int getRight(int i);
void shiftDown(PriQueue& pq, int i);
void shiftUp(PriQueue& pq, int i);
void swap(int* x, int* y);
void printQueue(PriQueue pq);

/* ======================= CAI DAT ======================= */
void init(PriQueue& pq) {
    pq.count = 0;
}

bool isEmpty(PriQueue pq) {
    return pq.count == 0;
}

bool isFull(PriQueue pq) {
    return pq.count == MAX;
}

int getFirst(PriQueue pq) { // top - phan tu nho nhat
    if (pq.count == 0) {
        cout << "Khong co phan tu";
        return -1;
    }
    return pq.list[0];
}

int getParent(int i) {
    return (i - 1) / 2;
}

int getLeft(int i) {
    return 2 * i + 1;
}

int getRight(int i) {
    return 2 * i + 2;
}

void swap(int* x, int* y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

// Cho xuong: dua phan tu tai vi tri i xuong dung cho cho den khi thoa tinh chat heap
void shiftDown(PriQueue& pq, int i) {
    int left = getLeft(i);
    int right = getRight(i);
    int smallest = i;

    if (left < pq.count && pq.list[left] < pq.list[i])
        smallest = left;
    if (right < pq.count && pq.list[right] < pq.list[smallest])
        smallest = right;

    if (smallest != i) {
        swap(&pq.list[i], &pq.list[smallest]);
        shiftDown(pq, smallest);
    }
}

// Cho len: dua phan tu tai vi tri i len dung cho - phien ban KHONG de quy (dung vong lap)
void shiftUp(PriQueue& pq, int i) {
    while (i > 0) {
        int p = getParent(i);
        if (pq.list[i] < pq.list[p]) {
            swap(&pq.list[i], &pq.list[p]);
            i = p;                 // di len dinh cha, tiep tuc so sanh
        }
        else {
            break;                 // da dat toi vi tri thoa tinh chat heap
        }
    }
}

// Chen 1 khoa moi vao hang uu tien: dat vao cuoi mang roi cho len
void insertKey(PriQueue& pq, int key) {
    if (isFull(pq)) {
        cout << "Hang uu tien da day!\n";
        return;
    }
    pq.list[pq.count] = key;
    shiftUp(pq, pq.count);
    pq.count++;
}

// Xoa phan tu nho nhat (o goc): dua phan tu cuoi len goc roi cho xuong
void deleteKey(PriQueue& pq) {
    if (isEmpty(pq)) {
        cout << "Hang uu tien rong!\n";
        return;
    }
    pq.list[0] = pq.list[pq.count - 1];
    pq.count--;
    if (pq.count > 0)
        shiftDown(pq, 0);
}

void printQueue(PriQueue pq) {
    if (isEmpty(pq)) {
        cout << "(rong)";
        return;
    }
    for (int i = 0; i < pq.count; i++)
        cout << pq.list[i] << " ";
}

/* ======================= MENU ======================= */
void InMenu(int& chon) {
    cout << "\n===== HANG UU TIEN (CAY THU TU BO PHAN - MIN HEAP) =====";
    cout << "\n1. Chen 1 phan tu";
    cout << "\n2. Xoa phan tu nho nhat";
    cout << "\n3. Lay phan tu dau (nho nhat)";
    cout << "\n4. In hang uu tien";
    cout << "\n0. Thoat";
    cout << "\nLua chon: ";
    cin >> chon;
}

int main() {
    PriQueue pq;
    init(pq);

    // Demo nhanh voi vi du trong giao trinh:
    // Tao hang uu tien: 3, 2, 1 -> xoa phan tu nho nhat -> chen 15, 5, 4, 45
    int vidu[] = { 3, 2, 1 };
    for (int v : vidu) insertKey(pq, v);
    cout << "Sau khi chen 3,2,1: ";
    printQueue(pq);
    cout << endl;

    deleteKey(pq);
    cout << "Sau khi xoa phan tu nho nhat: ";
    printQueue(pq);
    cout << endl;

    int vidu2[] = { 15, 5, 4, 45 };
    for (int v : vidu2) insertKey(pq, v);
    cout << "Sau khi chen them 15,5,4,45: ";
    printQueue(pq);
    cout << endl;

    int chon, key;
    do {
        InMenu(chon);
        switch (chon) {
        case 1:
            cout << "Nhap gia tri can chen: ";
            cin >> key;
            insertKey(pq, key);
            break;
        case 2:
            deleteKey(pq);
            break;
        case 3:
            if (!isEmpty(pq))
                cout << "Phan tu dau (nho nhat): " << getFirst(pq) << endl;
            break;
        case 4:
            cout << "Hang uu tien: ";
            printQueue(pq);
            cout << endl;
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
