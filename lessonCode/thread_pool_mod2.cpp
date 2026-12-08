
#include <chrono>
#include <iostream>
#include <thread>
#include <mutex>
#include <deque>
#include <functional>
#include <string>

using namespace std::chrono_literals;

class ThreadPool
{
public:
    ThreadPool(size_t thread_count = 1) : m_thread_count(thread_count)
    {
        for (int i = 0; i < thread_count; ++i) {
            std::thread t(&ThreadPool::AttachThread, this);
            t.detach();
        }
    }
    void AddTask(std::function<void()> fn)
    {
        std::lock_guard<std::mutex> l(tasks_mutex);
        tasks.push_back(fn);
    }


    void Start()
    {
        std::thread t(&ThreadPool::AttachThread, this);
        t.detach();

        AttachThread();
    }

private:

    void AttachThread()
    {
        for (;;) {
            tasks_mutex.lock();

            if (tasks.size() > 0) {
                tasks_mutex.unlock();
                Execute();
            }
            else {
                tasks_mutex.unlock();
            }
        }
    }

    void Execute()
    {        

        tasks_mutex.lock();
        
        if (tasks.empty()) {
            tasks_mutex.unlock();
            return;
        }

        std::function<void()> fn = tasks.front();

        tasks.pop_front();

        tasks_mutex.unlock();

        std::cout << "=====THREAD REPORT=========\n";
        std::cout << "Thread id:" << std::this_thread::get_id() << std::endl;

        auto t0 = std::chrono::high_resolution_clock::now();
        fn();
        auto t1 = std::chrono::high_resolution_clock::now();

        auto ms_int = duration_cast<std::chrono::milliseconds>(t1 - t0);
        std::cout << "ET:" << ms_int << std::endl;
        std::cout << "=====END THREAD REPORT========\n";

    }


    std::mutex tasks_mutex;
    std::deque<std::function<void()>> tasks;
    size_t m_thread_count;
};

void PrintHelloWorld()
{
    std::cout << "HELLO WORLD\n";
}

void RangeProduct()
{
    size_t acc = 1;
    for (size_t i = 1; i < 1000; ++i) {
        acc *= i;
    }

    std::cout << acc << std::endl;
}

int main()
{
    ThreadPool tp(2);

    for (;;) {
        std::string input;
        std::getline(std::cin, input);

        if (input == "1") {
            tp.AddTask(RangeProduct);
        }
        else if (input == "2") {
            tp.AddTask(PrintHelloWorld);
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
