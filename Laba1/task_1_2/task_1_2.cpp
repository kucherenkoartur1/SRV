#include <iostream>
#include <time.h>
#include <clocale> 

// функция для вычисления факториала
long long calc_factorial(int n)
{
    long long result = 1;
    for (int i = 1; i <= n; i++)
    {
        result = result * i;
    }
    return result;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    const int COUNT = 10'000'000;
    const int N = 10;

    clock_t start = clock(); 

    long long last_result = 0;
    for (int i = 0; i < COUNT; i++)
    {
        last_result = calc_factorial(N);
    }

    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;


    std::cout << "10! = " << last_result << std::endl;
    std::cout << "Считали " << COUNT << " раз" << std::endl;
    std::cout << "Время: " << seconds << " секунд" << std::endl;

    system("pause");
    return 0;
}