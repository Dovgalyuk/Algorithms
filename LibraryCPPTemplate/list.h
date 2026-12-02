#ifndef LIST_H
#define LIST_H

template <typename T>
struct Node {
    T data;
    Node* next;
    Node* prev;
};

template <typename T>
class List {
public:
    List() {
        dummy = new Node<T>();
        dummy->next = dummy;
        dummy->prev = dummy;
    }

    // Конструктор копирования
    List(const List& other) {
        dummy = new Node<T>();
        dummy->next = dummy;
        dummy->prev = dummy;
        Node<T>* cur = other.dummy->next;
        while (cur != other.dummy) {
            push_back(cur->data);
            cur = cur->next;
        }
    }

    // Оператор присваивания
    List& operator=(const List& other) {
        if (this != &other) {
            // Очищаем текущий список
            Node<T>* cur = dummy->next;
            while (cur != dummy) {
                Node<T>* next = cur->next;
                delete cur;
                cur = next;
            }
            dummy->next = dummy;
            dummy->prev = dummy;

            cur = other.dummy->next;
            while (cur != other.dummy) {
                push_back(cur->data);
                cur = cur->next;
            }
        }
        return *this;
    }

    ~List() {
        Node<T>* cur = dummy->next;
        while (cur != dummy) {
            Node<T>* next = cur->next;
            delete cur;
            cur = next;
        }
        delete dummy;
    }

    void push_back(const T& val) {
        Node<T>* n = new Node<T>{ val, dummy, dummy->prev };
        dummy->prev->next = n;
        dummy->prev = n;
    }

    void erase(Node<T>* node) {
        if (node == dummy) return;
        node->prev->next = node->next;
        node->next->prev = node->prev;
        delete node;
    }

    Node<T>* begin() { return dummy->next; }
    Node<T>* end() { return dummy; }
    const Node<T>* begin() const { return dummy->next; }
    const Node<T>* end() const { return dummy; }

private:
    Node<T>* dummy;
};

#endif
