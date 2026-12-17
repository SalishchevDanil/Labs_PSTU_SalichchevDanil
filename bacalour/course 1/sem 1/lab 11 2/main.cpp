
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

#define r long double

r eps = 1e-12L;

r func(r x){
    return sqrt(1 - 0.4L*x*x) - asin(x);
}

r func1(r x){
    return -0.4L*x / sqrt(1 - 0.4L*x*x) - 1 / sqrt(1 - x*x);
}

r func2(r x){
    return -0.4L / pow(1 - 0.4L*x*x, 1.5L)
           - x / pow(1 - x*x, 1.5L);
}

r func3(r x){
    return sin(sqrt(1 - 0.4L*x*x));
}

r func4(r x){
    return -0.4L*x * cos(sqrt(1 - 0.4L*x*x))
           / sqrt(1 - 0.4L*x*x);
}

int main(){
    setlocale(LC_ALL,".65001");

    //метод половинного деления
    cout << "Метод половинного деления: " << endl;
    {
        r a = 0, b = 1;
        r c = (a+b)/2;

        while(abs(a-b) > eps){
            if(func(a) * func(c) < 0){
                b = c;
                c = (a+b)/2;
            }
            else{
                a = c;
                c = (a+b)/2;
            }
            cout << fixed << setprecision(15) << a << endl;
        }
        cout << endl << fixed << setprecision(15) << a << endl;
    }

    //метод Ньютона
    cout << endl;
    {
        cout << "Метод Ньютона: " << endl;
        r a = 0, b = 0.9L, x0, x1;

        if(func(a) * func2(a) > 0) x0 = a;
        else if(func(b) * func2(b) > 0) x0 = b;
        else{
            cout << "метод ньютона не подходит для этой формулы";
            goto skip;
        }

        x1 = x0 - func(x0)/func1(x0);

        while(abs(x0-x1) > eps){
            x0 = x1;
            x1 = x0 - func(x0)/func1(x0);
            cout << fixed << setprecision(15) << x1 << endl;
        }
        cout << endl << fixed << setprecision(15) << x1 << endl;
    }

skip:
    //метод итераций
    cout << endl << "Метод итераций: " << endl;
    {
        r x0 = 0.5L, x1;
        x1 = func3(x0);

        while(abs(x1-x0) > eps){
            x0 = x1;
            x1 = func3(x0);
            cout << fixed << setprecision(15) << x1 << endl;
        }
        cout << endl << fixed << setprecision(15) << x1 << endl;
    }

    return 0;
}
