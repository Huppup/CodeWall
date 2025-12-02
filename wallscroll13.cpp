#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <png.h>
#include <unistd.h>
#include <cmath>


using namespace std;
struct pos {
    int x, y;
    int r,g,b;
};
float dist(int x1, int y1, int x2, int y2) {
    return sqrt((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2));
}
int main() {
    int blob_count = 100;
    for (int i = 1; i <= 10; i++) {
        
    ofstream image;
    string s = "image" + to_string(i) + ".ppm";
    image.open(s);

    srand(time(0));
    if (image.is_open()) {
        image << "P3" << endl;
        image << "1280 800" << endl;
        image << "255" << endl;
        int r = rand()%256;
        int g = rand()%256;
        int b = rand()%256;
        int size = rand()%blob_count+1;
        pos p[size];
        for (int j = 0; j < size; j++) {
            p[j].x = rand()%1280;
            p[j].y = rand()%800;
            p[j].r = rand()%256;
            p[j].g = rand()%256;
            p[j].b = rand()%256;
        }
        for (int y = 0; y < 800; y++) {
            for (int x = 0; x < 1280; x++) {
                float red = 0.0;
                float green = 0.0;
                float blue = 0.0;
                for (int k = 0; k < size; k++) {
                    red += max(static_cast<int>((p[k].r - (dist(p[k].x,p[k].y,x,y)))),0);
                    green += max(static_cast<int>((p[k].g - (dist(p[k].x,p[k].y,x,y)))),0);
                    blue += max(static_cast<int>((p[k].b - (dist(p[k].x,p[k].y,x,y)))),0);
                }
                image << min(static_cast<int>(red),230) <<  " " << min(static_cast<int>(green),230) << " " << min(static_cast<int>(blue),230) << endl;
            }
        }
    }

    image.close();
    }
    return 0;
}
