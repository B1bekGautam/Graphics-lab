#include<iostream>
#include<graphics.h>
#include<conio.h>

using namespace std;

void ellipse_draw(int rx, int ry,int xc, int yc) {
int gd = DETECT, gm;
int x=0,y=ry;
initgraph(&gd, &gm,(char*)"");
int decision_parameter=ry*ry+(rx*rx)/4-rx*rx*ry;
while(2*x*ry*ry<=2*y*rx*rx) {
putpixel(x+xc,y+yc,WHITE);
putpixel(-x+xc,-y+yc,WHITE);
putpixel(-x+xc,y+yc,WHITE);
putpixel(x+xc,-y+yc,WHITE);
if(decision_parameter<0){
    x++;
decision_parameter=decision_parameter+ry*ry+2*x*ry*ry;
}else 
{
    x++;
    decision_parameter=decision_parameter+2*x*ry*ry+ry*ry-2*rx*rx*y;
    y--;
}}

getch();
closegraph();
}
int main() 
{
int a,b,xc,yc;
cout<<("enter major axis(a) and minor axis(b) of ellipse respectively: ");
cin>>a>>b;
cout<<"enter center of ellipse(xc,yc): ";
cin>>xc>>yc;
ellipse_draw(a,b,xc,yc);
    return 0;
}