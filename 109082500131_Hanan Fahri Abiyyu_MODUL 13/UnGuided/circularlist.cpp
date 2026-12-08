#include "circularlist.h"

void createList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    P->info = x;
    P->next = Nil;
    return P;

}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

void insertFirst(List &L, address P) {
    if (L.First == Nil) {
        L.First = P;
        P->next = P;
    }else{
        address Q = L.First;
        while (Q->next != L.First) {
            Q = Q->next;
        }
        P->next = L.First;
        Q->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (Prec != Nil) {
        P->next = Prec->next;
        Prec->next = P;
    }else{
        cout << "Node sebelumnya tidak valid\n";
    }
}

void insertLast(List &L, address P) {
    if (L.First == Nil) {
        L.First = P;
        P->next = P;
    } else {
        address Q = L.First;
        while (Q->next != L.First) {
            Q = Q->next;
        }
        Q->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
        cout << "List kosong!\n";
    }else{
        P = L.First;
        if (P->next == P) {
            L.First = Nil;
        }else{
            address nodeBantu = L.First;
            while (nodeBantu->next != L.First) {
                nodeBantu = nodeBantu->next;
            }
            L.First = P->next;
            nodeBantu->next = L.First;
        }
        P->next = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P) {
    if (L.First == Nil || Prec == Nil) {
        P = Nil;
    }else{
        P = Prec->next;
        if (P == Prec) {
            L.First = Nil;
        }else{
            if (P == L.First) {
                L.First = P->next;
            }
            Prec->next = P->next;
        }
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
    }else if (L.First->next == L.First) {
        P = L.First;
        L.First = Nil;
        P->next = Nil;
    }else{
        address nodeBantu = L.First;
        while (nodeBantu->next->next != L.First) {
            nodeBantu = nodeBantu->next;
        }
        P = nodeBantu->next;
        nodeBantu->next = L.First;
        P->next = Nil;
    }
    
}

address findElm(List L, infotype x) {
    if (L.First == Nil) {
        return Nil;
    }
    address nodeBantu = L.First;
    do {
        if (nodeBantu->info.Nim == x.Nim) {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->next;
    } while(nodeBantu != L.First);
    return Nil;
}

void printInfo(List L) {
    if (L.First == Nil) {
        cout << "List kosong!\n";
    }else{
        address P = L.First;
        do{
            cout << "Nama   : " << P->info.Nama << endl;
            cout << "NIM    : " << P->info.Nim << endl;
            cout << "L/P    : " << P->info.Jenis_kelamin << endl;
            cout << "IPK    : " << P->info.IPK << endl;
            cout << endl;
            P = P->next;
        } while (P != L.First);
    }
}
