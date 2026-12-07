#include <iostream>
using namespace std;

struct Worker// Структура для хранения данных о работнике
{
    string fio;    // fio = ФИО работника
    int days;      // days = отработанные дни
    double oplata; // oplata = оплата за один отработанный день
    double premia; // premia = премия
};

void printWorker(Worker ad)// Функция вывода данных и расчета зарплаты. Принимает структуру по значению.
{
    // "Fio: " = "ФИО: "
    cout << "Fio: " << ad.fio << endl;
    
    // "Otrabotannye dni: " = "Отработанные дни: "
    cout << "Otrabotannye dni: " << ad.days << endl;
    
    // "Oplata truda: " = "Оплата труда (за день): "
    cout << "Oplata truda: " << ad.oplata << endl;
    
    // "Premiya: " = "Премия: "
    cout << "Premiya: " << ad.premia << endl;
    
    // "Salary: " = "Заработная плата (Итог): "
    // Формула: (отработанные дни * оплата за день) + премия
    cout << "Salary: " << (ad.days * ad.oplata + ad.premia) << endl;
}

int main()
{
    Worker ad; // ad = экземпляр структуры Worker
    
    // "Enter FIO: " = "Введите ФИО: "
    cout << "Enter FIO: ";
    cin >> ad.fio;
    
    // "Enter otrabotannye dni: " = "Введите отработанные дни: "
    cout << "Enter otrabotannye dni: ";
    cin >> ad.days;
    
    // "Enter oplata: " = "Введите оплату (за день): "
    cout << "Enter oplata: ";
    cin >> ad.oplata;
    
    // "Enter premiya: " = "Введите премию: "
    cout << "Enter premiya: ";
    cin >> ad.premia;
    
    cout << endl; // Пустая строка для разделения
    printWorker(ad); // Вызываем функцию для расчета и вывода
    return 0;
}