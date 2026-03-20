#include <iostream>
#include <graphics.h>
#include <cmath>
#include <conio.h>

using namespace std;

void circle_draw(int r, int xc, int yc) {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, nullptr);

    int xpix = 0, ypix = r;
 
    int decision_parameter = 1 - r;

    while (xpix <= ypix) {
        putpixel(xpix + xc, ypix + yc, WHITE);
        putpixel(-xpix + xc, ypix + yc, WHITE);
        putpixel(xpix + xc, -ypix + yc, WHITE);
        putpixel(-xpix + xc, -ypix + yc, WHITE);
        putpixel(ypix + xc, xpix + yc, WHITE);
        putpixel(-ypix + xc, xpix + yc, WHITE);
        putpixel(ypix + xc, -xpix + yc, WHITE);
        putpixel(-ypix + xc, -xpix + yc, WHITE);
        delay(50); 
        
        if (decision_parameter < 0) {
            decision_parameter += 2 * xpix + 3;
        } else {
            decision_parameter += 2 * (xpix - ypix) + 5;
            ypix--;
        }
        xpix++;
    }

    getch();
    closegraph();
}

int main() {
    int r, xc, yc;
    cout << "Enter radius of the circle: ";
    cin >> r;
    cout << "Enter center of the circle (xc, yc): ";
    cin >> xc >> yc;

    circle_draw(r, xc, yc);
    return 0;
}
