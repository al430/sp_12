// sp_pr_12.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
#include <random>

int main() {
    HANDLE hMutex = CreateMutexW(NULL, FALSE, L"printer");
    if (!hMutex) {
        return GetLastError();
    }

    std::cout << "ON";

    const int MAX_IDLE = 600;
    int time = 0;

    while (time < MAX_IDLE) {
        if (WaitForSingleObject(hMutex, 1000) == WAIT_OBJECT_0) {
            time = 0;

            std::random_device rd;
            std::mt19937 gen(rd());
            int sleep_time = std::uniform_int_distribution<>{ 5000, 15000 }(gen);

            UINT64 start = GetTickCount64();
            Sleep(sleep_time);
            UINT64 elapsed = GetTickCount64() - start;

            if (elapsed > 10000) {
                std::cout << "ERROR" << std::endl;
            }
            else {
                std::cout << "OK" << std::endl;
            }


            ReleaseMutex(hMutex);
        }
        else {
            time++;
        }

        std::cout << time << std::endl;
    }

    CloseHandle(hMutex);
    return 0;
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
