#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <png.h>
#include <vector>
#include <unistd.h>
#include <cmath>


using namespace std;
#define BRUSH_SIZE 25
#define GRAVITATIONAL_CONSTANT 100
#define RESOLUTION 1.0 //1 is base, higher is more resolution
#define FRAMES 1 //how many frames to be rendered after the initial
struct pos {
    int x,y;
    void operator=(const pos& p) {
        x = p.x;
        y = p.y;
    }
    pos operator-(const pos& p) {
        pos ret;
        ret.x = x - p.x;
        ret.y = y - p.y;
        return ret;
    }
    pos operator+(const pos& p) {
        pos ret;
        ret.x = x + p.x;
        ret.y = y + p.y;
        return ret;
    }
    pos operator*(const float f) {
        pos ret;
        ret.x = abs(static_cast<int>(x*f));
        ret.y = abs(static_cast<int>(y*f));
        return ret;
    }
    pos operator/(const float f) {
        pos ret;
        ret.x = abs(static_cast<int>(x/f));
        ret.y = abs(static_cast<int>(y/f));
        return ret;
    }
};
struct col {
    int r,g,b;
    col operator-(const col& c) {
        col ret;
        ret.r = r - c.r;
        ret.g = g - c.g;
        ret.b = b - c.b;
        return ret;
    }
    col operator*(const float f) {
        col ret;
        ret.r = abs(static_cast<int>(r*f));
        ret.g = abs(static_cast<int>(g*f));
        ret.b = abs(static_cast<int>(b*f));
        return ret;
    }
    void operator+=(const col& c) {
        r = r + c.r;
        g = g + c.g;
        b = b + c.b;
    }
    void operator=(const col& c) {
        r = c.r;
        g = c.g;
        b = c.b;
    }
};
struct star {
    pos p;
    col c;
    float grav; 
};
struct trail {
    pos init; //initial position
    pos cur; //current position
    pos dir; //directionality (velocity vector)
    col c;
};
float dist(int x1, int y1, int x2, int y2) { 
    return sqrt((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2));
}
float dist(pos p1, pos p2) { 
    return sqrt((p1.x-p2.x)*(p1.x-p2.x)+(p1.y-p2.y)*(p1.y-p2.y));
}
void drawBlob(col pixels[][800],
            pos p, col c,
            int radius) {
    pos lefc; //left corner of pixels we are exploring
    lefc.x = max(0,p.x - radius); lefc.y = max(p.y - radius,0);
    for (int x = lefc.x; x < min(1280,p.x+radius); x++) {
        for (int y = lefc.y; y < min(800,p.y+radius);y++) {
            pixels[x][y] = c - c*(dist(p.x,p.y,x,y)/radius);
        }
    }
}
void drawImg(col pixels[][800],
            vector<star>& stars,
            vector<trail>& trails) {
    for (int i = 0; i < trails.size(); i++) {
        drawBlob(pixels,trails[i].cur,trails[i].c,BRUSH_SIZE);
        trails[i].cur = trails[i].cur + trails[i].dir;
        for (int j = 0; j < stars.size(); j++) {
            trails[i].dir = trails[i].dir + 
                ((stars[j].p - trails[i].cur) 
                 *GRAVITATIONAL_CONSTANT)/dist(stars[j].p,trails[i].cur);
        }
    }
}
int main() {
    cout << "0% [";
    for (int i =0 ;i < 50; i++) {
        cout << " ";
    }
    cout << "]";
    for (int i = 1; i <= 10; i++) {

        ofstream image;
        string s = "image" + to_string(i) + ".ppm";
        image.open(s);

        srand(time(0));
        if (image.is_open()) {
            col (* pixels)[800] = new col[1280][800];
            for (int j = 0; j < 1280; j++) {
                for (int k = 0; k < 800; k++) {
                    pixels[j][k] = {0,0,0};
                }
            } 
            image << "P3" << endl;
            image << "1280 800" << endl;
            image << "255" << endl;
            int starcount = rand()%3+1;
            std::vector<star> stars;
            for (int j = 0; j < starcount; j++) {
                star temp;
                temp.p.x = rand()%1280; temp.p.y = rand()%800;
                temp.c.r = 0; temp.c.g = 0; temp.c.b = 0;
                temp.grav = (rand()%50)/10.0+0.1;
                stars.push_back(temp);
            }
            int trailcount = rand()%50 + 1;
            std::vector<trail> trails;
            for (int j = 0; j < trailcount; j++) {
                trail temp;
                temp.init.x = rand()%1280; temp.init.y = rand()%800;
                temp.cur.x = temp.init.x; temp.cur.y = temp.init.y;
                temp.dir.x = rand()%10; temp.dir.y = rand()%10;
                temp.c.r = rand()%256;
                temp.c.g = rand()%256;
                temp.c.b = rand()%256;
                trails.push_back(temp);
            }

            for (int j = 0; j < FRAMES; j++) {
                drawImg(pixels,stars,trails);
            }
            for (int y = 0; y < 800; y++) {
                for (int x = 0; x < 1280; x++) {
                    image << pixels[x][y].r << " " << pixels[x][y].g << " " << pixels[x][y].b << endl;
                }
            }
            cout << "\33[2K\r";
            cout << (i*10) << "% [";
            for (int j = 0; j < i*5; j++) {
                cout << "#";
            }
            for (int j = i*5; j < 50; j++) {
                cout << " ";
            }
            cout << "]" << flush;
        }
    image.close();
    }
    cout << endl;
    return 0;
}
