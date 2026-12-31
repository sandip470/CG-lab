#include<stdio.h>
#include<graphics.h>
#include<conio.h>
#include<dos.h>

int xc, yc;
int rx, ry;
int x, y;

double p1, p2;
double dx, dy;

void plotEllipse();
void drawEllipse();

int main()
{
    int gd = DETECT, gm;

    printf("Enter the center point: ");
    scanf("%d%d", &xc, &yc);

    printf("Enter the value of Rx and Ry: ");
    scanf("%d%d", &rx, &ry);

    initgraph(&gd, &gm, "");

    drawEllipse();

    getch();
    closegraph();

    return 0;
}

void drawEllipse()
{
    int rx2 = rx * rx;
    int ry2 = ry * ry;

    x = 0;
    y = ry;

    dx = 0;
    dy = 2.0 * rx2 * y;

    // Initial decision parameter for Region 1
    p1 = ry2 - (rx2 * ry) + (0.25 * rx2);

    // Region 1
    while(dx < dy)
    {
        plotEllipse();

        x++;

        dx = dx + (2.0 * ry2);

        if(p1 < 0)
        {
            p1 = p1 + dx + ry2;
        }
        else
        {
            y--;

            dy = dy - (2.0 * rx2);

            p1 = p1 + dx - dy + ry2;
        }
    }

    // Initial decision parameter for Region 2
    p2 = ry2 * (x + 0.5) * (x + 0.5)
         + rx2 * (y - 1) * (y - 1)
         - rx2 * ry2;

    // Region 2
    while(y >= 0)
    {
        plotEllipse();

        y--;

        dy = dy - (2.0 * rx2);

        if(p2 > 0)
        {
            p2 = p2 + rx2 - dy;
        }
        else
        {
            x++;

            dx = dx + (2.0 * ry2);

            p2 = p2 + dx - dy + rx2;
        }
    }
}

// Function to plot four symmetric points
void plotEllipse()
{
    putpixel(xc + x, yc + y, RED);
    putpixel(xc - x, yc + y, GREEN);
    putpixel(xc + x, yc - y, BLUE);
    putpixel(xc - x, yc - y, WHITE);
}