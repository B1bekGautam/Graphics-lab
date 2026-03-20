    #include<iostream>
    #include<conio.h>
    #include<graphics.h>
    #include<math.h>

    using namespace std;

// Function to draw a line using the DDA algorithm
void drawLineDDA(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
     int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    float xIncrement = dx / (float)steps;
    float yIncrement = dy / (float)steps;
    float x = x1;
    float y = y1;
    putpixel(round(x), round(y), WHITE);
    for (int i = 0; i < steps; i++) {
        x += xIncrement;
        y += yIncrement;
        putpixel(round(x), round(y), RED);
    }
    getch();
    closegraph();
}


void line_clipping(int x1,int y1,int x2,int y2,int xwmin,int ywmin,int xwmax,int ywmax)
{
 int gd = DETECT, gm;
 initgraph(&gd, &gm, (char*)"");
float m=(x2-x1)/y2-y1;
float xlclip=xwmin,ylclip=y1+m*(xwmin-x1);
float xrclip=xwmax,yrclip=y1+m*(xwmax-x1);
float ytclip=ywmax,xtclip=x1+(ywmax-y1)/m;
float ybclip=ywmin,xbclip=x1+(ywmin-y1)/m;



}




int main() {
    int x1,y1,x2,y2,xwmin,xwmax,ywmin,ywmax;
    cout<<"enter co-ordinate of line (x1,y1) : ";
    cin>>x1>>y1;
    cout<<"enter co-ordinate of line (x2,y2) : ";
    cin>>x2>>y2;
    cout<<"enter min value of window (xwmin,ywmin) : ";
    cin>>xwmin>>ywmin;
    cout<<"enter max value of window (xwmax,ywmax) : ";
    cin>>xwmax>>ywmax;
    // Draw the line using DDA algorithm
    drawLineDDA(x1, y1, x2, y2);
    line_clipping(x1,y1,x2,y2,xwmin,ywmin,xwmax,ywmax);
}