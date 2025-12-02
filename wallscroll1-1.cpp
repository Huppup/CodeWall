#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <png.h>
#include <unistd.h>


using namespace std;
int main() {
    for (int i = 1; i <= 10; i++) {
        
    ofstream image;
    string s = "image" + to_string(i) + ".ppm";
    image.open(s);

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
        cout << r1 << " " << g1 << " " << b1 << endl;
        cout << r2 << " " << g2 << " " << b2 << endl;
        for (int y = 0; y < 800; y++) {
            for (int x = 0; x < 1280; x++) {
                float red = min(r1,r2) + ((abs(r1-r2)/1280.0) * x);
                float green = min(g1,g2) + ((abs(g1-g2)/1280.0) * x);
                float blue = min(b1,b2) + ((abs(b1-b2)/1280.0) * x);
                image << static_cast<int>(red) <<  " " << static_cast<int>(green) << " " << static_cast<int>(blue) << endl;
                
            }
        }
    }

    image.close();
    }
    return 0;
}
