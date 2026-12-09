// cond_var_examples.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <condition_variable>
#include <thread>
#include <mutex>
#include <string>
#include <shared_mutex>
#include <variant>
#include <chrono>


class CVExamples
{
public:
    void CreateThreads(int n) {
              

        for (int i = 0; i < n; i++) {
            std::thread t(&CVExamples::ThreadWait,this);
            t.detach();
        }
    }

    virtual void ThreadWait() = 0;

    virtual void ExecuteExample() = 0;

    virtual std::variant<
        std::unique_lock<std::mutex>,
        std::shared_lock<std::shared_mutex>>
        AcquireLock() = 0;

    virtual void ReleaseLockAndExec(std::variant<
        std::unique_lock<std::mutex>,
        std::shared_lock<std::shared_mutex>>& guard) = 0;

    virtual ~CVExamples() = default;

};

class BasicExample : public CVExamples
{
    std::variant<
        std::unique_lock<std::mutex>,
        std::shared_lock<std::shared_mutex>> 

        AcquireLock() override {
            
        std::unique_lock<std::mutex> l(m);

        return l;

    }
    void ThreadWait() override {
        std::cout << "Thread is waiting\n";
        std::unique_lock<std::mutex> l(m);

        cv.wait(l, [this] {return ready; }); // Используем this в лямбде для захвата переменных членов класса

        ExecuteExample();

    }

    void ExecuteExample() override  {
        std::cout << "BASIC CV EXAMPLE!\n";
    }

    void ReleaseLockAndExec(std::variant<
        std::unique_lock<std::mutex>,
        std::shared_lock<std::shared_mutex>>& guard) override {


        //auto& a = std::get<0>(guard);
        auto& a = std::get<std::unique_lock<std::mutex>>(guard);

        ready = true;
        a.unlock();
        cv.notify_one();
    }

private:
    std::condition_variable cv;
    bool ready = false;
    std::mutex m;

};

class WaitForExample : public CVExamples
{
public:
    std::variant<
        std::unique_lock<std::mutex>,
        std::shared_lock<std::shared_mutex>>

        AcquireLock() override {

        std::unique_lock<std::mutex> l(m);
        condition = false;
        
        return l;

    }
    void ThreadWait() override {
        std::cout << "Thread is waiting\n";
        std::unique_lock<std::mutex> l(m);

        bool wait_result = 
            cv.wait_for(l,std::chrono::seconds(10), [this] {return this->condition == true; }); 

        if (wait_result == false) {
            std::cout << "STOPED WAITING! TIME EXPIRED!\n";
            return;
        }

        ExecuteExample();

    }

    void ExecuteExample() override {
        std::cout << "WAIT FOR CV EXAMPLE!\n";
    }

    void ReleaseLockAndExec(std::variant<
        std::unique_lock<std::mutex>,
        std::shared_lock<std::shared_mutex>>&guard) override {

        
        // Если вовремя не разблокировать mutex - даже таймаут не сработает
        auto& a = std::get<std::unique_lock<std::mutex>>(guard);
         
        a.unlock();
        condition = true;
        cv.notify_one();

        
        
    }
private:
    std::condition_variable cv;
    std::mutex m;
    bool ready = false;
    bool condition = false;
};


// Тоже, что и WaitFor, но ждём временной метки в будущем
class WaitUntillExample : public CVExamples
{
public:
    std::variant<
        std::unique_lock<std::mutex>,
        std::shared_lock<std::shared_mutex>>

        AcquireLock() override {

        std::unique_lock<std::mutex> l(m);
        condition = false;

        return l;

    }
    void ThreadWait() override {
        std::cout << "Thread is waiting\n";
        std::unique_lock<std::mutex> l(m);

        auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(19);

        bool wait_result = 
            cv.wait_until(l, deadline, [this] {return this->condition == true; });

        if (wait_result == false) {
            std::cout << "STOPED WAITING! TIME EXPIRED!\n";
            return;
        }

        ExecuteExample();

    }

    void ExecuteExample() override {
        std::cout << "WAIT FOR CV EXAMPLE!\n";
    }

    void ReleaseLockAndExec(std::variant<
        std::unique_lock<std::mutex>,
        std::shared_lock<std::shared_mutex>>&guard) override {

        //condition = true;
        // Если вовремя не разблокировать mutex - даже таймаут не сработает
        auto& a = std::get<std::unique_lock<std::mutex>>(guard);

        a.unlock();


    }
private:
    std::condition_variable cv;
    std::mutex m;
    bool ready = false;
    bool condition = false;
};



int main()
{
    std::unique_ptr<CVExamples> example;

    example.reset(new WaitForExample());

    for (;;) {

        auto lock = example->AcquireLock();

        example->CreateThreads(1);
        

        std::string input;
        std::getline(std::cin, input);
        example->ReleaseLockAndExec(lock);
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
