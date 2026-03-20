#include<iostream>
#include<graphics.h>
#include<conio.h>

using namespace std;

void ellipse_draw(int rx, int ry,int xc, int yc) {
int gd = DETECT, gm;
int x=0,y=ry;
initgraph(&gd, &gm,(char*)"");
int decision_parameter=ry*ry+(rx*rx)/4-rx*rx*ry;
//region 1
while(2*x*ry*ry<=2*y*rx*rx) {
putpixel(x+xc,y+yc,WHITE);
putpixel(-x+xc,-y+yc,WHITE);
putpixel(-x+xc,y+yc,WHITE);
putpixel(x+xc,-y+yc,WHITE);
delay(10);
if(decision_parameter<0){
    x++;
decision_parameter=decision_parameter+ry*ry+2*x*ry*ry;
}else 
{
    x++;
    decision_parameter=decision_parameter+2*x*ry*ry+ry*ry-2*rx*rx*y;
    y--;
}}
//region 2

decision_parameter=ry*ry*(x+.5)*(x+.5)+rx*rx*(y-1)*(y-1)-rx*rx*ry*ry;


while(y>=0) {
putpixel(x+xc,y+yc,WHITE);
putpixel(-x+xc,-y+yc,WHITE);
putpixel(-x+xc,y+yc,WHITE);
putpixel(x+xc,-y+yc,WHITE);
delay(10);
if(decision_parameter>0) {
    y--;
    decision_parameter=decision_parameter+ry*ry-2*rx*rx*y+rx*rx;
        
}
else {
     y--; 
     x++;
    decision_parameter=decision_parameter+ry*ry*2*x-2*y*rx*rx+rx*rx;
   
   
}
}
getch();
closegraph();
}



int main() 
{
int a,b,xc,yc;
// int a1,b1;
cout<<("enter major axis(a) and minor axis(b) of ellipse respectively: ");
cin>>a>>b;
cout<<"enter center of ellipse(xc,yc): ";
cin>>xc>>yc;
// cout<<"enter second major and minor axis";
// cin>>a1>>b1;

ellipse_draw(a,b,xc,yc);
// ellipse_draw(a1,b1,xc,yc);
    return 0;
}