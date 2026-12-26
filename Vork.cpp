#include <iostream>
#include <string>
#include "Virus.h"

using namespace std;

int main() {

    string ownerName;
    int virusChoice;
    int newRansom;

    cout << "Введите имя владельца ПК: ";
    getline(cin, ownerName);

    cout << "\nВыберите тип вируса:" << endl;
    cout << "1 - Trojan" << endl;
    cout << "2 - Ransomware" << endl;
    cout << "Ваш выбор: ";
    cin >> virusChoice;

    Virus* v = nullptr;
    if (virusChoice == 2) {
        v = new Ransomware();
    }
    else {
        v = new Trojan();
    }

    Computer* pc = nullptr;

    try {
        pc = Computer::createComputer(ownerName, v);

        cout << "\n--- Текущее состояние системы ---" << endl;
        pc->checkSystem();

        cout << "\nВведите новую сумму выкупа: ";
        cin >> newRansom;

        pc->hackRansom(newRansom);

        cout << "\n--- Состояние системы после изменения ---" << endl;
        pc->checkSystem();
    }
    catch (const VirusException& e) {
        cout << "\n[Перехвачено исключение класса VirusException]: " << e.getMessage() << endl;
    }
    catch (int errorCode) {
        cout << "\n[Перехвачено исключение типа int]: Некорректная сумма выкупа! Код ошибки: " << errorCode << endl;
    }
    catch (const char* errorMsg) {
        cout << "\n[Перехвачено исключение типа const char*]: " << errorMsg << endl;
    }

    cout << "\n=== ОЧИСТКА ПАМЯТИ ===" << endl;
    if (pc != nullptr) {
        delete pc;
    }
    else {
        delete v;
    }

    return 0;
}