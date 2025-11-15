#include <iostream>
#include <locale>
#include <Windows.h>
#include <random>

using namespace std;
const int count_turtles = 3;
HANDLE threads[count_turtles];
DWORD threadIDs[count_turtles];
int track[50];
int finishTurtle = 99999;

bool TrackNotification(int thread_id, int position) {
    if (position >= 50) {
        position = 49;
    }

    track[position] = thread_id;
    cout << "Черепашка № " << track[position] + 1 << " на позиции: " << position + 1 << "\n";

    if (position == 49) {
        if (finishTurtle == 99999) {
            finishTurtle = thread_id;
            cout << "Черепашка № " << track[position] + 1 << " пришла к финишу первая" << "\n";
            return false;
        }
        return false;
    }
}

DWORD WINAPI RunTurtles(LPVOID thread_id) {
    srand((int)thread_id);

    int position = 0;
    bool stopes = true;
    while (stopes) {
        int step = 0 + rand() % 3;
        position += step;
        stopes = TrackNotification((int)thread_id, position);
        Sleep((1 + rand() % 3) * 1000);
    }
    CloseHandle(threads[(int)thread_id]);
    return 0;
}

int main()
{
    setlocale(LC_ALL, "RUS");
    for (int i = 0; i < count_turtles; ++i) {
        threads[i] = CreateThread(NULL, 0, RunTurtles, (void*)i, 0, &threadIDs[i]);

        cout << "Создан поток для черепашки № " << i + 1 << " с ID: " << threadIDs[i] << "\n";
    }

    WaitForMultipleObjects(count_turtles, threads, TRUE, INFINITE);

    return 0;
}

