struct DoublyLinkedList {
    DoublyLinkedList(int key, int value)
        :key{ key }
        , value{ value }
    {

    }
    int key{};
    int value{};
    DoublyLinkedList* next{ nullptr };
    DoublyLinkedList* prev{ nullptr };
};

class LRUCache {
public:
    LRUCache(int capacity)
        :max_capacity{ capacity }
    {

    }

    int get(int key) {
        if (!linkedListMap.count(key)) {
            return -1;
        }
        incrementUse(key);
        return linkedListMap[key]->value;
    }

    void put(int key, int value) {
        if (linkedListMap.count(key)) {
            linkedListMap[key]->value = value;
        }
        else {
            DoublyLinkedList* newItem = new DoublyLinkedList(key, value);
            if (current_capacity >= max_capacity) {
                if (head == nullptr) {
                    head = tail;
                    tail = nullptr;
                }
                linkedListMap.erase(head->key);
                DoublyLinkedList* oldHead = head;
                head = head->next;
                if (head)
                    head->prev = nullptr;
                if (head == tail)
                    head = nullptr;
                delete oldHead;
                --current_capacity;
            }
            linkedListMap[key] = newItem;
            ++current_capacity;
        }
        incrementUse(key);
    }
private:
    int max_capacity{};
    int current_capacity{ 0 };
    unordered_map<int, DoublyLinkedList*> linkedListMap{};
    DoublyLinkedList* head{ nullptr };
    DoublyLinkedList* tail{ nullptr };
    void incrementUse(int key) {
        DoublyLinkedList* currentPtr = linkedListMap[key];
        if (currentPtr == tail || tail == nullptr) {
            tail = currentPtr;
            return;
        }
        else if (head == nullptr) {
            head = tail;
            head->next = currentPtr;
            head->prev = nullptr;
            currentPtr->prev = head;
            currentPtr->next = nullptr;
            tail = currentPtr;
            return;
        }
        DoublyLinkedList* right = currentPtr->next;
        DoublyLinkedList* left = currentPtr->prev;
        if (left && right) {
            left->next = right;
            right->prev = left;
        }
        else if (currentPtr == head){
            head = head->next;
            head->prev = nullptr;
        }
        currentPtr->prev = tail;
        currentPtr->next = nullptr;
        tail->next = currentPtr;
        tail = currentPtr;
    }
};