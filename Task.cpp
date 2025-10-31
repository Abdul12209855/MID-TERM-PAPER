#include <iostream>
using namespace std;


struct Node {
    int id;
    Node* next;
    Node* prev;

    Node(int p_id) {
        id = p_id;
        next = nullptr;
        prev = nullptr;
    }
};

class ERQueue {
public:
    Node* first;
    Node* last;

    ERQueue() {
        first = nullptr;
        last = nullptr;
    }

    ~ERQueue() {
        Node* current = first;
        while (current != nullptr) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
        first = nullptr;
        last = nullptr;
        cout << "All patient records have been cleared from the system." << endl;
    }

    
    void addAtStart(int id) {
        Node* n = new Node(id);
        if (first == nullptr) {
            first = last = n;
            return;
        }
        n->next = first;
        first->prev = n;
        first = n;
}
    void addAtEnd(int id) {
        Node* n = new Node(id);
        if (last == nullptr) {
            first = last = n;
            return;
        }
        last->next = n;
        n->prev = last;
        last = n;
    }


    void addAtPosition(int id, int pos) {
        if (pos <= 1 || first == nullptr) {
            addAtStart(id);
            return;
        }

        Node* current = first;
        int index = 1;

        while (current != nullptr && index < pos) {
            current = current->next;
            index++;
        }

        if (current == nullptr) {
            addAtEnd(id);
            return;
        }

        Node* n = new Node(id);
        Node* previousNode = current->prev;

        n->next = current;
        n->prev = previousNode;
        previousNode->next = n;
        current->prev = n;
    }

    
    void removeFromStart() {
        if (first == nullptr) {
            cout << "No patients available to remove.\n";
            return;
        }

        Node* toDelete = first;

        if (first == last) {
            first = last = nullptr;
        } else {
            first = first->next;
            first->prev = nullptr;
        }

        cout << "Patient " << toDelete->id << " has been removed from the start of the queue.\n";
        delete toDelete;
    }


    void showQueue() {
        if (first == nullptr) {
            cout << "No patients currently in the queue.\n";
            return;
        }

        Node* temp = first;
        cout << "Current patients in ER queue: ";
        while (temp != nullptr) {
            cout << temp->id << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main() {
    ERQueue queue;
    cout << "\n========== EMERGENCY ROOM QUEUE MANAGEMENT ==========\n";

    queue.addAtEnd(101);
    queue.addAtEnd(102);
    queue.addAtStart(200); 
    queue.addAtPosition(150, 2);
    queue.removeFromStart();
    queue.addAtEnd(300);
    queue.showQueue();

    return 0;
}
