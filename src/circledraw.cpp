#include<iostream>
#include<graphics.h>

#include<math.h>
#include<conio.h>

using namespace std;


void circle_draw(int r,int xc, int yc) {
  int gd = DETECT,gm;
    initgraph(&gd, &gm, NULL);
int xpix=0,ypix=r; 
putpixel(xpix+xc,ypix+yc,WHITE);
// int k=0;
int decision_parameter=1-r;
while(xpix<=ypix) {
if(decision_parameter<0)
{
  
    putpixel(xpix+xc,ypix+yc,15);
    putpixel(-xpix+xc,-ypix+yc,14);
    putpixel(xpix+xc,-ypix+yc,13);
    putpixel(-xpix+xc,ypix+yc,12);
    putpixel(ypix+yc,xpix+xc,11);
    putpixel(-ypix+yc,-xpix+xc,10);
    putpixel(ypix+yc,-xpix+xc,9);
    putpixel(-ypix+yc,xpix+xc,8);

      xpix++;


    delay(50);
    decision_parameter=decision_parameter+2*xpix+1;

}
else{
   
    putpixel(xpix+xc,ypix+yc,15);
    putpixel(-xpix+xc,-ypix+yc,14);
    putpixel(xpix+xc,-ypix+yc,13);
    putpixel(-xpix+xc,ypix+yc,12);
    putpixel(ypix+yc,xpix+xc,11);
    putpixel(-ypix+yc,-xpix+xc,10);
    putpixel(ypix+yc,-xpix+xc,9);
    putpixel(-ypix+yc,xpix+xc,8);
    delay(50);
         xpix++;
    ypix--;
    decision_parameter=decision_parameter+2*xpix-2*ypix+1;

}
    // k++;
}

getch();
closegraph();
}
int main()
{
    int r,xc,yc;
    cout<<"enter radious of circle ";
    cin>>r;
    cout<<"enter center of circle ";
    cin>>xc>>yc;

    circle_draw(r,xc,yc);
    return 0;
}