#include <iostream>
#include <map>
#include <string>
#include <cstdlib>
#include <ctime>
#include <stdexcept>

using namespace std;

// Ввод целого числа с проверкой
int readInt(const string& text, int minV, int maxV) {
    while (true) {
        cout << text;
        string s;
        if (!getline(cin, s)) {
            cout << "\nВвод закрыт, выход.\n";
            exit(0);
        }

        try {
            size_t pos = 0;
            int x = stoi(s, &pos);
            if (pos != s.size() || x < minV || x > maxV) {
                throw out_of_range("неверное число");
            }
            return x;
        }
        catch (const exception&) {
            cout << "Ошибка! Нужно ввести число от " << minV << " до " << maxV << ".\n";
        }
    }
}

// Ввод имени с проверкой
string readString(const string& prompt, size_t maxLen = 40) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) {
            cout << "\nВвод закрыт, выход.\n";
            exit(0);
        }
        if (!s.empty() && s.size() <= maxLen) {
            return s;
        }
        cout << "Ошибка: текст не должен быть пустым или длиннее " << maxLen << " символов.\n";
    }
}

// Структура серверных компонентов
struct ServerComponent {
    int id;
    string category;
    string model;
    int price;
    int quantity;
};

// Шаблонный класс
template <typename T>
class ServerWareHouse {
private:
    map<int, T> items; // контейнер map
    int nextId = 1; // инициализировал переменную из за ошибки

public:
    void add(const string& category, const string& model, int price, int quantity) {
        items[nextId] = T{nextId, category, model, price, quantity};
        cout << "Добавлено под ID: " << nextId << "\n";
        nextId++;
    }

    void showAll() const {
        if (items.empty()) {
            cout << "Склад пуст.\n";
            return;
        }
        for (const auto& [id, item] : items) {
            cout << "[" << id << "]" << item.category << " | " << item.model
                << " | Цена: " << item.price << " | Остаток: " << item.quantity << "шт. \n";
        }
    }

    void update(int id) {
        auto it = items.find(id);
        if (it == items.end()) {
            cout << "Комлектующая с таким ID не найдена.\n";
            return;
        }
        it->second.category = readString("Новая категория: ");
        it->second.model = readString("Новая модель: ");
        it->second.price = readInt("Новая цена: ", 1, 10000000);
        cout << "Данные обновлены.\n";
    }

    void takeOne(int id) {
        auto it = items.find(id);
        if (it == items.end()) {
            cout << "ID не найден.\n";
            return;
        }
        if (it->second.quantity > 0) {
            it->second.quantity--;
            cout << "Выдана 1 шт. Остаток: " << it->second.quantity << "\n";
        } else {
            cout << "Ошибка: товара нет в наличии (остаток 0).\n";

        }
    }

    void increaseQuantity(int id, int amount) {
        auto it = items.find(id);
        if (it == items.end()) {
            cout << "ID не найден.\n";
            return;
        }
        it->second.quantity += amount;
        cout << "Запас пополнен. Новый остаток: " << it->second.quantity << "\n";
    }

    void remove(int id) {
        if (items.erase(id)) cout << "Удалено.\n";
        else cout << "ID не найден.\n";
    }
};

int main() {
    ServerWareHouse<ServerComponent> wh;

    while (true) {
        cout << "\n=== Склад серверных комплектующих ===\n"
             << "1. Добавить\n2. Показать все\n3. Изменить\n4. Удалить\n"
             << "5. Выдать 1 шт.\n6. Пополнить запас\n0. Выход\n";

        int choice = readInt("Выбор: ", 0, 6);
        if (choice == 0) break;

        if (choice == 1) {
            string category = readString("Категория: ");
            string model = readString("Модель: ");
            int price = readInt("Цена: ", 1, 10000000);
            int quantity = readInt("Количество: ", 0, 100000);
            wh.add(category, model, price, quantity);
        } else if (choice == 2) {
            wh.showAll();
        } else {
            int id = readInt("ID: ", 1, 1000000);
            switch (choice) {
                case 3: wh.update(id); break;
                case 4: wh.remove(id); break;
                case 5: wh.takeOne(id); break;
                case 6: wh.increaseQuantity(id, readInt("Сколько добавить: ", 1, 100000)); break;
            }
        }
    }
}
