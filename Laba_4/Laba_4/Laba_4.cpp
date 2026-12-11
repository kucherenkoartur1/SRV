#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;

// --- НАСТРОЙКИ ДЛЯ 3 СЦЕНАРИЕВ (меняй эти две строчки для тестов) ---
// Сценарий 1 ("Кука уволили"):              gluttony = 10, efficiency_factor = 1
// Сценарий 2 ("Кук не получил зарплату"):   gluttony = 10, efficiency_factor = 10
// Сценарий 3 ("Кук уволился сам!"):         gluttony = 1,  efficiency_factor = 1

const int gluttony = 1;          // сколько съедает каждый толстяк за раз
const int efficiency_factor = 1;  // сколько повар кладет на КАЖДУЮ тарелку за раз

// Тарелки (изначально по 3000 наггетсов)
int dish1 = 3000;
int dish2 = 3000;
int dish3 = 3000;

// Сколько съел каждый толстяк
int eaten1 = 0;
int eaten2 = 0;
int eaten3 = 0;

// Статус толстяков (жив / лопнул)
bool alive1 = true;
bool alive2 = true;
bool alive3 = true;

// Флаги очереди: поел ли толстяк в этом раунде
bool ate1 = false;
bool ate2 = false;
bool ate3 = false;

bool stop_all = false; // Флаг остановки всей симуляции
mutex mtx;

// Функция толстяка
void fat_man(int id, int& dish, int& eaten, bool& alive, bool& ate) {
    while (true) {
        mtx.lock();
        if (stop_all || !alive) {
            mtx.unlock();
            break;
        }

        // Едим, только если еще не ели в этом раунде
        if (!ate) {
            // Если в тарелке не хватает наггетсов даже на один укус — повара увольняют
            if (dish < gluttony) {
                dish = 0;
                cout << "Кука уволили (закончилась еда в тарелке " << id << ")" << endl;
                stop_all = true;
                mtx.unlock();
                break;
            }

            dish -= gluttony;
            eaten += gluttony;
            ate = true; // Отмечаем, что этот толстяк поел

            // Если съел больше 10 000 — самоуничтожается
            if (eaten > 10000) {
                alive = false;
                cout << "Толстяк " << id << " лопнул! (съел " << eaten << ")" << endl;

                // Проверяем, не лопнули ли все трое
                if (!alive1 && !alive2 && !alive3) {
                    cout << "Кук не получил зарплату." << endl;
                    stop_all = true;
                }
            }
        }
        mtx.unlock();

        // Уступаем процессор другим потокам, чтобы дать поесть остальным и поработать повару
        this_thread::yield();
    }
}

// Функция повара Кука
void cook() {
    auto start_time = chrono::steady_clock::now();

    while (true) {
        mtx.lock();
        if (stop_all) {
            mtx.unlock();
            break;
        }

        // Проверяем, не прошло ли 5 секунд (5 дней)
        auto now = chrono::steady_clock::now();
        double seconds = chrono::duration<double>(now - start_time).count();
        if (seconds >= 5.0) {
            cout << "Кук уволился сам!" << endl;
            stop_all = true;
            mtx.unlock();
            break;
        }

        // Ждем, пока все ЖИВЫЕ толстяки сделают свой укус
        bool all_ate = (!alive1 || ate1) && (!alive2 || ate2) && (!alive3 || ate3);

        if (all_ate) {
            // Повар раскладывает еду на стол
            if (alive1) dish1 += efficiency_factor;
            if (alive2) dish2 += efficiency_factor;
            if (alive3) dish3 += efficiency_factor;

            // Сбрасываем флаги для следующего раунда
            ate1 = false;
            ate2 = false;
            ate3 = false;

            mtx.unlock();
            // Небольшая пауза, чтобы раунд длился ~1 мс (иначе за 5 сек пройдет миллион итераций)
            this_thread::sleep_for(chrono::milliseconds(1));
        }
        else {
            mtx.unlock();
            this_thread::yield();
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Старт! gluttony = " << gluttony << ", efficiency_factor = " << efficiency_factor << endl;

    thread t_cook(cook);
    thread t1(fat_man, 1, ref(dish1), ref(eaten1), ref(alive1), ref(ate1));
    thread t2(fat_man, 2, ref(dish2), ref(eaten2), ref(alive2), ref(ate2));
    thread t3(fat_man, 3, ref(dish3), ref(eaten3), ref(alive3), ref(ate3));

    t_cook.join();
    t1.join();
    t2.join();
    t3.join();

    cout << "\n--- Итоги ---" << endl;
    cout << "Тарелки: " << dish1 << " | " << dish2 << " | " << dish3 << endl;
    cout << "Съедено: " << eaten1 << " | " << eaten2 << " | " << eaten3 << endl;

    return 0;
}
