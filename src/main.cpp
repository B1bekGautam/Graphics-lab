#include <graphics.h>

int main() {
    // Graphics mode and driver variables
    int gd = DETECT, gm;

    // Initialize the graphics mode
    initgraph(&gd, &gm, NULL);

    // Set the background color to blue
    setbkcolor(BLUE);

    // Clear the screen with the background color
    cleardevice();

    // Set the color for the circle (e.g., WHITE)
    setcolor(WHITE);

    // Draw a circle (x=200, y=200, radius=100)
    circle(200, 200, 100);

    // Wait for user input before closing
    getch();

    // Close the graphics window
    closegraph();

    return 0;
}
