#include <iostream>
using namespace std;

class Student {
public:
    int rollNo;
    string name;
    float marks;
    Student* left;
    Student* right;

    Student(int r, string n, float m) {
        rollNo = r;
        name = n;
        marks = m;
        left = right = NULL;
    }
};

class BST {
private:
    Student* root;

    Student* insert(Student* root, int rollNo, string name, float marks) {
        if (root == NULL)
            return new Student(rollNo, name, marks);

        if (rollNo < root->rollNo)
            root->left = insert(root->left, rollNo, name, marks);
        else if (rollNo > root->rollNo)
            root->right = insert(root->right, rollNo, name, marks);

        return root;
    }

    Student* search(Student* root, int rollNo) {
        if (root == NULL || root->rollNo == rollNo)
            return root;

        if (rollNo < root->rollNo)
            return search(root->left, rollNo);

        return search(root->right, rollNo);
    }

    Student* findMin(Student* root) {
        while (root->left != NULL)
            root = root->left;
        return root;
    }

    Student* deleteNode(Student* root, int rollNo) {
        if (root == NULL) return root;

        if (rollNo < root->rollNo)
            root->left = deleteNode(root->left, rollNo);
        else if (rollNo > root->rollNo)
            root->right = deleteNode(root->right, rollNo);
        else {
            if (root->left == NULL) {
                Student* temp = root->right;
                delete root;
                return temp;
            }
            else if (root->right == NULL) {
                Student* temp = root->left;
                delete root;
                return temp;
            }

            Student* temp = findMin(root->right);
            root->rollNo = temp->rollNo;
            root->name = temp->name;
            root->marks = temp->marks;

            root->right = deleteNode(root->right, temp->rollNo);
        }
        return root;
    }

    void inorder(Student* root) {
        if (root != NULL) {
            inorder(root->left);
            cout << "Roll No: " << root->rollNo
                 << ", Name: " << root->name
                 << ", Marks: " << root->marks << endl;
            inorder(root->right);
        }
    }

public:
    BST() {
        root = NULL;
    }

    void insert(int rollNo, string name, float marks) {
        root = insert(root, rollNo, name, marks);
    }

    void search(int rollNo) {
        Student* result = search(root, rollNo);
        if (result != NULL) {
            cout << "Record Found:\n";
            cout << "Roll No: " << result->rollNo
                 << ", Name: " << result->name
                 << ", Marks: " << result->marks << endl;
        } else {
            cout << "Record not found.\n";
        }
    }

    void deleteRecord(int rollNo) {
        root = deleteNode(root, rollNo);
    }

    void display() {
        cout << "\nStudent Records (Sorted):\n";
        inorder(root);
    }
};

int main() {
    BST tree;
    int choice, rollNo;
    string name;
    float marks;

    do {
        cout << "\n--- Student Record Management ---\n";
        cout << "1. Insert Record\n";
        cout << "2. Search Record\n";
        cout << "3. Delete Record\n";
        cout << "4. Display Records\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Roll No: ";
            cin >> rollNo;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Marks: ";
            cin >> marks;
            tree.insert(rollNo, name, marks);
            break;

        case 2:
            cout << "Enter Roll No to search: ";
            cin >> rollNo;
            tree.search(rollNo);
            break;

        case 3:
            cout << "Enter Roll No to delete: ";
            cin >> rollNo;
            tree.deleteRecord(rollNo);
            break;

        case 4:
            tree.display();
            break;

        case 5:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}
