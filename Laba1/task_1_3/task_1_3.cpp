#include <iostream>
#include <thread>
#include <mutex> 
#include <string>
#include <time.h>
#include <clocale>

std::mutex print_mutex;

// функция, которая считает 10! миллион раз (чтобы время было заметным)
void Func(std::string name, int count)
{
    long long result = 1;
    for (int i = 0; i < count; i++)
    {
        result = 1;
        for (int j = 1; j <= 10; j++)
        {
            result = result * j;
        }
    } // <--- ВОТ ЭТА СКОБКА БЫЛА ПОТЕРЯНА! Она закрывает цикл for (int i...)

    // Выводим результат в консоль через мьютекс
    std::lock_guard<std::mutex> lock(print_mutex);
    std::cout << "Поток " << name << " закончил, 10! = " << result << std::endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    const int COUNT = 10'000'000;

    std::cout << "=== Два потока ===" << std::endl;

    clock_t start = clock();

    std::thread thread1(Func, "t1", COUNT);
    std::thread thread2(Func, "t2", COUNT);

    thread1.join();
    thread2.join();

    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;

    std::cout << "Время (2 потока): " << seconds << " сек" << std::endl;

    std::cout << "\n=== Последовательно, 2 раза ===" << std::endl;

    clock_t start2 = clock();

    Func("t1", COUNT);
    Func("t2", COUNT);

    clock_t end2 = clock();
    double seconds2 = (double)(end2 - start2) / CLOCKS_PER_SEC;

    std::cout << "Время (последовательно): " << seconds2 << " сек" << std::endl;

    system("pause");
    return 0;
}