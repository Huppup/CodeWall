#include <iostream>
#include <fstream>
#include <ctime>
#include <cmath>
#include <cstdlib>
#include <png.h>
#include <unistd.h>

#define FRAMES 256
#define SPEED 1
using namespace std;
struct pos {
    int x, y;
    int r,g,b;
};
float dist(int x1, int y1, int x2, int y2) {
    return sqrt((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2));
}
int main() {
    int blob_count = 10;
    ofstream image;
    string s = "image000.ppm";
    image.open(s);

    srand(time(0));
    if (image.is_open()) {
        image << "P3" << endl;
        image << "1280 800" << endl;
        image << "255" << endl;
        int r = rand()%256;
        int g = rand()%256;
        int b = rand()%256;
        int size = rand()%blob_count+2;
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
                    red += max(static_cast<int>((p[k].r - (dist(p[k].x,p[k].y,x,y)/3))),0);
                    green += max(static_cast<int>((p[k].g - (dist(p[k].x,p[k].y,x,y)/3))),0);
                    blue += max(static_cast<int>((p[k].b - (dist(p[k].x,p[k].y,x,y)/3))),0);
                }
                image << static_cast<int>(red)%256 <<  " " << static_cast<int>(green)%256 << " " << static_cast<int>(blue)%256 << endl;
            }
        }
    }

    image.close();
    ifstream img;
    float percent = 100.0/FRAMES;
    for (int i = 1; i <= FRAMES; i++) {
        int n = i-1;
        string pth = "image" + to_string((n/100)%10) + to_string((n/10)%10) + to_string(n%10) + ".ppm";
        img.open(pth);
        n++;
        pth = "image" + to_string((i/100)%10) + to_string((i/10)%10) + to_string(i%10) + ".ppm";
        image.open(pth);
        if (image.is_open() && img.is_open()) {
            image << "P3" << endl;
            image << "1280 800" << endl;
            image << "255" << endl;
            for (int j = 0; j < 3; j++) {
                string tem;
                getline(img, tem);
            }
            for (int y = 0; y < 800; y++) {
                for (int x = 0; x < 1280; x++) {
                    int r,g,b;
                    img >> r >> g >> b;
                    image << (r+SPEED)%256 << " " << (g+SPEED)%256 << " " << (b+SPEED)%256 << endl;
                }
            }
            ifstream pr;
            pr.open(pth);
            string s;
            for (int pri = 0; pri < 4; pri++) {
                getline(pr,s);
            }
            cout << s;
            percent += 100.0/FRAMES;
            for (int z = 0; z < 42; z++) {
                cout << endl;
            }
            cout << pth << " finished " << s << endl;
            cout << percent << "%  ";
            cout << "[";
            for (int v = 0; v < percent; v++) {
                cout << "#";
            }
            for (int v = percent; v < 100; v++) {
                cout << "-";
            }
            cout << "]" << endl;

        }
        image.close();
        img.close();
    }
    for (int z = 0; z < 42; z++) {
        cout << endl;
    }
    cout << 100 << "%  ";
    cout << "[";
    for (int v = 0; v < 100; v++) {
        cout << "#";
    }
    cout << "]" << endl;
    cout << "back.gif created" << endl;

    return 0;
}
