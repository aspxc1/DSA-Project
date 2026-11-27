#ifndef DSA_PROJECT_LINKEDLIST_H
#define DSA_PROJECT_LINKEDLIST_H

#include <string>
#include <sstream>
#include <iomanip>
using namespace std;

template <typename T>
struct Node {
    T data;
    Node<T> *next;

    Node(const T& val) : data(val), next(nullptr) {}
};

template <typename T>
class LinkedList {
    private:

    Node<T> *head;
    Node<T> *tail;
    int size;

    public:

    LinkedList() : head(nullptr), tail(nullptr), size(0) {};
    ~LinkedList() { clear();};

    bool empty() const{
        return head == nullptr;
    };

    int getSize() const{ return size; };
    Node<T> *getHead() { return head; };
    Node<T> *getTail() { return tail; };

    void clear() {

        while (head != nullptr) {
            Node<T> *temp = head->next;
            delete head;
            head = temp;
        }
        tail = nullptr;
        size = 0;
    }

    void append(const T& val) {
        Node<T> *temp = new Node<T>(val);
        if (head == nullptr) {
            head = tail = temp;
        }
        else {
            tail->next = temp;
            tail = temp;
        }
        size++;
    }

    T* findById(const string& id) {
        Node<T> *temp = head;
        while (temp != nullptr) {
            if (temp->data.getId() == id) { // All the classes should have a getId method so this should be fine
                return &temp->data;
            }
            temp = temp->next;
        }
        return nullptr;
    }

    bool removeById(const string& id) {
        if (empty())
            return false;
        if (head->data.getId() == id) {
            Node<T> *temp = head;
            head = head->next;
            delete temp;
            if (head == nullptr)
                tail = nullptr;
            size--;
            return true;
        }
        Node<T> *temp = head->next;
        Node<T> *temp2 = head;
        while (temp != nullptr) {
            if (temp->data.getId() == id) {
                temp2->next = temp->next;
                if (tail == temp)
                    tail = temp2;
                delete temp;
                size--;
                return true;
            }
            temp2 = temp;
            temp = temp->next;
        }
        return false;

    }

    string generateId(char letter) const{
        string numPart;
        if (empty())
            return string(1, letter) + "0101";

        numPart = tail->data.getId().substr(1);

        int num = stoi(numPart);

        ostringstream oss;
        oss << letter << setw(4) << setfill('0') << (num + 1);
        return oss.str();
    }



};


#endif //DSA_PROJECT_LINKEDLIST_H
