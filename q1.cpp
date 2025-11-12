#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

class SinglyLinkedList {
private:
    Node* head;

public:
    SinglyLinkedList() : head(nullptr) {}

    // (a) Insert at beginning
    void insertAtBeginning(int val) {
        Node* newNode = new Node(val);
        newNode->next = head;
        head = newNode;
        cout << val << " inserted at the beginning.\n";
    }

    // (b) Insert at end
    void insertAtEnd(int val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next)
                temp = temp->next;
            temp->next = newNode;
        }
        cout << val << " inserted at the end.\n";
    }

    // (c) Insert before/after a specific value
    void insertRelative(int val, int target, bool after) {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }

        Node* newNode = new Node(val);
        Node* temp = head;
        Node* prev = nullptr;

        while (temp && temp->data != target) {
            prev = temp;
            temp = temp->next;
        }

        if (!temp) {
            cout << "Value " << target << " not found.\n";
            delete newNode;
            return;
        }

        if (after) {
            newNode->next = temp->next;
            temp->next = newNode;
            cout << val << " inserted after " << target << ".\n";
        } else {
            if (temp == head) {
                insertAtBeginning(val);
                delete newNode; // already created earlier
            } else {
                newNode->next = temp;
                prev->next = newNode;
                cout << val << " inserted before " << target << ".\n";
            }
        }
    }

    // (d) Delete from beginning
    void deleteFromBeginning() {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        Node* temp = head;
        head = head->next;
        cout << "Deleted node with value " << temp->data << ".\n";
        delete temp;
    }

    // (e) Delete from end
    void deleteFromEnd() {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        if (!head->next) {
            cout << "Deleted node with value " << head->data << ".\n";
            delete head;
            head = nullptr;
            return;
        }
        Node* temp = head;
        while (temp->next->next)
            temp = temp->next;
        cout << "Deleted node with value " << temp->next->data << ".\n";
        delete temp->next;
        temp->next = nullptr;
    }

    // (f) Delete a specific node
    void deleteSpecific(int val) {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        if (head->data == val) {
            deleteFromBeginning();
            return;
        }
        Node* temp = head;
        while (temp->next && temp->next->data != val)
            temp = temp->next;

        if (!temp->next) {
            cout << "Value " << val << " not found.\n";
            return;
        }
        Node* delNode = temp->next;
        temp->next = delNode->next;
        cout << "Deleted node with value " << val << ".\n";
        delete delNode;
    }

    // (g) Search for a node
    void searchNode(int val) {
        Node* temp = head;
        int pos = 1;
        while (temp) {
            if (temp->data == val) {
                cout << "Value " << val << " found at position " << pos << ".\n";
                return;
            }
            pos++;
            temp = temp->next;
        }
        cout << "Value " << val << " not found in the list.\n";
    }

    // (h) Display all nodes
    void display() {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        Node* temp = head;
        cout << "List elements: ";
        while (temp) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << "\n";
    }
};

int main() {
    SinglyLinkedList list;
    int choice, value, target;
    bool after;

    do {
        cout << "\n------ Singly Linked List Menu ------\n";
        cout << "1. Insert at beginning\n";
        cout << "2. Insert at end\n";
        cout << "3. Insert before a specific value\n";
        cout << "4. Insert after a specific value\n";
        cout << "5. Delete from beginning\n";
        cout << "6. Delete from end\n";
        cout << "7. Delete a specific value\n";
        cout << "8. Search a node\n";
        cout << "9. Display list\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                list.insertAtBeginning(value);
                break;
            case 2:
                cout << "Enter value: ";
                cin >> value;
                list.insertAtEnd(value);
                break;
            case 3:
                cout << "Enter value to insert and target value: ";
                cin >> value >> target;
                list.insertRelative(value, target, false);
                break;
            case 4:
                cout << "Enter value to insert and target value: ";
                cin >> value >> target;
                list.insertRelative(value, target, true);
                break;
            case 5:
                list.deleteFromBeginning();
                break;
            case 6:
                list.deleteFromEnd();
                break;
            case 7:
                cout << "Enter value to delete: ";
                cin >> value;
                list.deleteSpecific(value);
                break;
            case 8:
                cout << "Enter value to search: ";
                cin >> value;
                list.searchNode(value);
                break;
            case 9:
                list.display();
                break;
            case 0:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
