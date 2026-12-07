#include <iostream>
using namespace std;

struct Advertising // Структура для хранения данных о рекламе
{
    int adsShown;                      // adsShown = количество показанных объявлений
    double clickThroughRatePercentage; // clickThroughRatePercentage = процент посетителей, кликнувших по рекламе (CTR)
    double averageEarningsPerClick;    // averageEarningsPerClick = средний заработок за один клик
};

void printAdvertising(Advertising ad)// Функция вывода данных и подсчета дохода. Принимает структуру по значению.
{
    using namespace std;
    // "Number of ads shown: " = "Количество показанных объявлений: "
    cout << "Number of ads shown: " << ad.adsShown << endl;
    
    // "Click through rate: " = "Процент кликов (кликабельность): "
    cout << "Click through rate: " << ad.clickThroughRatePercentage << endl;
    
    // "Average earnings per click: $" = "Средний заработок за клик: $"
    cout << "Average earnings per click: $" << ad.averageEarningsPerClick << endl;
    
    // "Total Earnings: $" = "Общий доход: $"
    // Формула дохода: (показы) * (процент кликов / 100, чтобы перевести в дробь) * (доход за клик)
    cout << "Total Earnings: $" << (ad.adsShown * ad.clickThroughRatePercentage / 100 * ad.averageEarningsPerClick) << endl;
}

int main()
{
    Advertising ad; // ad = сокращение от Advertising (экземпляр структуры)
    
    // "How many ads were shown today? " = "Сколько объявлений было показано сегодня?"
    cout << "How many ads were shown today? ";
    cin >> ad.adsShown;
    
    // "What percentage of users clicked on the ads? " = "Какой процент пользователей кликнул по объявлениям?"
    cout << "What percentage of users clicked on the ads? ";
    cin >> ad.clickThroughRatePercentage;
    
    // "What was the average earnings per click? " = "Каков был средний заработок за клик?"
    cout << "What was the average earnings per click? ";
    cin >> ad.averageEarningsPerClick;
    
    cout << endl; // Пустая строка для красоты вывода
    printAdvertising(ad); // Вызываем функцию, передавая ей заполненную структуру
    return 0;
}