#include <Windows.h>
#include <stdio.h>
#include <iostream>

DWORD WINAPI ThreadFunction_1();
DWORD WINAPI ThreadFunction_2();

int main()
{
	CreateThread(NULL, 0,(LPTHREAD_START_ROUTINE)ThreadFunction_1, NULL, 0, 0);
	CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)ThreadFunction_2, NULL, 0, 0);
	while (1);
	return 0;
}

DWORD WINAPI ThreadFunction_1()
{
	char buffer[256];
	while (1)
	{
		std::cin >> buffer;
		fprintf(stdout, "String: %s", buffer);
		Sleep(1000);
	}

	ExitThread(0);
}

DWORD WINAPI ThreadFunction_2()
{
	while (1)
	{
		fprintf(stdout, "\nHello, pidor\n");
		Sleep(2000);
	}

	ExitThread(0);
}