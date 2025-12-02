#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <png.h>
#include <unistd.h>
#include <cmath>
#include <vector>
#include <queue>

#define FRAMES 16
#define SPEED 1
#define THIN 1 //amount the line spreads, higher means thinner line
using namespace std;
struct pos {
    int x,y;
    pos operator+(const pos& a) {
        pos ret;
        ret.x = x + a.x;
        ret.y = y + a.y;
        return ret;
    }
    pos operator-(const pos& a) {
        pos ret;
        ret.x = x - a.x;
        ret.y = y - a.y;
        return ret;
    }
    pos operator*(int m) {
        pos ret;
        ret.x = x * m; ret.y = y * m;
        return ret;
    }
};
struct col {
    int r,g,b;
};
float dist(pos p1, pos p2) {
    return sqrt((p1.x-p2.x) * (p1.x-p2.x) + (p1.y-p2.y) * (p1.y-p2.y));
}
int main() {
    ofstream image;
    image.open("image000.ppm");
    queue<pos> path; //color path, animated line
    pos vel; vel.x = 0; vel.y = 0;  //velocity vector
    col theme[3]; //first is background, second is primary color, third is secondary color
    cout << "check0" << endl;
    ifstream colors;
    colors.open("~/.config/theme/colors.txt");
    if (false && colors.is_open()) {
        for (int i = 0; i< 3; i++) {
            colors >> theme[i].r >> theme[i].g >> theme[i].b; //taking in theme colors.
        }
    } else {
        theme[0].r = 0;theme[0].g = 0;theme[0].b = 0;
        theme[1].r = 0;theme[1].g = 255;theme[1].b = 0;
        theme[2].r = 0;theme[2].g = 0;theme[2].b = 0;
    }
    colors.close();
    srand(time(0)); //generating random seed
    if (image.is_open()) {
        image << "P3" << endl;
        image << "1280 800" << endl;
        image << "255" << endl;
        pos p0;p0.x = rand()%1280; p0.y = rand()%800;
        path.push(p0);
        for (int y = 0; y < 800; y++) {
            for (int x = 0; x < 1280; x++) {
                image << "0 " << "0 " << "0" << endl;
            }
        }
    }
    cout <<"check1"<<endl;
    image.close();
    ifstream img;
    int count = 1;
    for (int i = 1; i < FRAMES; i+=SPEED) {
        int n = count-1;
        string pth = "image" + to_string((n/100)%10) + to_string((n/10)%10) + to_string(n%10) + ".ppm";
        img.open(pth); //old
        n++;
        pth = "image" + to_string((n/100)%10) + to_string((n/10)%10) + to_string(n%10) + ".ppm";
        image.open(pth); //new
        cout << "check2" << endl;
        if (image.is_open() && img.is_open()) {
            image << "P3" << endl;
            image << "1280 800" << endl;
            image << "255" << endl;
            pos force; //change direction (force)
            force.x = rand()%3-2; force.y = rand()%3-2;
            vel = vel + force;
            pos new_path = path.back() + vel * SPEED; 
            path.push(new_path);
            string collect;
            img >> collect; img >> collect; img >> collect; img >> collect;
            for (int y = 0; y < 800; y++) {
                for (int x = 0; x < 1280; x++) {
                    col add; img >> add.r >> add.g >> add.b;
                    pos now; now.x = x; now.y = y;
                    int path_size = path.size();
                    for (int j = 0; j < path_size; j++) {
                        add.r = max(theme[1].r-static_cast<int>(dist(now,path.front())*THIN),add.r);
                        add.g = max(theme[1].g-static_cast<int>(dist(now,path.front())*THIN),add.g);
                        add.b = max(theme[1].b-static_cast<int>(dist(now,path.front())*THIN),add.b);
                        path.pop();
                    }
                    image << add.r << " " << add.g << " " << add.b << endl;
                }
            }
        }
        image.close();
        img.close();
        count++;
    }
    /*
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
*/
    return 0;
}
