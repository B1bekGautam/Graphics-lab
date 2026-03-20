#include <graphics.h>
#include <conio.h>
#include <math.h>
#include <stdio.h>

#define PI 3.14159265


typedef struct {
    float x, y, z;
} Point3D;


typedef struct {
    int x, y;
} Point2D;

//-----------------------------------------------------------
// 3D to 2D Projection (Perspective)
//-----------------------------------------------------------
Point2D toScreenCoords3D(Point3D p) {
    int midx = getmaxx() / 2;
    int midy = getmaxy() / 2;
    float d = 200.0;  // Distance from viewer to projection plane

    // Using perspective projection with the viewer at (0,0,-d)
    // Projection plane is at z=0.
    // Formula: factor = d / (p.z + d)
    float factor = d / (p.z + d);
    Point2D sp;
    sp.x = (int)(p.x * factor) + midx;
    sp.y = midy - (int)(p.y * factor);
    return sp;
}

//-----------------------------------------------------------
// Draw 3D Axes
//-----------------------------------------------------------
void draw3DAxis() {
    // Define endpoints for axes
    Point3D origin = {0, 0, 0};
    Point3D xAxis  = {100, 0, 0};
    Point3D yAxis  = {0, 100, 0};
    Point3D zAxis  = {0, 0, 100};

    Point2D op = toScreenCoords3D(origin);
    Point2D xp = toScreenCoords3D(xAxis);
    Point2D yp = toScreenCoords3D(yAxis);
    Point2D zp = toScreenCoords3D(zAxis);

    setcolor(WHITE);
    // Draw X-axis
    line(op.x, op.y, xp.x, xp.y);
    outtextxy(xp.x, xp.y, "X");
    // Draw Y-axis
    line(op.x, op.y, yp.x, yp.y);
    outtextxy(yp.x, yp.y, "Y");
    // Draw Z-axis
    line(op.x, op.y, zp.x, zp.y);
    outtextxy(zp.x, zp.y, "Z");
}

//-----------------------------------------------------------
// Draw a 3D Triangle (projected onto the 2D screen)
//-----------------------------------------------------------
void drawTriangle3D(Point3D p1, Point3D p2, Point3D p3) {
    Point2D sp1 = toScreenCoords3D(p1);
    Point2D sp2 = toScreenCoords3D(p2);
    Point2D sp3 = toScreenCoords3D(p3);
    line(sp1.x, sp1.y, sp2.x, sp2.y);
    line(sp2.x, sp2.y, sp3.x, sp3.y);
    line(sp3.x, sp3.y, sp1.x, sp1.y);
}

//-----------------------------------------------------------
// 3D Transformation Functions
//-----------------------------------------------------------

// Translation: move by (tx, ty, tz)
void translate3D(Point3D p[], int n, float tx, float ty, float tz) {
    for (int i = 0; i < n; i++) {
        p[i].x += tx;
        p[i].y += ty;
        p[i].z += tz;
    }
}

// Rotation about the Y-axis by a given angle (in degrees)
void rotate3D_y(Point3D p[], int n, float angle) {
    float rad = angle * PI / 180.0;
    for (int i = 0; i < n; i++) {
        float x_new = p[i].x * cos(rad) + p[i].z * sin(rad);
        float z_new = -p[i].x * sin(rad) + p[i].z * cos(rad);
        p[i].x = x_new;
        p[i].z = z_new;
    }
}

// Reflection: Reflect about the YZ plane (i.e. x becomes -x)
void reflect3D(Point3D p[], int n) {
    for (int i = 0; i < n; i++) {
        p[i].x = -p[i].x;
    }
}

// Shearing: x-shear with respect to z (new_x = x + shxz * z)
void shear3D(Point3D p[], int n, float shxz) {
    for (int i = 0; i < n; i++) {
        p[i].x = p[i].x + shxz * p[i].z;
    }
}

// Scaling: scale by (sx, sy, sz)
void scale3D(Point3D p[], int n, float sx, float sy, float sz) {
    for (int i = 0; i < n; i++) {
        p[i].x *= sx;
        p[i].y *= sy;
        p[i].z *= sz;
    }
}

//-----------------------------------------------------------
// Main Function
//-----------------------------------------------------------
int main() {
    // Create separate windows (each 400x400 pixels) with specified positions.
    int winOriginal  = initwindow(400, 400, "Original 3D Triangle", 100, 100);
    int winTranslate = initwindow(400, 400, "Translation 3D", 520, 100);
    int winRotate    = initwindow(400, 400, "Rotation 3D", 940, 100);
    int winReflect   = initwindow(400, 400, "Reflection 3D", 100, 520);
    int winShear     = initwindow(400, 400, "Shearing 3D", 520, 520);
    int winScale     = initwindow(400, 400, "Scaling 3D", 940, 520);

    // Define the original 3D triangle (all points lie in the z = 0 plane)
    Point3D orig[3] = {
        { -50, -30, 0 },
        {  50, -30, 0 },
        {   0,  60, 0 }
    };

    //-----------------------------------------------------------
    // ORIGINAL WINDOW: Show only the original 3D triangle.
    //-----------------------------------------------------------
    setcurrentwindow(winOriginal);
    cleardevice();
    draw3DAxis();
    setcolor(RED);
    drawTriangle3D(orig[0], orig[1], orig[2]);
    outtextxy(10, 10, "Original 3D Triangle");

    //-----------------------------------------------------------
    // TRANSLATION WINDOW: Translate the triangle by (50,50,50)
    //-----------------------------------------------------------
    setcurrentwindow(winTranslate);
    cleardevice();
    draw3DAxis();
    // Draw the original triangle in RED
    setcolor(RED);
    drawTriangle3D(orig[0], orig[1], orig[2]);
    // Create a copy and translate it
    Point3D trans[3] = { orig[0], orig[1], orig[2] };
    translate3D(trans, 3, 50, 50, 50);
    setcolor(GREEN);
    drawTriangle3D(trans[0], trans[1], trans[2]);
    outtextxy(10, 10, "Translation: (50,50,50)");

    //-----------------------------------------------------------
    // ROTATION WINDOW: Rotate the triangle about the Y-axis by 45Â°
    //-----------------------------------------------------------
    setcurrentwindow(winRotate);
    cleardevice();
    draw3DAxis();
    // Draw original triangle in RED
    setcolor(RED);
    drawTriangle3D(orig[0], orig[1], orig[2]);
    // Create a copy and rotate it about the Y-axis
    Point3D rot[3] = { orig[0], orig[1], orig[2] };
    rotate3D_y(rot, 3, 45);
    setcolor(GREEN);
    drawTriangle3D(rot[0], rot[1], rot[2]);
    outtextxy(10, 10, "Rotation Y: 45 degrees");

    //-----------------------------------------------------------
    // REFLECTION WINDOW: Reflect the triangle about the YZ plane
    //-----------------------------------------------------------
    setcurrentwindow(winReflect);
    cleardevice();
    draw3DAxis();
    // Draw original triangle in RED
    setcolor(RED);
    drawTriangle3D(orig[0], orig[1], orig[2]);
    // Create a copy and reflect it (x becomes -x)
    Point3D ref[3] = { orig[0], orig[1], orig[2] };
    reflect3D(ref, 3);
    setcolor(GREEN);
    drawTriangle3D(ref[0], ref[1], ref[2]);
    outtextxy(10, 10, "Reflection: YZ plane");

    //-----------------------------------------------------------
    // SHEARING WINDOW: Apply an x-shear with respect to z (factor = 1)
    //-----------------------------------------------------------
    setcurrentwindow(winShear);
    cleardevice();
    draw3DAxis();
    // Draw original triangle in RED
    setcolor(RED);
    drawTriangle3D(orig[0], orig[1], orig[2]);
    // Create a copy and shear it in the x-direction
    Point3D sh[3] = { orig[0], orig[1], orig[2] };
    shear3D(sh, 3, 1);
    setcolor(GREEN);
    drawTriangle3D(sh[0], sh[1], sh[2]);
    outtextxy(10, 10, "Shearing: x-shear (factor = 1)");

    //-----------------------------------------------------------
    // SCALING WINDOW: Scale the triangle by 1.5x in all directions
    //-----------------------------------------------------------
    setcurrentwindow(winScale);
    cleardevice();
    draw3DAxis();
    // Draw original triangle in RED
    setcolor(RED);
    drawTriangle3D(orig[0], orig[1], orig[2]);
    // Create a copy and scale it
    Point3D sc[3] = { orig[0], orig[1], orig[2] };
    scale3D(sc, 3, 1.5, 1.5, 1.5);
    setcolor(GREEN);
    drawTriangle3D(sc[0], sc[1], sc[2]);
    outtextxy(10, 10, "Scaling: 1.5x");

    // Wait for a key press (all windows remain open)
    getch();
    closegraph();
    return 0;
}