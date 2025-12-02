#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <png.h>
#include <unistd.h>
#include <queue>

using namespace std;
struct rgb {
    int r = -1;
    int g = -1;
    int b = -1;
};
struct pos {
    int x;
    int y;
    int px;
    int py;
};
int dx[4] = {1,-1,0,0};
int dy[4] = {0,0,1,-1};
void draw(rgb** a, queue<pos> q, int rd, int gd, int bd) {   
    srand(time(0));
    int siz = q.size();
    for (int i = 0; i < siz; i++) {
        if (a[q.front().y][q.front().x].r == -1) {
            rd = rand()%3-1;
            gd = rand()%3-1;
            bd = rand()%3-1;
            for (int o = 0; o < 4; o++) {
                pos temp;
                temp.x = q.front().x + dx[o];
                temp.px = q.front().x;
                //cout << temp.x << " ";
                temp.y = q.front().y + dy[o];
                temp.py = q.front().y;
                if (temp.x < 1280 && temp.x > -1 && temp.y > -1 && temp.y < 800) {
                    a[q.front().y][q.front().x].r = abs(a[q.front().py][q.front().px].r + rd)%256;
                    a[q.front().y][q.front().x].g = abs(a[q.front().py][q.front().px].g + gd)%256;
                    a[q.front().y][q.front().x].b = abs(a[q.front().py][q.front().px].b + bd)%256;
                    q.push(temp);
                }
            }
        }
        q.pop();
    }
    if (siz > 0) {
        draw(a,q,rd,gd,bd);
    }
}
int main() {
    ofstream image;
    image.open("image0.ppm");
    rgb** arr = new rgb*[800];
    for (int i = 0; i < 800; i++) {
        arr[i] = new rgb[1280];
    }
    srand(time(0));
    int r1 = rand()%256;
    int b1 = rand()%256;
    int g1 = rand()%256;
    arr[400][640].r = r1;
    arr[400][640].g = g1;
    arr[400][640].b = b1;
    queue<pos> q;
    pos temp;
    temp.x = 640;
    temp.y = 400;
    pos tem;
    tem.x = 641;
    tem.y = 400;
    tem.px = 640;
    tem.py = 400;
    q.push(tem);
    q.push(temp);
    draw(arr,q,rand()%3-1,rand()%3-1,rand()%3-1);
    if (image.is_open()) {
        image << "P3" << endl;
        image << "1280 800" << endl;
        image << "255" << endl;
        for (int i = 0; i < 800; i++) {
            for (int j = 0; j < 1280; j++) {
                image << arr[i][j].r << " " << arr[i][j].g << " " << arr[i][j].b << endl;
            }
        }
    }
    
    image.close();

    return 0;
}
