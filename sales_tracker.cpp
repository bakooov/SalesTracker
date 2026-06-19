#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <windows.h>

using namespace std;

struct Product {
    string name;
    double purchasePrice;
    double sellPrice;
};

struct OrderItem {
    string productName;
    int quantity;
    double sellPrice;
    double purchasePrice;
    double totalRevenue;
    double totalProfit;
};

struct Order {
    int orderNumber;
    vector<OrderItem> items;
    double totalRevenue;
    double totalProfit;
    string date;
};

class SalesTracker {
private:
    vector<Product> catalog;
    vector<Order> orders;
    int orderCounter = 0;
    int clientCount = 0;
    double totalRevenue = 0;
    double totalProfit = 0;
    const string FILENAME = "sales.txt";

public:
    SalesTracker() {
        initializeCatalog();
        loadFromFile();
    }

    ~SalesTracker() {
        saveToFile();
    }

    void initializeCatalog() {
        catalog.push_back({ "Ноутбук", 35000, 45000 });
        catalog.push_back({ "Смартфон", 20000, 28000 });
        catalog.push_back({ "Наушники", 1500, 2500 });
        catalog.push_back({ "Клавиатура", 800, 1500 });
        catalog.push_back({ "Мышь", 500, 900 });
        catalog.push_back({ "Монитор", 12000, 18000 });
        catalog.push_back({ "Внешний диск", 3000, 4500 });
        catalog.push_back({ "Флешка", 400, 800 });
        catalog.push_back({ "Чехол", 200, 500 });
        catalog.push_back({ "Зарядка", 600, 1200 });
    }

    void showCatalog() {
        cout << "\n=== ДОСТУПНЫЕ ТОВАРЫ ===\n";
        cout << "+----+---------------------+------------+------------+\n";
        cout << "| N  | Название            | Закупочная | Цена       |\n";
        cout << "|    |                     | цена (руб) | продажи    |\n";
        cout << "+----+---------------------+------------+------------+\n";

        for (int i = 0; i < (int)catalog.size(); i++) {
            cout << "| " << setw(2) << i + 1 << " | "
                << setw(19) << catalog[i].name << " | "
                << setw(10) << catalog[i].purchasePrice << " | "
                << setw(10) << catalog[i].sellPrice << " |\n";
        }
        cout << "+----+---------------------+------------+------------+\n";
    }

    void addOrder() {
        if (catalog.empty()) {
            cout << "ОШИБКА: Каталог товаров пуст!\n";
            return;
        }

        orderCounter++;
        Order newOrder;
        newOrder.orderNumber = orderCounter;
        newOrder.totalRevenue = 0;
        newOrder.totalProfit = 0;

        time_t now = time(0);
        char dt[26];
        ctime_s(dt, sizeof(dt), &now);
        newOrder.date = dt;

        cout << "\n=== НОВЫЙ ЗАКАЗ #" << orderCounter << " ===\n";

        bool continueShopping = true;

        while (continueShopping) {
            showCatalog();

            int choice;
            cout << "\nВыберите номер товара (1-" << catalog.size() << "), или 0 для завершения заказа: ";
            cin >> choice;

            if (choice == 0) {
                break;
            }

            if (choice < 1 || choice >(int)catalog.size()) {
                cout << "ОШИБКА: Неверный номер!\n";
                continue;
            }

            Product selected = catalog[choice - 1];

            int quantity;
            cout << "Введите количество: ";
            cin >> quantity;

            if (quantity <= 0) {
                cout << "ОШИБКА: Количество должно быть больше 0!\n";
                continue;
            }

            double sellPrice;
            cout << "Введите цену продажи за единицу (руб) [рекомендуемая: " << selected.sellPrice << "]: ";
            cin >> sellPrice;

            if (sellPrice <= 0) {
                cout << "Использую рекомендованную цену.\n";
                sellPrice = selected.sellPrice;
            }

            double totalRev = sellPrice * quantity;
            double totalProf = (sellPrice - selected.purchasePrice) * quantity;

            OrderItem item;
            item.productName = selected.name;
            item.quantity = quantity;
            item.sellPrice = sellPrice;
            item.purchasePrice = selected.purchasePrice;
            item.totalRevenue = totalRev;
            item.totalProfit = totalProf;

            newOrder.items.push_back(item);
            newOrder.totalRevenue += totalRev;
            newOrder.totalProfit += totalProf;

            cout << "\nТОВАР ДОБАВЛЕН В ЗАКАЗ!\n";
            cout << "   Товар: " << selected.name << "\n";
            cout << "   Количество: " << quantity << "\n";
            cout << "   Цена за шт: " << sellPrice << " руб\n";
            cout << "   Выручка: " << totalRev << " руб\n";
            cout << "   Прибыль: " << totalProf << " руб\n";
            cout << "   Текущая сумма заказа: " << newOrder.totalRevenue << " руб\n";

            cout << "\nПродолжить добавлять товары? (1 - да, 0 - нет): ";
            cin >> continueShopping;
        }

        if (newOrder.items.empty()) {
            cout << "Заказ отменен (нет товаров).\n";
            orderCounter--;
            return;
        }

        orders.push_back(newOrder);
        clientCount++;
        totalRevenue += newOrder.totalRevenue;
        totalProfit += newOrder.totalProfit;

        cout << "\n========================================\n";
        cout << "ЗАКАЗ #" << orderCounter << " ОФОРМЛЕН!\n";
        cout << "----------------------------------------\n";
        cout << "Количество товаров: " << newOrder.items.size() << "\n";
        cout << "Общая выручка: " << newOrder.totalRevenue << " руб\n";
        cout << "Общая прибыль: " << newOrder.totalProfit << " руб\n";
        cout << "Всего клиентов: " << clientCount << "\n";
        cout << "========================================\n";
    }

    void showStats() {
        if (orders.empty()) {
            cout << "\nНет заказов для отображения.\n";
            return;
        }

        cout << "\n=== ТЕКУЩАЯ СТАТИСТИКА ===\n";
        cout << "Клиентов: " << clientCount << "\n";
        cout << "Всего заказов: " << orders.size() << "\n";
        cout << "Общая выручка: " << totalRevenue << " руб\n";
        cout << "Чистая прибыль: " << totalProfit << " руб\n";
        cout << "Маржинальность: " << fixed << setprecision(1)
            << (totalRevenue > 0 ? (totalProfit / totalRevenue * 100) : 0) << "%\n";
        cout << "Средний чек: " << fixed << setprecision(2)
            << (clientCount > 0 ? totalRevenue / clientCount : 0) << " руб\n";

        cout << "\n=== ПОСЛЕДНИЕ 5 ЗАКАЗОВ ===\n";
        cout << "+----------+---------------------+------------+------------+\n";
        cout << "| Заказ #  | Товаров             | Выручка    | Прибыль    |\n";
        cout << "+----------+---------------------+------------+------------+\n";

        int start = max(0, (int)orders.size() - 5);
        for (int i = orders.size() - 1; i >= start; i--) {
            cout << "| " << setw(8) << orders[i].orderNumber << " | "
                << setw(19) << orders[i].items.size() << " | "
                << setw(10) << orders[i].totalRevenue << " | "
                << setw(10) << orders[i].totalProfit << " |\n";
        }
        cout << "+----------+---------------------+------------+------------+\n";
    }

    void showDetailedReport() {
        if (orders.empty()) {
            cout << "\nНет заказов для отчета.\n";
            return;
        }

        cout << "\n=== ПОДРОБНЫЙ ОТЧЕТ ПО ТОВАРАМ ===\n";

        vector<string> uniqueProducts;
        vector<int> quantities;
        vector<double> revenues;
        vector<double> profits;

        for (const auto& order : orders) {
            for (const auto& item : order.items) {
                auto it = find(uniqueProducts.begin(), uniqueProducts.end(), item.productName);
                if (it == uniqueProducts.end()) {
                    uniqueProducts.push_back(item.productName);
                    quantities.push_back(item.quantity);
                    revenues.push_back(item.totalRevenue);
                    profits.push_back(item.totalProfit);
                }
                else {
                    int index = (int)(it - uniqueProducts.begin());
                    quantities[index] += item.quantity;
                    revenues[index] += item.totalRevenue;
                    profits[index] += item.totalProfit;
                }
            }
        }

        cout << "+---------------------+----------+------------+------------+------------+\n";
        cout << "| Товар               | Кол-во   | Выручка    | Прибыль    | Маржа      |\n";
        cout << "+---------------------+----------+------------+------------+------------+\n";

        for (int i = 0; i < (int)uniqueProducts.size(); i++) {
            double margin = (revenues[i] > 0) ? (profits[i] / revenues[i] * 100) : 0;
            cout << "| " << setw(19) << uniqueProducts[i] << " | "
                << setw(8) << quantities[i] << " | "
                << setw(10) << revenues[i] << " | "
                << setw(10) << profits[i] << " | "
                << setw(10) << fixed << setprecision(1) << margin << "% |\n";
        }
        cout << "+---------------------+----------+------------+------------+------------+\n";

        cout << "\n=== ОБЩАЯ СТАТИСТИКА ===\n";
        cout << "   Всего заказов: " << orders.size() << "\n";
        cout << "   Всего клиентов: " << clientCount << "\n";
        cout << "   Общая выручка: " << totalRevenue << " руб\n";
        cout << "   Общая прибыль: " << totalProfit << " руб\n";
        cout << "   Средний чек: " << fixed << setprecision(2)
            << (clientCount > 0 ? totalRevenue / clientCount : 0) << " руб\n";
    }

    void showOrderDetails() {
        if (orders.empty()) {
            cout << "\nНет заказов для просмотра.\n";
            return;
        }

        cout << "\n=== СПИСОК ЗАКАЗОВ ===\n";
        cout << "+----------+---------------------+------------+------------+\n";
        cout << "| Заказ #  | Товаров             | Выручка    | Прибыль    |\n";
        cout << "+----------+---------------------+------------+------------+\n";

        for (int i = (int)orders.size() - 1; i >= 0; i--) {
            cout << "| " << setw(8) << orders[i].orderNumber << " | "
                << setw(19) << orders[i].items.size() << " | "
                << setw(10) << orders[i].totalRevenue << " | "
                << setw(10) << orders[i].totalProfit << " |\n";
        }
        cout << "+----------+---------------------+------------+------------+\n";

        int orderNum;
        cout << "\nВведите номер заказа для просмотра деталей (0 - отмена): ";
        cin >> orderNum;

        if (orderNum == 0) return;

        auto it = find_if(orders.begin(), orders.end(),
            [orderNum](const Order& o) { return o.orderNumber == orderNum; });

        if (it == orders.end()) {
            cout << "Заказ с номером " << orderNum << " не найден!\n";
            return;
        }

        cout << "\n=== ЗАКАЗ #" << it->orderNumber << " ===\n";
        cout << "Дата: " << it->date;
        cout << "+---------------------+----------+------------+------------+------------+\n";
        cout << "| Товар               | Кол-во   | Цена       | Выручка    | Прибыль    |\n";
        cout << "+---------------------+----------+------------+------------+------------+\n";

        for (const auto& item : it->items) {
            cout << "| " << setw(19) << item.productName << " | "
                << setw(8) << item.quantity << " | "
                << setw(10) << item.sellPrice << " | "
                << setw(10) << item.totalRevenue << " | "
                << setw(10) << item.totalProfit << " |\n";
        }
        cout << "+---------------------+----------+------------+------------+------------+\n";
        cout << "ИТОГО по заказу:\n";
        cout << "   Выручка: " << it->totalRevenue << " руб\n";
        cout << "   Прибыль: " << it->totalProfit << " руб\n";
    }

    void saveToFile() {
        ofstream file(FILENAME);
        if (!file.is_open()) {
            cout << "Не удалось сохранить данные!\n";
            return;
        }

        time_t now = time(0);
        char dt[26];
        ctime_s(dt, sizeof(dt), &now);

        file << "=== ОТЧЕТ ПО ПРОДАЖАМ ===\n";
        file << "Дата: " << dt;
        file << "Клиентов: " << clientCount << "\n";
        file << "Всего заказов: " << orders.size() << "\n";
        file << "Общая выручка: " << totalRevenue << " руб\n";
        file << "Чистая прибыль: " << totalProfit << " руб\n";
        file << "Маржинальность: " << fixed << setprecision(1)
            << (totalRevenue > 0 ? (totalProfit / totalRevenue * 100) : 0) << "%\n\n";

        file << "=== ДЕТАЛИ ЗАКАЗОВ ===\n";
        file << "Номер заказа|Товар|Кол-во|Цена продажи|Закупочная цена|Выручка|Прибыль\n";

        for (const auto& order : orders) {
            for (const auto& item : order.items) {
                file << order.orderNumber << "|"
                    << item.productName << "|"
                    << item.quantity << "|"
                    << item.sellPrice << "|"
                    << item.purchasePrice << "|"
                    << item.totalRevenue << "|"
                    << item.totalProfit << "\n";
            }
        }

        file.close();
        cout << "Данные сохранены в файл " << FILENAME << "\n";
    }

    void loadFromFile() {
        ifstream file(FILENAME);
        if (!file.is_open()) {
            return;
        }

        string line;
        while (getline(file, line) && line.find("Номер заказа|Товар|Кол-во|") == string::npos) {
            if (line.find("Клиентов:") != string::npos) {
                size_t pos = line.find(":") + 2;
                clientCount = stoi(line.substr(pos));
            }
            if (line.find("Всего заказов:") != string::npos) {
                size_t pos = line.find(":") + 2;
                orderCounter = stoi(line.substr(pos));
            }
            if (line.find("Общая выручка:") != string::npos) {
                size_t pos = line.find(":") + 2;
                size_t end = line.find(" ");
                totalRevenue = stod(line.substr(pos, end - pos));
            }
            if (line.find("Чистая прибыль:") != string::npos) {
                size_t pos = line.find(":") + 2;
                size_t end = line.find(" ");
                totalProfit = stod(line.substr(pos, end - pos));
            }
        }

        while (getline(file, line)) {
            if (line.empty()) continue;

            size_t pos1 = line.find('|');
            size_t pos2 = line.find('|', pos1 + 1);
            size_t pos3 = line.find('|', pos2 + 1);
            size_t pos4 = line.find('|', pos3 + 1);
            size_t pos5 = line.find('|', pos4 + 1);
            size_t pos6 = line.find('|', pos5 + 1);
            size_t pos7 = line.find('|', pos6 + 1);

            if (pos1 != string::npos && pos2 != string::npos &&
                pos3 != string::npos && pos4 != string::npos &&
                pos5 != string::npos && pos6 != string::npos &&
                pos7 != string::npos) {

                int orderNum = stoi(line.substr(0, pos1));
                string productName = line.substr(pos1 + 1, pos2 - pos1 - 1);
                int quantity = stoi(line.substr(pos2 + 1, pos3 - pos2 - 1));
                double sellPrice = stod(line.substr(pos3 + 1, pos4 - pos3 - 1));
                double purchasePrice = stod(line.substr(pos4 + 1, pos5 - pos4 - 1));
                double totalRev = stod(line.substr(pos5 + 1, pos6 - pos5 - 1));
                double totalProf = stod(line.substr(pos6 + 1, pos7 - pos6 - 1));

                OrderItem item;
                item.productName = productName;
                item.quantity = quantity;
                item.sellPrice = sellPrice;
                item.purchasePrice = purchasePrice;
                item.totalRevenue = totalRev;
                item.totalProfit = totalProf;

                auto it = find_if(orders.begin(), orders.end(),
                    [orderNum](const Order& o) { return o.orderNumber == orderNum; });

                if (it == orders.end()) {
                    Order newOrder;
                    newOrder.orderNumber = orderNum;
                    newOrder.totalRevenue = 0;
                    newOrder.totalProfit = 0;
                    newOrder.date = "";
                    newOrder.items.push_back(item);
                    newOrder.totalRevenue += totalRev;
                    newOrder.totalProfit += totalProf;
                    orders.push_back(newOrder);
                }
                else {
                    it->items.push_back(item);
                    it->totalRevenue += totalRev;
                    it->totalProfit += totalProf;
                }
            }
        }

        file.close();
        if (!orders.empty()) {
            cout << "Загружено " << orders.size() << " заказов из файла\n";
        }
    }

    void showMenu() {
        cout << "\n========================================\n";
        cout << "    СИСТЕМА УЧЕТА ПРОДАЖ\n";
        cout << "========================================\n";
        cout << "\nГЛАВНОЕ МЕНЮ:\n";
        cout << "1. Новый заказ (несколько товаров)\n";
        cout << "2. Показать статистику\n";
        cout << "3. Детальный отчет по товарам\n";
        cout << "4. Просмотр заказов\n";
        cout << "5. Показать каталог товаров\n";
        cout << "6. Сохранить отчет в файл\n";
        cout << "7. Выход\n";
        cout << "\nВыберите действие (1-7): ";
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    SalesTracker tracker;
    int choice;

    while (true) {
        tracker.showMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            tracker.addOrder();
            break;
        case 2:
            tracker.showStats();
            break;
        case 3:
            tracker.showDetailedReport();
            break;
        case 4:
            tracker.showOrderDetails();
            break;
        case 5:
            tracker.showCatalog();
            break;
        case 6:
            tracker.saveToFile();
            break;
        case 7:
            cout << "\nСохраняем данные...\n";
            cout << "До свидания!\n";
            return 0;
        default:
            cout << "Неверный выбор! Попробуйте снова.\n";
        }
    }

    return 0;
}