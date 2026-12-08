// monitor_object.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <thread>
#include <mutex>

struct A {};

class ThreadSafePrinter // MonitorObject
{
public:

    ThreadSafePrinter(std::thread::id mtid) : main_thread_id(mtid)
    {

    }

    void Print(std::string msg)
    {
        m.lock();
        PrintPrivate(msg);
        m.unlock();
    }
private:

    void PrintPrivate(std::string& str)
    {
        if (std::this_thread::get_id() == main_thread_id) {
            std::cout << "MAIN THREAD CAPTURED!\n";
            return;
        }

        std::cout << "==================\n";
        std::cout << str << " " << num++ << std::endl;
        std::cout << "THREAD ID:" << std::this_thread::get_id() << std::endl;
        std::cout << "=======END=========\n";
    }
    std::thread::id main_thread_id;
    std::mutex m;
    int num = 0;
    A* a = nullptr;
};

void CreateThreadsTest(ThreadSafePrinter* tsp,std::string msg)
{
    for (int i = 0; i < 15; ++i) {
        std::thread t(&ThreadSafePrinter::Print, tsp, msg);
        t.detach();
    }
}

int main()
{
    ThreadSafePrinter* tsp = new ThreadSafePrinter(std::this_thread::get_id());

    for (int i = 0; i < 10; ++i) {
        std::thread t(CreateThreadsTest, tsp, "HELLO FROM THREAD");
        t.detach();
    }

    tsp->Print("SOME UNUSED STRING");

    std::this_thread::sleep_for(std::chrono::milliseconds(2000));


    

    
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
