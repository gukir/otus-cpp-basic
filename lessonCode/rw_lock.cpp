// rw_lock.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <thread>
#include <shared_mutex>
#include <string>
#include <list>

class MsgComputer
{
public:

    void PrintMsgs()
    {
        std::shared_lock lock(m);
        if (messages.size() < 1) return;

        std::cout << "========COMPUTER DUMP==========\n";
        for (auto i = messages.begin(); i != messages.end(); ++i) {
            std::cout << *i << std::endl;
        }
        std::cout << "========END DUMP================\n";
    }

    void AddString(std::string str)
    {
        std::unique_lock lock(m);
        messages.push_back(str);
    }

    void RemoveLastString()
    {
        std::unique_lock lock(m);
        messages.pop_back();
    }

private:
    std::shared_mutex m;
    std::list<std::string> messages;
};


void PrintStringsInComputer(MsgComputer* msgc)
{
    while (1) {
        msgc->PrintMsgs();
        std::this_thread::sleep_for(std::chrono::milliseconds(1500));
    }
}



int main()
{
    MsgComputer* msgc = new MsgComputer();

    std::thread t(PrintStringsInComputer, msgc);
    t.detach();

    for (;;) {
        std::string input;
        std::getline(std::cin, input);

        if (input.empty() || input.size() == 0) continue;

        if (input.size() <= 3) {
            if (input == "del") {
                msgc->RemoveLastString();
            }
            else {
                msgc->AddString(input);
            }
            
        }
        else {
            std::string cmd(input.begin(), input.begin() + 3);

            if (cmd == "del") {
                msgc->RemoveLastString();
            }
            else if (cmd == "add") {
                std::string str(input.begin() + 3, input.end());
                msgc->AddString(str);
            }
            else {
                msgc->AddString(input);
            }
        }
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
