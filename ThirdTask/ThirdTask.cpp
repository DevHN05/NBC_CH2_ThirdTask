#include <iostream>
#include <string>

using namespace std;

class Item {
public:
	Item() : name_(""), price_(0) {}

	Item(const string& name, int price) : name_(name), price_(price) {}

    const string& GetName() const {
        return name_;
    }

    int GetPrice() const {
        return price_;
    }

    void Clear() {
        name_ = "";
        price_ = 0;
    }

    void PrintInfo() const {
        cout << "name: " << GetName() << ", price: " << GetPrice() << endl;
    }

private:
    string name_;
	int price_;
};

template<typename T>

class Inventory {
public:
    Inventory(int capacity = 10) : size_(0){
        if (capacity <= 0) {
            capacity = 1;
		}

        capacity_ = capacity;
        pItems_ = new T[capacity_];
    }

    ~Inventory() {
        delete[] pItems_;
		pItems_ = nullptr;
    }

    void AddItem(const T& item) {
        if (size_ >= capacity_) {
            cout << "Inventory is full. Cannot add more items." << endl;
            return;
		}

		pItems_[size_++] = item;
    }

    void RemoveLastItem() {
        if (size_ <= 0) {
            cout << "Inventory is empty. No items to remove." << endl;
            return;
        }

		pItems_[--size_].Clear();
    }

    int GetSize() const {
        return size_;
    }

    int GetCapacity() const {
        return capacity_;
    }

    void PrintAllItems() const {
        for (int i = 0; i < size_; i++) {
            cout << "Item " << i + 1 << ": ";
			pItems_[i].PrintInfo();
		}
    }

private:
    T* pItems_;
	int capacity_;
    int size_;
};

int main() {
	Inventory<Item>* itemInventory = new Inventory<Item>();

    for (int i = 0; i < 11; i++) {
		itemInventory->AddItem(Item("Item" + to_string(i), i * 100));
    }

	itemInventory->PrintAllItems();

    delete itemInventory;
    return 0;
}