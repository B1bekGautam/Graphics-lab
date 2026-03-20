#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <math.h>

int main()
{
    int gd = DETECT, gm;
    float x1 = 50, y1 = 200, x2 = 200, y2 = 200, x3 = 200, y3 = 300, x4 = 50, y4 = 300;
    float tx1, ty1, tx2, ty2, tx3, ty3, tx4, ty4; // Transformed coordinates
    int ch, xf, yf;
    float sx, sy, tx, ty, a, shx, shy;

    initgraph(&gd, &gm, "C:\\TC\\BGI");

    // Draw initial fixed square
    line(x1, y1, x2, y2);
    line(x2, y2, x3, y3);
    line(x3, y3, x4, y4);
    line(x4, y4, x1, y1);

    printf("Enter the desired transformation:\n");
    printf("1. Translation\n");
    printf("2. Rotation\n");
    printf("3. Scaling\n");
    printf("4. Shearing\n");
    printf("5. Reflection\n");
    scanf("%d", &ch);

    // Reinitialize transformed coordinates to original
    tx1 = x1;
    ty1 = y1;
    tx2 = x2;
    ty2 = y2;
    tx3 = x3;
    ty3 = y3;
    tx4 = x4;
    ty4 = y4;

    switch (ch)
    {
    // Translation
    case 1:
        printf("Enter the translation factors (tx, ty): ");
        scanf("%f %f", &tx, &ty);

        tx1 += tx;
        ty1 += ty;
        tx2 += tx;
        ty2 += ty;
        tx3 += tx;
        ty3 += ty;
        tx4 += tx;
        ty4 += ty;
        break;

    // Rotation
    case 2:
        printf("Enter angle (in degrees): ");
        scanf("%f", &a);
        printf("Enter the point of rotation (xf, yf): ");
        scanf("%d %d", &xf, &yf);

        a = a * 3.14 / 180; // Convert angle to radians

        float tempX, tempY;

        tempX = tx1;
        tempY = ty1;
        tx1 = xf + (tempX - xf) * cos(a) - (tempY - yf) * sin(a);
        ty1 = yf + (tempX - xf) * sin(a) + (tempY - yf) * cos(a);

        tempX = tx2;
        tempY = ty2;
        tx2 = xf + (tempX - xf) * cos(a) - (tempY - yf) * sin(a);
        ty2 = yf + (tempX - xf) * sin(a) + (tempY - yf) * cos(a);

        tempX = tx3;
        tempY = ty3;
        tx3 = xf + (tempX - xf) * cos(a) - (tempY - yf) * sin(a);
        ty3 = yf + (tempX - xf) * sin(a) + (tempY - yf) * cos(a);

        tempX = tx4;
        tempY = ty4;
        tx4 = xf + (tempX - xf) * cos(a) - (tempY - yf) * sin(a);
        ty4 = yf + (tempX - xf) * sin(a) + (tempY - yf) * cos(a);
        break;

    // Scaling
    case 3:
        printf("Enter the scaling factors (sx, sy): ");
        scanf("%f %f", &sx, &sy);
        printf("Enter the point (xf, yf): ");
        scanf("%d %d", &xf, &yf);

        tx1 = xf + (tx1 - xf) * sx;
        ty1 = yf + (ty1 - yf) * sy;
        tx2 = xf + (tx2 - xf) * sx;
        ty2 = yf + (ty2 - yf) * sy;
        tx3 = xf + (tx3 - xf) * sx;
        ty3 = yf + (ty3 - yf) * sy;
        tx4 = xf + (tx4 - xf) * sx;
        ty4 = yf + (ty4 - yf) * sy;
        break;

    // Shearing
    case 4:
        printf("Enter the shearing factors (shx, shy): ");
        scanf("%f %f", &shx, &shy);

        tx1 = x1 + shx * y1;
        ty1 = y1 + shy * x1;
        tx2 = x2 + shx * y2;
        ty2 = y2 + shy * x2;
        tx3 = x3 + shx * y3;
        ty3 = y3 + shy * x3;
        tx4 = x4 + shx * y4;
        ty4 = y4 + shy * x4;
        break;

    // Reflection
    case 5:
        printf("Reflect along (1: X-axis, 2: Y-axis): ");
        int axis;
        scanf("%d", &axis);

        printf("Enter the reflection axis position (xf/yf): ");
        scanf("%d", &xf); // User must input the reflection line position

        if (axis == 1)
        { // Reflect along X-axis (across y = yf)
            ty1 = 2 * yf - ty1;
            ty2 = 2 * yf - ty2;
            ty3 = 2 * yf - ty3;
            ty4 = 2 * yf - ty4;
        }
        else if (axis == 2)
        { // Reflect along Y-axis (across x = xf)
            tx1 = 2 * xf - tx1;
            tx2 = 2 * xf - tx2;
            tx3 = 2 * xf - tx3;
            tx4 = 2 * xf - tx4;
        }
        else
        {
            printf("Invalid axis choice.");
        }
        break;

    default:
        printf("Invalid Choice");
        
    }
   

    // Clear screen and draw transformed square
    cleardevice();

    // Draw fixed original square
    line(x1, y1, x2, y2);
    line(x2, y2, x3, y3);
    line(x3, y3, x4, y4);
    line(x4, y4, x1, y1);

    // Draw transformed square
    line(tx1, ty1, tx2, ty2);
    line(tx2, ty2, tx3, ty3);
    line(tx3, ty3, tx4, ty4);
    line(tx4, ty4, tx1, ty1);

    getch();
    closegraph();
    return 0;
}