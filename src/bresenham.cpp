#include <iostream>
#include <graphics.h>
#include <math.h>
#include <conio.h>

using namespace std;

void decision_parameterx(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int x = x1, y = y1;
    int p = 2 * dy - dx;

    putpixel(x, y, WHITE);
    while (x <= x2) {
        if (p < 0) {
            p = p + 2 * dy;
        } else {
            p = p + 2 * dy - 2 * dx;
            y++;
        }
        x++;
        putpixel(x, y,WHITE);
        delay(100);
    }
}
void decision_parametery(int x1, int x2,  int y1, int y2)
{
    int dx = x2 - x1;
    int dy = y2 - y1;
    int x = x1, y = y1;
    int p = 2 * dx - dy;

    putpixel(x, y, WHITE);
    while (y<= y2) {
        if (p < 0) {
              p = p + 2 * dx;
        } else {
            p = p + 2 * dx - 2 * dy;
            x++;
        }
        y++;
        putpixel(x, y,WHITE);
        delay(100);
    }

}
int main() {
    int gd = DETECT, gm;

    // Initialize graphics mode
    initgraph(&gd, &gm, (char*)"");
    int x1, y1, x2, y2;
    cout << "Enter the first point coordinates (x1, y1): ";
    cin >> x1 >> y1;
    cout << "Enter the second point coordinates (x2, y2): ";
    cin >> x2 >> y2;

    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    float slope = (float)dy / (float)dx;
    cout << "Slope: " << slope << endl;

    if (abs(slope) <= 1) {
        if(x1>x2)
        {
            swap(x1,x2);
            swap(y1,y2);
        }
        decision_parameterx(x1, y1, x2, y2);
    }
    else if(abs(slope)>1)
    {
        if(x1>x2)
        {
            swap(x1,x2);
            swap(y1,y2);
        }
        decision_parametery(x1,x2,y1,y2);
    }

    getch();
    getch();
    closegraph();
    return 0;
}