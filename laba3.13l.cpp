#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Структура Zodiac
struct Zodiac {
  string surname;
  string name;
  string sign;
  int birthday[3]; // день, місяць, рік
};

// Клас закритої хеш-таблиці
class ClosedHashTable {
private:
  struct Entry {
    Zodiac person;
    bool occupied;
    bool deleted;
    Entry() : occupied(false), deleted(false) {}
  };

  vector<Entry> table;
  int size;

  // Хеш-функція (проста — сума кодів символів прізвища)
  int hashFunc(const string &key) const {
    int hash = 0;
    for (char c : key)
      hash += c;
    return hash % size;
  }

public:
  ClosedHashTable(int s = 10) : size(s) { table.resize(size); }

  // Додавання елемента
  void insert(const Zodiac &person) {
    int index = hashFunc(person.surname);
    int startIndex = index;

    while (table[index].occupied && !table[index].deleted) {
      index = (index + 1) % size;
      if (index == startIndex) {
        cout << "Таблиця заповнена!\n";
        return;
      }
    }

    table[index].person = person;
    table[index].occupied = true;
    table[index].deleted = false;
  }

  // Пошук за прізвищем
  Zodiac *search(const string &key) {
    int index = hashFunc(key);
    int startIndex = index;

    while (table[index].occupied) {
      if (!table[index].deleted && table[index].person.surname == key)
        return &table[index].person;
      index = (index + 1) % size;
      if (index == startIndex)
        break;
    }
    return nullptr;
  }

  // Видалення елемента
  void remove(const string &key) {
    int index = hashFunc(key);
    int startIndex = index;

    while (table[index].occupied) {
      if (!table[index].deleted && table[index].person.surname == key) {
        table[index].deleted = true;
        cout << "Запис видалено.\n";
        return;
      }
      index = (index + 1) % size;
      if (index == startIndex)
        break;
    }
    cout << "Запис не знайдено.\n";
  }

  // Вивід усіх елементів
  void displayAll() const {
    cout << "=== Вміст хеш-таблиці ===\n";
    for (int i = 0; i < size; ++i) {
      if (table[i].occupied && !table[i].deleted) {
        const Zodiac &p = table[i].person;
        cout << i << ": " << p.surname << " " << p.name << " | " << p.sign
             << " | " << p.birthday[0] << "." << p.birthday[1] << "."
             << p.birthday[2] << endl;
      } else {
        cout << i << ": [порожньо]\n";
      }
    }
  }
};

// Тестування
int main() {
  ClosedHashTable hashTable(10);

  Zodiac p1 = {"Іваненко", "Іван", "Овен", {12, 4, 2000}};
  Zodiac p2 = {"Петренко", "Петро", "Телець", {5, 5, 1999}};
  Zodiac p3 = {"Сидоренко", "Марія", "Рак", {20, 7, 2001}};

  hashTable.insert(p1);
  hashTable.insert(p2);
  hashTable.insert(p3);

  hashTable.displayAll();

  cout << "\n=== Пошук 'Іваненко' ===\n";
  Zodiac *found = hashTable.search("Іваненко");
  if (found)
    cout << found->surname << " " << found->name << " - " << found->sign
         << endl;
  else
    cout << "Не знайдено!\n";

  cout << "\n=== Видалення 'Петренко' ===\n";
  hashTable.remove("Петренко");
  hashTable.displayAll();

  return 0;
}
