#include <iostream>
#include <graphics.h>
#include <conio.h>
#include <cmath>

using namespace std;

// Liang-Barsky Algorithm for Line Clipping
void liangBarskyClipping(int x1, int y1, int x2, int y2, int xwmin, int ywmin, int xwmax, int ywmax) {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    float dx = x2 - x1;
    float dy = y2 - y1;
    float p[] = {-dx, dx, -dy, dy};
    float q[] = {x1 - xwmin, xwmax - x1, y1 - ywmin, ywmax - y1};

    float t0 = 0.0, t1 = 1.0;

    for (int i = 0; i < 4; i++) {
        if (p[i] == 0) {
            // Line is parallel to the clipping edge
            if (q[i] < 0) {
                // Line is outside the window
                cout << "The line is outside the clipping window and will not be drawn.\n";
                closegraph();
                return;
            }
        } else {
            float t = q[i] / p[i];
            if (p[i] < 0) {
                // Potential entry point
                t0 = max(t0, t);
            } else {
                // Potential exit point
                t1 = min(t1, t);
            }
        }
    }

    if (t0 > t1) {
        cout << "The line is outside the clipping window and will not be drawn.\n";
        closegraph();
        return;
    }

    // Calculate clipped line endpoints
    int clipped_x1 = round(x1 + t0 * dx);
    int clipped_y1 = round(y1 + t0 * dy);
    int clipped_x2 = round(x1 + t1 * dx);
    int clipped_y2 = round(y1 + t1 * dy);

    // Draw the clipping window
    setcolor(GREEN);
    rectangle(xwmin, ywmin, xwmax, ywmax);

    // Draw the original line
    setcolor(WHITE);
    line(x1, y1, x2, y2);

    // Draw the clipped line
    setcolor(RED);
    line(clipped_x1, clipped_y1, clipped_x2, clipped_y2);

    cout << "Clipped Line: (" << clipped_x1 << ", " << clipped_y1 << ") to (" << clipped_x2 << ", " << clipped_y2 << ")\n";

    getch();
    closegraph();
}

int main() {
    int x1, y1, x2, y2, xwmin, ywmin, xwmax, ywmax;

    cout << "Enter coordinates of the line (x1, y1): ";
    cin >> x1 >> y1;
    cout << "Enter coordinates of the line (x2, y2): ";
    cin >> x2 >> y2;
    cout << "Enter min values of the window (xwmin, ywmin): ";
    cin >> xwmin >> ywmin;
    cout << "Enter max values of the window (xwmax, ywmax): ";
    cin >> xwmax >> ywmax;

    liangBarskyClipping(x1, y1, x2, y2, xwmin, ywmin, xwmax, ywmax);

    return 0;
}
