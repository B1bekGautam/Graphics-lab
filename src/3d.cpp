#include <iostream>
#include <graphics.h>
#include <conio.h>
#include <cmath> // Use <cmath> instead of <math.h>
using namespace std;

int main() {
    int gdriver = DETECT, gmode;
    initgraph(&gdriver, &gmode, "C:\\TurboC3\\BGI");

    int choice;
    do {
        cleardevice(); // Clear the screen for each iteration
        cout << "Enter 1 for translation" << endl;
        cout << "Enter 2 for scaling" << endl;
        cout << "Enter 3 for rotation" << endl;
        //cout << "Enter 4 to exit" << endl; // Added exit option
        cout << "Enter your choice: ";
        cin >> choice;

        int midx = getmaxx() / 2;
        int midy = getmaxy() / 2;

        // Draw axes
        line(0, midy, getmaxx(), midy); // X-axis
        line(midx, 0, midx, getmaxy()); // Y-axis

        // Initial rectangle parameters
        int l = midx + 100, t = midy - 100, r = midx + 120, b = midy - 40, depth = 65, topflag = 1;
        bar3d(l, t, r, b, depth, topflag); // Draw the initial rectangle

        switch (choice) {
            case 1: { // Translation
                int tx, ty;
                cout << "Enter the translation factors (tx ty): ";
                cin >> tx >> ty;
                bar3d(l + tx, t + ty, r + tx, b + ty, depth, topflag);
                break;
            }
            case 2: { // Scaling
                float sx, sy;
                cout << "Enter the scaling factors (sx sy): ";
                cin >> sx >> sy;
                bar3d(l * sx, t * sy, r * sx, b * sy, depth, topflag);
                break;
            }
            case 3: { // Rotation
                float angle;
                cout << "Enter the angle (in degrees): ";
                cin >> angle;
                angle = (angle * 3.14) / 180; // Convert degrees to radians

                // Calculate new coordinates after rotation
                int l1 = midx + (l - midx) * cos(angle) - (t - midy) * sin(angle);
                int t1 = midy + (l - midx) * sin(angle) + (t - midy) * cos(angle);
                int r1 = midx + (r - midx) * cos(angle) - (b - midy) * sin(angle);
                int b1 = midy + (r - midx) * sin(angle) + (b - midy) * cos(angle);
                bar3d(l1, t1, r1, b1, depth, topflag);
                break;
            }
            case 4: // Exit
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
         getch();
        delay(1000); // Pause for 2 seconds to view the result
    } while (choice != 4);

    closegraph(); // Close the graphics mode
    return 0;
}