// condition_variable_wait.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <condition_variable>
#include <thread>
#include <mutex>
#include <string>
#include <shared_mutex>

std::condition_variable_any cv;
std::condition_variable cv2;

std::shared_mutex m;
bool do_job = false;

std::atomic_bool finish = false;

int id = INT_MIN;
void Wait()
{
    for (;;)
    {
        //std::unique_lock<std::mutex>
        std::shared_lock<std::shared_mutex> l(m);
        cv.wait(l, [] {return do_job; });
        

        while (!finish)
        {
            std::cout << std::this_thread::get_id() << ":HELLO WORLD!" << id++ << std::endl;
        }

        cv.notify_one();

        
    }

     
    
}

void CreateThreads(int n)
{
    for (int i = 0; i < n; ++i) {
        std::thread t(Wait);
        t.detach();
    }


}


void Example()
{
    //std::unique_lock<std::mutex> l(m);



    std::shared_lock<std::shared_mutex> l(m); 
    //...
    l.unlock();


}

int main()
{
    
    
    std::unique_lock<std::shared_mutex> l(m);
    CreateThreads(4);
    l.unlock();
    for (;;) {
        
        std::string input;
        std::getline(std::cin, input);

        if (input == "start") {
            finish = false;
                    
            do_job = true;
            
            cv.notify_all();
            
        }
        else if (input == "stop") {
            finish = true;
            std::unique_lock<std::shared_mutex> l(m);
            cv.wait(l, [] {return do_job; });
            do_job = false;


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
