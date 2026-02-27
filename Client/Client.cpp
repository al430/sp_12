// Client.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <conio.h>
#include <Windows.h>

int main()
{
	while (true) {

		HANDLE hMutex;

		hMutex = OpenMutex(SYNCHRONIZE, FALSE, L"printer");
		if (hMutex == NULL) {
			std::cout << "ON" << std::endl;
			_getch();
		}
		else {
			std::cout << "Choose a priority" << std::endl;

			switch (_getch()) {
			case '1': {
				SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);
				std::cout << "H" << std::endl;
			}
			break;

			case '2': {
				SetPriorityClass(GetCurrentProcess(), NORMAL_PRIORITY_CLASS);
				std::cout << "N" << std::endl;
			}
			break;

			case '3': {
				SetPriorityClass(GetCurrentProcess(), IDLE_PRIORITY_CLASS);
				std::cout << "I" << std::endl;
			}
			break;
			
			default: {

				if (WaitForSingleObject(hMutex, 0) == WAIT_TIMEOUT) {
					std::cout << "ERROR" << std::endl;
				}
				else {
					std::cout << "PRINT BEG" << std::endl;
					Sleep(1000);
					ReleaseMutex(hMutex);
					Sleep(1000);

					WaitForSingleObject(hMutex, INFINITE);

					std::cout << "PRINT END" << std::endl;
					ReleaseMutex(hMutex);
				}
			}
			}
			CloseHandle(hMutex);
			Sleep(1000);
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
