#include <iostream>
#include <vector>
#include <windows.h>
#include <ctime>

using namespace std;

// Field size
const int fieldW = 50;
const int fieldH = 25;

// Objects
struct Ship
{
    int x;
    int y;
};

struct Rock
{
    int x;
    int y;
    int dx;
    int dy;
};

struct Shot
{
    int x;
    int y;
};

bool running = true;
bool lost = false;

int points = 0;

Ship ship;
vector<Rock> rocks;
vector<Shot> shots;

// Start state
void Init()
{
    srand((unsigned)time(nullptr));

    ship.x = fieldW / 2;
    ship.y = fieldH - 2;

    rocks.clear();
    shots.clear();
    points = 0;

    for (int i = 0; i < 4; i++)
    {
        Rock r;
        r.x = rand() % fieldW;
        r.y = rand() % 5;
        r.dx = (rand() % 2 == 0) ? -1 : 1;
        r.dy = 1;
        rocks.push_back(r);
    }
}

// Controls
void HandleInput()
{
    if (lost)
    {
        if (GetAsyncKeyState('R') & 0x8000) { Init(); lost = false; }
        if (GetAsyncKeyState('Q') & 0x8000) running = false;
        return;
    }

    if ((GetAsyncKeyState('A') & 0x8000) && ship.x > 1)
        ship.x--;

    if ((GetAsyncKeyState('D') & 0x8000) && ship.x < fieldW - 3)
        ship.x++;

    if (GetAsyncKeyState(VK_SPACE) & 0x8000)
    {
        if (shots.size() < 3)
            shots.push_back({ ship.x + 1, ship.y - 1 });
    }

    if (GetAsyncKeyState('Q') & 0x8000)
        running = false;
}

// Game rules
void Logic()
{
    if (lost) return;

    // Move rocks
    for (auto& r : rocks)
    {
        r.x += r.dx;
        r.y += r.dy;

        if (r.x <= 0 || r.x >= fieldW - 1)
            r.dx *= -1;

        if (r.y >= fieldH)
        {
            r.y = 0;
            r.x = rand() % fieldW;
            points++;
        }

        if (r.y == ship.y && (r.x == ship.x || r.x == ship.x + 1))
            lost = true;
    }

    // Move shots
    for (int i = 0; i < shots.size(); i++)
    {
        shots[i].y -= 2;

        if (shots[i].y < 0)
        {
            shots.erase(shots.begin() + i);
            i--;
        }
    }

    // Check collisions
    for (int i = 0; i < shots.size(); i++)
    {
        for (int j = 0; j < rocks.size(); j++)
        {
            if (shots[i].x == rocks[j].x && shots[i].y == rocks[j].y)
            {
                shots.erase(shots.begin() + i);
                i--;
                rocks[j].x = rand() % fieldW;
                rocks[j].y = 0;
                points += 5;
                break;
            }
        }
    }
}

// Rendering
void Render()
{
    system("cls");

    if (lost)
    {
        cout << "YOU LOST\n";
        cout << "Score: " << points << "\n";
        cout << "R - restart | Q - quit\n";
        return;
    }

    for (int y = 0; y < fieldH; y++)
    {
        for (int x = 0; x < fieldW; x++)
        {
            bool drawn = false;

            if (y == ship.y && (x == ship.x || x == ship.x + 1))
            {
                cout << (x == ship.x ? '<' : '>');
                drawn = true;
            }

            for (auto& r : rocks)
                if (r.x == x && r.y == y)
                {
                    cout << "*"; drawn = true;
                }

            for (auto& s : shots)
                if (s.x == x && s.y == y)
                {
                    cout << "!"; drawn = true;
                }

            if (!drawn) cout << " ";
        }
        cout << "\n";
    }

    cout << "Score: " << points << " | A/D move | SPACE shoot\n";
}

int main()
{
    Init();

    while (running)
    {
        HandleInput();
        Logic();
        Render();
        Sleep(60);
    }

    return 0;
}