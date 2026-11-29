#include "bstree.h"

address alokasi(infotype x) {
    address B = new Node;
    B->info = x;
    B->left = Nil;
    B->right = Nil;
    return B;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    }else if (x < root->info) {
        insertNode(root->left, x);
    }else if (x > root->info) {
        insertNode(root->right, x);
    }
    
}

address findNode(infotype x, address root) {

    if (root == Nil) {
        return Nil;
    }else if (x == root->info) {
        return root;
    }else if (x > root->info) {
        return findNode(x, root->right);
    }else{
        return findNode(x, root->left);
    }
}

void printInOrder(address root) {
    if (root == Nil) {
        return;
    }else{
        printInOrder(root->left);
        cout << root->info << " - ";
        printInOrder(root->right);
    }
}


int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return 0;
    }
    return root->info + hitungTotalInfo(root->left, start) + hitungTotalInfo(root->right, start);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);

    if (kiri > kanan) {
        return kiri;
    }else{
        return kanan;
    }
}


void printPreOrder(address root){
    if (root == Nil) {
        return;
    }else{
        cout << root->info << " - ";
        printPreOrder(root->left);
        printPreOrder(root->right);
    }
}

void printPostOrder(address root){
    if (root == Nil) {
        return;
    }else{
        printPostOrder(root->left);
        printPostOrder(root->right);
        cout << root->info << " - ";
    }
}
