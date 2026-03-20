#include <iostream>
#include <graphics.h>
#include <cmath>
using namespace std;

struct Points3D
{
    float x, y, z;
};

void drawCube(Points3D cube[8], int color)
{
    int i;
    int d = 200;
    int xc = getmaxx() / 2;
    int yc = getmaxy() / 2;

    Points3D tempCube[8];

    for (i = 0; i < 8; i++)
    {
        tempCube[i].x = xc + (cube[i].x * d) / (cube[i].z + d);
        tempCube[i].y = yc + (cube[i].y * d) / (cube[i].z + d);
    }
    setcolor(color);
    
    for (i = 0; i < 4; i++)
    {
        line(tempCube[i].x, tempCube[i].y, tempCube[(i + 1) % 4].x, tempCube[(i + 1) % 4].y);
        line(tempCube[i + 4].x, tempCube[i + 4].y, tempCube[((i + 1) % 4) + 4].x, tempCube[((i + 1) % 4) + 4].y);
        line(tempCube[i].x, tempCube[i].y, tempCube[i + 4].x, tempCube[i + 4].y);
    }
}

void Translate(Points3D cube[8], float tx, float ty, float tz)
{
    for (int i = 0; i < 8; i++)
    {
        cube[i].x += tx;
        cube[i].y += ty;
        cube[i].z += tz;
    }
    drawCube(cube, 7);
}

void Scale(Points3D cube[8], float s)
{
    float xc = 0, yc = 0, zc = 0;
    for (int i = 0; i < 8; i++)
    {
        xc += cube[i].x;
        yc += cube[i].y;
        zc += cube[i].z;
    }
    xc /= 8;
    yc /= 8;
    zc /= 8;

    for (int i = 0; i < 8; i++)
    {
        cube[i].x = xc + (cube[i].x - xc) * s;
        cube[i].y = yc + (cube[i].y - yc) * s;
        cube[i].z = zc + (cube[i].z - zc) * s;
    }
    drawCube(cube, 5);
}

void RotateX(Points3D cube[8], float angle)
{
    float rad = angle * 3.14 / 180;
    for (int i = 0; i < 8; i++)
    {
        float y = cube[i].y;
        float z = cube[i].z;
        cube[i].y = y * cos(rad) - z * sin(rad);
        cube[i].z = y * sin(rad) + z * cos(rad);
    }
    drawCube(cube, 3);
}

void ShearXY(Points3D cube[8], float shx, float shy)
{
    for (int i = 0; i < 8; i++)
    {
        cube[i].x += cube[i].z * shx;
        cube[i].y += cube[i].z * shy;
    }
    drawCube(cube, 14);
}

void ReflectXY(Points3D cube[8])
{
    for (int i = 0; i < 8; i++)
    {
        cube[i].z = -cube[i].z;
    }
    drawCube(cube, 11);
}

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, NULL);

    Points3D cube[8] = {
        {-25, -25, -25}, {25, -25, -25}, {25, 25, -25}, {-25, 25, -25},
        {-25, -25, 25}, {25, -25, 25}, {25, 25, 25}, {-25, 25, 25}
    };

    drawCube(cube, 6);

    int choice;
    while (true)
    {
        cout << "Choose transformation:\n1. Translate\n2. Scale\n3. Rotate X\n4. Shear XY\n5. Reflect XY\n6. Exit\nChoice: ";
        cin >> choice;
        
        if (choice == 6) break;

        switch (choice)
        {
        case 1:
            float tx, ty, tz;
            cout << "Enter tx, ty, tz: ";
            cin >> tx >> ty >> tz;
            Translate(cube, tx, ty, tz);
            break;
        case 2:
            float s;
            cout << "Enter scaling factor: ";
            cin >> s;
            Scale(cube, s);
            break;
        case 3:
            float angle;
            cout << "Enter rotation angle around X-axis: ";
            cin >> angle;
            RotateX(cube, angle);
            break;
        case 4:
            float shx, shy;
            cout << "Enter shear factors shx and shy: ";
            cin >> shx >> shy;
            ShearXY(cube, shx, shy);
            break;
        case 5:
            ReflectXY(cube);
            cout << "Reflected across XY plane!\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    }

    getch();
    closegraph();
    return 0;
}
