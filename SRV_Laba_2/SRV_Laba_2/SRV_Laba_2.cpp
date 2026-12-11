#include <iostream>
#include <thread>
#include <mutex>
#include <string>
#include <chrono>

std::mutex m;

void Func(std::string name)
{
    long double i = 0;
    auto start = std::chrono::high_resolution_clock::now();

    while (true)
    {
        i = i + 0.000000001;
        auto now = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = now - start;
        if (elapsed.count() >= 1.0) break;
    }


    std::cout << name << ": " << i << std::endl;

}

int main()
{
    setlocale(LC_ALL, "Russian");
    std::cout << "Запуск потоков..." << std::endl;

    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    std::thread thread3(Func, "t3");

    thread1.join();
    thread2.join();
    thread3.join();

    std::cout << "Готово." << std::endl;
    system("pause");
    return 0;
}