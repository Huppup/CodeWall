#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <png.h>
#include <unistd.h>

#define FRAMES 63

using namespace std;
int main() {
    ofstream image;
    image.open("image000.ppm");
    srand(time(0));
    if (image.is_open()) {
        image << "P3" << endl;
        image << "1280 800" << endl;
        image << "255" << endl;
        int r1 = rand()%256;
        int g1 = rand()%256;
        int b1 = rand()%256;
        int r2 = rand()%256;
        int g2 = rand()%256;
        int b2 = rand()%256;
        int r3 = rand()%256;
        int g3 = rand()%256;
        int b3 = rand()%256;
        float red = min(r1,r2);
        float green = min(g1,g2);
        float blue = min(b1,b2);
        cout << r1 << " " << g1 << " " << b1 << endl;
        cout << r2 << " " << g2 << " " << b2 << endl;
        cout << r3 << " " << g3 << " " << b3 << endl;
        int redfac,greenfac,bluefac = 1;
        for (int y = 0; y < 800; y++) {
            for (int x = 0; x < 1280; x++) {
                float tred = red + (((r1-r2)/640.0)*x + (y*(r3/400.0)))*redfac;
                if (tred > 255 || tred < 0) {
                    redfac *= -1;
                    red = red + (((r1-r2)/640.0)*x + (y*(r3/400.0)))*redfac;
                } else {
                    red = tred;
                }
                float tgreen = green + (((g1-g2)/640.0)*x + (y*(g3/400.0)))*greenfac;
                if (tgreen > 255 || tgreen < 0) {
                    greenfac *= -1;
                    green = green + (((g1-g2)/640.0)*x + (y*(g3/400.0)))*greenfac;
                } else {
                    green = tgreen;
                }
                float tblue = blue + (((b1-b2)/640.0)*x + (y*(b3/400.0)))*bluefac;
                if (tblue > 255 || tblue < 0) {
                    bluefac *= -1;
                    blue = blue + (((b1-b2)/640.0)*x + (y*(b3/400.0)))*bluefac;
                } else {
                    blue = tblue;
                }
                //float green = abs((min(g1,g2) + ((g1-g2)/640.0) * x) + (y*(g3/400.0)));
                //float blue = abs((min(b1,b2) + ((b1-b2)/640.0) * x) + (y*(b3/400.0)));
                image << static_cast<int>(red) <<  " " << static_cast<int>(green) << " " << static_cast<int>(blue) << endl;
                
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
                    image << (r+4)%256 << " " << (g+4)%256 << " " << (b+4)%256 << endl;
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
