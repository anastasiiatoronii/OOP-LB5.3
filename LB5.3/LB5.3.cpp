#include <iostream>
#include <Windows.h>

using namespace std;

class A
{
protected:
    int x;
public:
    A(int x = 0)
    {
        this->x = x;
    }
};

class B : public A
{
    int y;
public:
    B(int x = 0, int y = 0) : A(x)
    {
        this->y = y;
    }

    // Конструктор, який намагається ініціалізувати об'єкт B об'єктом A.
    // Саме тут генерується виняткова ситуація.
    B(A a)
    {
        throw a;
    }
};

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Створюємо об'єкт базового класу
    A objA(10);

    // Створюємо об'єкт похідного класу
    B objB(2, 3);

    try
    {
        cout << "Спроба ініціалізації об'єкта класу В об'єктом класу А..." << endl;

        // Викликається конструктор B(A a), який одразу кидає виняток
        objB = B(objA);

        cout << "Цей рядок ніколи не виконається" << endl;
    }
    catch (B)
    {
        cout << "Перехоплено виняток: тип B" << endl;
    }
    catch (A)
    {
        // Оскільки ми зробили throw a;, спрацює саме цей блок
        cout << "Перехоплено виняток типу A: Неможливо ініціалізувати похідний клас базовим!" << endl;
    }
    catch (...)
    {
        cout << "Перехоплено невідомий виняток" << endl;
    }

    return 0;
}