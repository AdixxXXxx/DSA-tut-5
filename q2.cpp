#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};


void insertAtEnd(Node*& head, int val) {
    Node* newNode = new Node(val);
    if (head == nullptr) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != nullptr)
        temp = temp->next;
    temp->next = newNode;
}


void display(Node* head) {
    if (head == nullptr) {
        cout << "List is empty.";
        return;
    }
    Node* temp = head;
    while (temp != nullptr) {
        cout << temp->data;
        if (temp->next) cout << "->";
        temp = temp->next;
    }
    cout << "\n";
}

int deleteAllOccurrences(Node*& head, int key) {
    int count = 0;

    while (head != nullptr && head->data == key) {
        Node* temp = head;
        head = head->next;
        delete temp;
        count++;
    }

    if (head == nullptr)
        return count;

    Node* curr = head;
    while (curr->next != nullptr) {
        if (curr->next->data == key) {
            Node* temp = curr->next;
            curr->next = curr->next->next;
            delete temp;
            count++;
        } else {
            curr = curr->next;
        }
    }
    return count;
}

int main() {
    Node* head = nullptr;

    insertAtEnd(head, 1);
    insertAtEnd(head, 2);
    insertAtEnd(head, 1);
    insertAtEnd(head, 2);
    insertAtEnd(head, 1);
    insertAtEnd(head, 3);
    insertAtEnd(head, 1);

    int key = 1;
    cout << "Original Linked List: ";
    display(head);

    int count = deleteAllOccurrences(head, key);

    cout << "\nCount of " << key << " : " << count << endl;
    cout << "Updated Linked List: ";
    display(head);

    return 0;
}
