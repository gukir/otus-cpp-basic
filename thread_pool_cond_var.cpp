// thread_pool_cond_var.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <condition_variable>
#include <mutex>
#include <deque>
#include <chrono>
#include <thread>
#include <map>
#include <functional>



class ThreadPool
{
public:
    ThreadPool(size_t thread_count = 1) : m_thread_count(thread_count)
    {
        
        ArmThreads();
    }

    void AddTask(std::function<unsigned long long()> fn)
    {

        if (threads_waiting == 0) {
            std::cout << "Thread Pool is empty! Arming Threads\n";
            ArmThreads();
        }
            

        {
            std::unique_lock<std::mutex> l(tasks_mutex);
            tasks.push_back(fn);
        }
              

        start = true;
        cv.notify_one();

        
    }


    void Start()
    {
        std::thread t(&ThreadPool::AttachThread, this);
        t.detach();

        AttachThread();
    }

private:

    void ArmThreads()
    {
        std::unique_lock<std::mutex> l(cv_mutex);
        
        for (int i = 0; i < m_thread_count; ++i) {
            std::thread t(&ThreadPool::AttachThread, this);
            t.detach();
        }

        while (threads_waiting < m_thread_count) {}
    }

    void AttachThread()
    {
        threads_count_mutex.lock();
        threads_waiting++;
        threads_count_mutex.unlock();

        std::unique_lock<std::mutex> l(cv_mutex);

        cv.wait(l, [this] {return start; });

        threads_count_mutex.lock();
        threads_waiting--;
        threads_count_mutex.unlock();

        if (tasks.size() > 0) {
               Execute();
        }


            
        
    }

    void Execute()
    {

        tasks_mutex.lock();

        if (tasks.empty()) {
            tasks_mutex.unlock();
            return;
        }

        std::function<unsigned long long()> fn = tasks.front();

        tasks.pop_front();

        tasks_mutex.unlock();

        std::cout << "=====THREAD REPORT=========\n";
        std::cout << "Thread id:" << std::this_thread::get_id() << std::endl;

        auto t0 = std::chrono::high_resolution_clock::now();
        unsigned long long result = fn();
        auto t1 = std::chrono::high_resolution_clock::now();
        
        auto ms_int = duration_cast<std::chrono::milliseconds>(t1 - t0);
        std::cout << "ET:" << ms_int << std::endl;
        std::cout << "RESULT:" << result << std::endl;
        std::cout << "=====END THREAD REPORT========\n";
        
    }

    std::atomic_int threads_waiting = 0;
    std::condition_variable cv;
    std::mutex threads_count_mutex;
    std::mutex cv_mutex;
    std::mutex tasks_mutex;
    std::deque<std::function<unsigned long long()>> tasks;
    size_t m_thread_count;
    bool start = false;
    
    
};

unsigned long long BigSum()
{
    unsigned long long result = 0;
    for (unsigned long long i = 0; i < 150000; ++i) {
        result += i;
    }

    return result;
}

int main()
{
    ThreadPool t_pool(5);
    for (;;) {
        std::string input;
        std::getline(std::cin, input);

        t_pool.AddTask(BigSum);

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
