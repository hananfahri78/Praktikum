#include "bstree.h"

int main() {

    address root = Nil;
    
    // No 1
    // cout << "Hello World!" << endl;
    // insertNode(root, 1);
    // insertNode(root, 2);
    // insertNode(root, 6);
    // insertNode(root, 4);
    // insertNode(root, 5);
    // insertNode(root, 3);
    // insertNode(root, 6);
    // insertNode(root, 7);
    // printInOrder(root);
    
    // No 2
    // cout << "\n";
    // cout << "Kedalaman : " << hitungKedalaman(root, 0) << endl;
    // cout << "Jumlah Node : " << hitungJumlahNode(root) << endl;
    // cout << "total : " << hitungTotalInfo(root, 0) << endl; 

    // No 3
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);
    cout << "Preorder: ";
    printPreOrder(root); cout << endl;
    cout << "Post Order: ";
    printPostOrder(root);

    return 0;
}