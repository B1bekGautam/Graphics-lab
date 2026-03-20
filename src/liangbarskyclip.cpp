#include<iostream>
#include<conio.h>
#include<graphics.h>
#include<math.h>

using namespace std;

// Function to draw a line using the DDA algorithm
void drawLineDDA(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    
    // int x1, y1, x2, y2;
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
    int x1,y1,x2,y2,xwmin,xwmax,ywmin,ywmax;
    cout<<"enter co-ordinate of line (x1,y1) : ";
    cin>>x1>>y1;
    cout<<"enter co-ordinate of line (x2,y2) : ";
    cin>>x2>>y2;
    cout<<"enter min value of window (xwmin,ywmin) : ";
    cin>>xwmin>>ywmin;
    cout<<"enter max value of window (xwmax,ywmax) : ";
    cin>>xwmax>>ywmax;
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    int p[5],q[5];
    float r[5];
     p[1]=x1-x2, p[2]=x2-x1;
     p[3]=y1-y2, p[4]=y2-y1;

    q[1]=x1-xwmax, q[2]=xwmax-x1;
    q[3]=y1-ywmin, q[4]=ywmax-y1;

     r[1]=q[1]/p[1], r[2]=q[2]/p[2];
     r[3]=q[3]/p[3], r[4]=q[4]/p[4];
    
     int positive=0;
     int negative=0;
     int ra[5];

     for(int i=1;i<=4;i++) {
        if(p[i]<0) {
           negative++;
        //    j++;
           ra[negative]=p[i];
        }
     }

     int j=negative;
     for(int i=1;i<=4;i++) {
        if(p[i]>0) {
           positive++;
           j++;
           ra[j]=p[i];
        }}

    int u1=r[1];
    for(int k=1;k<negative;k++) {
      if(r[k]>u1) {
        u1=r[k];
      }  
    }

    int u2=r[4-negative];
    for(int l=(4-negative);l<=4;l++) {
        if(r[l]<u2) {
            u2=r[l];
        }
    }
    
    int xd1,xd2,yd1,yd2;

    if(u2>u1) {
       int xd1=x1+u1*(x2-x1);
       int xd2=x1+u2*(x2-x1);
       int yd1=y1+u1*(y2-y1);
       int yd2=y1+u2*(y2-y1);
    }
    else {
        int xd1=x1, xd2=x2;
        int yd1=y1, yd2=y2;
    }
    cout<<"xd1:  "<<xd1<<"  xd2:  " <<xd2<<"  yd1:  " <<yd1<<"  yd2:  " <<yd2;

     drawLineDDA(xd1, yd1, xd2, yd2);
     getch();
    closegraph();
     return 0;
    
     }  
