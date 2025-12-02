#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <png.h>
#include <unistd.h>

#define scale 9
using namespace std;
struct rgb {
    int r;
    int g;
    int b;
};
int main() {
    ofstream image;
    image.open("image0.ppm");
    rgb** arr = new rgb*[800];
    for (int i = 0; i < 800; i++) {
        arr[i] = new rgb[1280];
    }
    srand(time(0));
    if (image.is_open()) {
        image << "P3" << endl;
        image << "1280 800" << endl;
        image << "255" << endl;
        int r1 = rand()%256;
        int g1 = rand()%256;
        int b1 = rand()%256;
        int r2 = rand()%scale-(scale/2);
        int g2 = rand()%scale-(scale/2);
        int b2 = rand()%scale-(scale/2);
        arr[0][0].r = r1;
        arr[0][0].g = g1;
        arr[0][0].b = b1;
        for (int x = 1; x <1280; x++) {
            r1 = abs((r1+r2)%256);
            g1 = abs((g1+g2)%256);
            b1 = abs((b1+b2)%256);
            r2 = rand()%scale-(scale/2);
            g2 = rand()%scale-(scale/2);
            b2 = rand()%scale-(scale/2);   
            arr[0][x].r = r1;
            arr[0][x].g = g1;
            arr[0][x].b = b1;
        }
        r1 = arr[0][0].r;
        g1 = arr[0][0].g;
        b1 = arr[0][0].b;
        for (int y = 1; y < 800; y++) {
            r1 = abs((r1+r2)%256);
            g1 = abs((g1+g2)%256);
            b1 = abs((b1+b2)%256);
            r2 = rand()%scale-(scale/2);
            g2 = rand()%scale-(scale/2);
            b2 = rand()%scale-(scale/2);   
            arr[y][0].r = r1;
            arr[y][0].g = g1;
            arr[y][0].b = b1;
        }
        for (int y = 1; y < 800; y++) {
            for (int x = 1; x < 1280; x++) {
                arr[y][x].r = (arr[y-1][x].r + arr[y][x-1].r)/2; 
                arr[y][x].g = (arr[y-1][x].g + arr[y][x-1].g)/2; 
                arr[y][x].b = (arr[y-1][x].b + arr[y][x-1].b)/2; 
            }
        }
        for (int y = 0; y < 800; y++) {
            for (int x = 0; x < 1280; x++) {
                //float red = min(r1,r2) + ((abs(r1-r2)/1280.0) * x);
                //float green = min(g1,g2) + ((abs(g1-g2)/1280.0) * x);
                //float blue = min(b1,b2) + ((abs(b1-b2)/1280.0) * x);

                image << arr[y][x].r <<  " " << arr[y][x].g << " " << arr[y][x].b << endl;
            }
        }
    }

    image.close();

    return 0;
}
