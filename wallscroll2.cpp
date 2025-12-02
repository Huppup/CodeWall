#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <png.h>
#include <unistd.h>


using namespace std;
int main() {
    ofstream image;
    image.open("image0.ppm");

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
        cout << r1 << " " << g1 << " " << b1 << endl;
        cout << r2 << " " << g2 << " " << b2 << endl;
        cout << r3 << " " << g3 << " " << b3 << endl;
        for (int y = 0; y < 800; y++) {
            for (int x = 0; x < 1280; x++) {
                float red = abs((min(r1,r2) + ((r1-r2)/640.0) * x) + (y*(r3/400.0)));
                float green = abs((min(g1,g2) + ((g1-g2)/640.0) * x) + (y*(g3/400.0)));
                float blue = abs((min(b1,b2) + ((b1-b2)/640.0) * x) + (y*(b3/400.0)));
                image << static_cast<int>(red)%256 <<  " " << static_cast<int>(green)%256 << " " << static_cast<int>(blue)%256 << endl;
                
            }
        }
    }

    image.close();

    return 0;
}
