#include <iostream>
#include <conio.h>
#include <graphics.h>
#include <math.h>

using namespace std;

// Function to compute region codes for endpoints
int computeRegionCode(int x, int y, int xwmin, int ywmin, int xwmax, int ywmax) {
    int code = 0;
    if (x < xwmin) code |= 1; // Left
    if (x > xwmax) code |= 2; // Right
    if (y < ywmin) code |= 4; // Bottom
    if (y > ywmax) code |= 8; // Top
    return code;
}

// Function to draw a line using the DDA algorithm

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

// Cohen-Sutherland Line Clipping Algorithm
void line_clipping(int x1, int y1, int x2, int y2, int xwmin, int ywmin, int xwmax, int ywmax) {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    int code1 = computeRegionCode(x1, y1, xwmin, ywmin, xwmax, ywmax);
    int code2 = computeRegionCode(x2, y2, xwmin, ywmin, xwmax, ywmax);
    bool accept = false;

    while (true) {
        if ((code1 == 0) && (code2 == 0)) {
            // Both points are inside the window
            accept = true;
            break;
        } else if (code1 & code2) {
            // Both points are outside the window and in the same region
            break;
        } else {
            // Line needs clipping
            int codeOut;
            float x, y;

            // Choose one point outside the clipping region
            if (code1 != 0) codeOut = code1;
            else codeOut = code2;

            // Find intersection point
            if (codeOut & 8) { // Top
                x = x1 + (x2 - x1) * (ywmax - y1) / (y2 - y1);
                y = ywmax;
            } else if (codeOut & 4) { // Bottom
                x = x1 + (x2 - x1) * (ywmin - y1) / (y2 - y1);
                y = ywmin;
            } else if (codeOut & 2) { // Right
                y = y1 + (y2 - y1) * (xwmax - x1) / (x2 - x1);
                x = xwmax;
            } else if (codeOut & 1) { // Left
                y = y1 + (y2 - y1) * (xwmin - x1) / (x2 - x1);
                x = xwmin;
            }

            // Replace the outside point with the intersection point
            if (codeOut == code1) {
                x1 = round(x);
                y1 = round(y);
                code1 = computeRegionCode(x1, y1, xwmin, ywmin, xwmax, ywmax);
            } else {
                x2 = round(x);
                y2 = round(y);
                code2 = computeRegionCode(x2, y2, xwmin, ywmin, xwmax, ywmax);
            }
        }
    }

    if (accept) {
        setcolor(RED);
        drawLineDDA(x1, y1, x2, y2); // Clipped line
    } else {
        cout << "The line is outside the clipping window and will not be drawn.\n";
    }

    // Draw the clipping window
    setcolor(GREEN);
    rectangle(xwmin, ywmin, xwmax, ywmax);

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

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    // Draw the original line
    setcolor(WHITE);
    drawLineDDA(x1, y1, x2, y2);

    // Perform line clipping
    line_clipping(x1, y1, x2, y2, xwmin, ywmin, xwmax, ywmax);

    return 0;
}
