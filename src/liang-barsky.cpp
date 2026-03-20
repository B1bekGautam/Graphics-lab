    #include <iostream>
    #include <graphics.h>
    #include <cmath>
    #include <conio.h>

    using namespace std;

    void drawLineDDA(int x1, int y1, int x2, int y2) {
        int dx = x2 - x1;
        int dy = y2 - y1;
        int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
        float xIncrement = dx / (float)steps;
        float yIncrement = dy / (float)steps;
        float x = x1;
        float y = y1;
        putpixel(round(x), round(y), WHITE);
        for (int i = 0; i < steps; i++) {
            x += xIncrement;
            y += yIncrement;
            putpixel(round(x), round(y), WHITE);
        }
    }

    int main() {
        int x1, y1, x2, y2, xwmin, xwmax, ywmin, ywmax;
        cout << "Enter line coordinates (x1, y1): ";
        cin >> x1 >> y1;
        cout << "Enter line coordinates (x2, y2): ";
        cin >> x2 >> y2;
        cout << "Enter window min (xwmin, ywmin): ";
        cin >> xwmin >> ywmin;
        cout << "Enter window max (xwmax, ywmax): ";
        cin >> xwmax >> ywmax;

        int p[4] = {-(x2 - x1), (x2 - x1), -(y2 - y1), (y2 - y1)};
        int q[4] = {x1 - xwmin, xwmax - x1, y1 - ywmin, ywmax - y1};
        float u1 = 0.0, u2 = 1.0;

        for (int i = 0; i < 4; i++) {
            if (p[i] == 0) {
                if (q[i] < 0) {
                    cout << "Line is outside the window." << endl;
                    return 0;
                }
            } else {
                float r = (float)q[i] / p[i];
                if (p[i] < 0) {
                    u1 = max(u1, r); // Entering point
                } else {
                    u2 = min(u2, r); // Leaving point
                }
            }
        }

        if (u1 > u2) {
            cout << "Line is outside the window." << endl;
            return 0;
        }

        int clippedX1 = x1 + u1 * (x2 - x1);
        int clippedY1 = y1 + u1 * (y2 - y1);
        int clippedX2 = x1 + u2 * (x2 - x1);
        int clippedY2 = y1 + u2 * (y2 - y1);

        cout << "Clipped Line Coordinates: (" << clippedX1 << ", " << clippedY1 
            << ") to (" << clippedX2 << ", " << clippedY2 << ")" << endl;

        int gd = DETECT, gm;
        initgraph(&gd, &gm, (char*)"");
        rectangle(xwmin, ywmin, xwmax, ywmax); // Draw clipping window
        drawLineDDA(clippedX1, clippedY1, clippedX2, clippedY2);
        getch();
        closegraph();

        return 0;
    }
