#include <iostream>
#include <thread>
#include <mutex>
#include <string>

// Глобальные переменные по условию
int coins = 101;
int Bob_coins = 0;
int Tom_coins = 0;

std::mutex mtx; // Наш классический мьютекс

void coin_sharing(std::string name, int& thief_coins, int& companion_coins) {
    while (true) {
        mtx.lock(); // Закрываем доступ к мешку для второго вора

        // Если монет больше нет, выходим из цикла
        if (coins <= 0) {
            mtx.unlock();
            break;
        }

        // Если осталась 1 монета, и у воров сейчас поровну - отдаем её покойнику!
        if (coins == 1 && thief_coins == companion_coins) {
            mtx.unlock();
            break;
        }

        // Берем монету, только если у нас сейчас монет не больше, чем у напарника (соблюдаем очередь)
        if (thief_coins <= companion_coins) {
            coins--;
            thief_coins++;
            std::cout << name << " :" << thief_coins << " " << companion_coins << " (осталось: " << coins << ")" << std::endl;
        }

        mtx.unlock(); // Открываем доступ для второго вора
    }
}

int main() {
    setlocale(LC_ALL, "Russian"); // Чтобы русский текст в консоли не ломался

    int initial_coins = coins; // Запоминаем сколько было всего для проверки в конце

    // Запускаем два потока (двух воров)
    std::thread bob_thread(coin_sharing, "Bob", std::ref(Bob_coins), std::ref(Tom_coins));
    std::thread tom_thread(coin_sharing, "Tom", std::ref(Tom_coins), std::ref(Bob_coins));

    // Ждем, пока оба закончат делить
    bob_thread.join();
    tom_thread.join();

    // Выводим итоги
    std::cout << "\n--- Итог дележки ---" << std::endl;
    std::cout << "У Боба: " << Bob_coins << std::endl;
    std::cout << "У Тома: " << Tom_coins << std::endl;
    std::cout << "Досталось покойнику: " << coins << std::endl;
    std::cout << "Общая сумма монет: " << (Bob_coins + Tom_coins + coins) << " (было " << initial_coins << ")" << std::endl;

    return 0;
}
