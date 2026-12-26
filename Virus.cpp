#include "Virus.h"
#include <iostream>

using namespace std;

Virus::Virus() {
    cout << "[Virus] Вызван конструктор" << endl;
    name = new string("Абстрактный вирус");
    contagiousness = new int(50);
    harmfulness = new double(5.0);
    sizeGb = new double(0.1);
}

Virus::~Virus() {
    cout << "[Virus] Вызван деструктор" << endl;
    delete name;
    delete contagiousness;
    delete harmfulness;
    delete sizeGb;
}

Trojan::Trojan() : Virus() {
    cout << "[Trojan] Вызван конструктор" << endl;
    *name = "Trojan";
    targetData = new string("Пароли от браузера");
}

Trojan::~Trojan() {
    cout << "[Trojan] Вызван деструктор" << endl;
    delete targetData;
}

void Trojan::showInfo() {
    cout << "Тип объекта: Trojan" << endl;
    cout << "Название: " << *name << endl;
    cout << "Заразность: " << *contagiousness << "%" << endl;
    cout << "Вредоносность: " << *harmfulness << " из 10" << endl;
    cout << "Вес файла: " << *sizeGb << " Гб" << endl;
    cout << "--> Цель кражи: " << *targetData << endl;
}

Ransomware::Ransomware() : Trojan() {
    cout << "[Ransomware] Вызван конструктор" << endl;
    *name = "Ransomware";
    ransomAmount = new int(10000);
}

Ransomware::~Ransomware() {
    cout << "[Ransomware] Вызван деструктор" << endl;
    delete ransomAmount;
}

void Ransomware::showInfo() {
    cout << "Тип объекта: Ransomware" << endl;
    cout << "Название: " << *name << endl;
    cout << "Заразность: " << *contagiousness << "%" << endl;
    cout << "Вредоносность: " << *harmfulness << " из 10" << endl;
    cout << "Вес файла: " << *sizeGb << " Гб" << endl;
    cout << "--> Цель кражи: " << *targetData << endl;
    cout << "--> Требуемый выкуп: " << *ransomAmount << " рублей" << endl;
}

void Ransomware::setRansomAmount(int amount) {
    cout << "[Ransomware] Вызван setRansomAmount()" << endl;
    if (amount < 0) {
        throw - 1;
    }
    *ransomAmount = amount;
}

Computer::Computer(string owner, Virus* v) {
    cout << "[Computer] Вызван конструктор" << endl;
    ownerName = new string(owner);
    infectedBy = v;
}

Computer::~Computer() {
    cout << "[Computer] Вызван деструктор" << endl;
    delete ownerName;
    delete infectedBy;
}

void Computer::checkSystem() {
    cout << "--- Проверка ПК пользователя: " << *ownerName << " ---" << endl;
    if (infectedBy != nullptr) {
        cout << "Внимание! Обнаружена угроза безопасности!" << endl;
        infectedBy->showInfo();
    }
    else {
        cout << "Система чиста, вирусов нет." << endl;
    }
}

void Computer::hackRansom(int newAmount) {
    cout << "[Computer] Попытка снизить сумму выкупа через dynamic_cast" << endl;
    Ransomware* r = dynamic_cast<Ransomware*>(infectedBy);

    if (r != nullptr) {
        r->setRansomAmount(newAmount);
        cout << "Успешно изменено." << endl;
    }
    else {
        throw VirusException("Ошибка dynamic_cast: данный вирус не является вымогателем и не требует выкупа!");
    }
}

Computer* Computer::createComputer(string owner, Virus* v) {
    cout << "[Computer] Статический метод createComputer()" << endl;
    if (owner.empty()) {
        throw "Ошибка создания ПК: имя владельца не может быть пустым!";
    }
    return new Computer(owner, v);
}