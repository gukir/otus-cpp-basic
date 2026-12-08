// MapThread.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <map>
#include <string>
#include <thread>


std::map<int, int> m = { {2,3},{3,4},{5,6} };

int value = 10;
int key = 101;

void ReadMap()
{
    while (1) {
        for (auto i = m.begin(); i != m.end(); ++i) {
            std::cout << i->first << " " << i->second << std::endl;
        }
    }
    
}

void AddNewKeyValue()
{
    m[key] = value;
    key++;
    value++;
}

void EraseTest()
{
    m.erase(m.begin());
    AddNewKeyValue();

    
}

void ChangeTest()
{
    for (auto i = m.begin(); i != m.end(); ++i) {
        
        i->second = value;
        value++;
    }
}


int main()
{

    std::thread t(ReadMap);
    std::thread t2(ReadMap);

    t.detach();
    t2.detach();

    for (;;) {
        /*std::string input;
        std::getline(std::cin, input);*/
        //ChangeTest();
        //EraseTest();
        AddNewKeyValue();

            
        

    }

    
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
