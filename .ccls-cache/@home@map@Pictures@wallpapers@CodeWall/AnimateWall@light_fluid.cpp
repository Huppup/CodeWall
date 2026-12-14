#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include<cmath>
#include<ctime>

#define RESOLUTION_X 1920
#define RESOLUTION_Y 1080
#define G_CONST 1
#define FRAMES 6

struct color {
    int r,g,b; 
};
class light { //A light that moves a cross the screen based on the angle it should be traveling
    float x,y;
    int strength; //strength of the light
    float x_speed; float y_speed; float x_acc; float y_acc;
    float mass;
    color col;
    public:
        light(float init_x, float init_y, 
                float x_speed, float y_speed,
                int red, int green, int blue,
                float mass, int strength,
                float x_acc = 0, float y_acc = 0) {
            //initialize all parameters
            x = init_x; y = init_y;
            this->x_speed = x_speed; this->y_speed = y_speed; 
            col.r = red; col.g = green; col.b = blue;
            this->strength = strength;
            this->mass = mass;
        }
        int X() {
            return static_cast<int>(x);
        }
        int Y() {
            return static_cast<int>(y);
        }
        int STRENGTH() {
            return strength;
        }
        float MASS() {
            return mass;
        }
        void update() {
            x += x_speed;
            y += y_speed;
            x_speed += x_acc;
            y_speed += y_acc;
        }
        void C_ACC(float xacc, float yacc) { //change acceleration
            x_acc+=xacc;
            y_acc+=yacc;
        }
        void gravitate(light l) {
            float dist_2 = (x-l.X())*(x-l.X())+(y-l.Y())*(y-l.Y());//distance squared
            float angle = std::atan(((y-l.Y())/(x-l.X())));
            float force = G_CONST * mass * l.MASS() / dist_2;
            float x_force = std::cos(angle)*force;
            float y_force = std::sin(angle)*force;
            x_acc += x_force/mass;
            y_acc += y_force/mass;
            l.C_ACC((0-1)*x_force/l.MASS(),(0-1)*y_force/l.MASS());
        }
        void refresh() {
            x_acc = 0; y_acc = 0;
        }
        color COL() {
            return col;
        }
};
class fluid { //the background
    color col;
    std::vector<std::vector<color>> pixels;
    int turbulence;
    std::vector<light> lights;
    public:
        fluid(int red, int green, int blue,int turb)
                : pixels(RESOLUTION_X, std::vector<color>(RESOLUTION_Y,col)) {

            col.r = red; col.g = green; col.b = blue;
            turbulence = turb;
            for (int i = 0; i < RESOLUTION_X; i++) { //initialize plain color background
                for (int j = 0; j < RESOLUTION_Y; j++) {
                     pixels[i][j].r=col.r;
                     pixels[i][j].g=col.g;
                     pixels[i][j].b=col.b;
                }
            }
            srand(12);
            for (int i = 0; i < RESOLUTION_X; i++) {
                for (int j = 0; j < RESOLUTION_Y; j++) {
                    // //-1 or 1
                    int vert = (rand()%2+1)*2 - 3;
                    int hori = (rand()%2+1)*2 - 3;
                    int turb = rand()%(turbulence*2)-turbulence; //the change between pixels
                                                        //apply it to a random up down, left right
                    pixels[i][j].r = (pixels[std::abs(i+vert)%RESOLUTION_X][j].r 
                            + pixels[i][std::abs(j+hori)%RESOLUTION_Y].r)/2 + turb;
                    pixels[i][j].g = (pixels[std::abs(i+vert)%RESOLUTION_X][j].g
                            + pixels[i][std::abs(j+hori)%RESOLUTION_Y].g)/2 + turb;
                    pixels[i][j].b = (pixels[std::abs(i+vert)%RESOLUTION_X][j].b
                            + pixels[i][std::abs(j+hori)%RESOLUTION_Y].b)/2 + turb;

                    //make sure the colors are not out of bounds
                    pixels[i][j].r = std::max(std::min(255,pixels[i][j].r),0);
                    pixels[i][j].g = std::max(std::min(255,pixels[i][j].g),0);
                    pixels[i][j].b = std::max(std::min(255,pixels[i][j].b),0);
                }
            }
        }
        color get_pixel(int x, int y) {
            return pixels[x][y];
        }
        void add_light(light l) {
            lights.push_back(l);
        }
        void update() {
            for (int i = 0; i < lights.size(); i++) {
                lights[i].refresh();
            }
            for (int i = 0; i < RESOLUTION_X; i++) {
                for (int j = 0; j < RESOLUTION_Y; j++) {
                    // //-1 or 1
                    int vert = (rand()%2+1)*2 - 3;
                    int hori = (rand()%2+1)*2 - 3;
                    int turb = rand()%(turbulence*2)-turbulence; //the change between pixels
                                                        //apply it to a random up down, left right
                    pixels[i][j].r = (pixels[std::abs(i+vert)%RESOLUTION_X][j].r 
                            + pixels[i][std::abs(j+hori)%RESOLUTION_Y].r)/2 + turb;
                    pixels[i][j].g = (pixels[std::abs(i+vert)%RESOLUTION_X][j].g
                            + pixels[i][std::abs(j+hori)%RESOLUTION_Y].g)/2 + turb;
                    pixels[i][j].b = (pixels[std::abs(i+vert)%RESOLUTION_X][j].b
                            + pixels[i][std::abs(j+hori)%RESOLUTION_Y].b)/2 + turb;

                    //make sure the colors are not out of bounds
                    pixels[i][j].r = std::max(std::min(255,pixels[i][j].r),0);
                    pixels[i][j].g = std::max(std::min(255,pixels[i][j].g),0);
                    pixels[i][j].b = std::max(std::min(255,pixels[i][j].b),0);
                }
            }
            for (int i = 0; i < lights.size(); i++) { //draw every light at its position
                for (int j = lights[i].X() - lights[i].STRENGTH(); j < lights[i].X() + lights[i].STRENGTH(); j++) {
                    for (int k = lights[i].Y() - lights[i].STRENGTH(); k < lights[i].Y() + lights[i].STRENGTH(); k++) {
                        if (j >= 0 && j <= RESOLUTION_X && k >= 0 && k <= RESOLUTION_Y) {
                            float xdiff = (lights[i].STRENGTH() - (j - lights[i].X()));
                            float ydiff = (lights[i].STRENGTH() - (j - lights[i].Y()));
                            float stre = (xdiff*xdiff + ydiff*ydiff) / (lights[i].STRENGTH()*lights[i].STRENGTH());
                            pixels[j][k].r = std::max(static_cast<int>(lights[i].COL().r*stre),pixels[i][j].r);
                            pixels[j][k].g = std::max(static_cast<int>(lights[i].COL().g*stre),pixels[i][j].g);
                            pixels[j][k].b = std::max(static_cast<int>(lights[i].COL().b*stre),pixels[i][j].b);
                        }
                    }
                }
            }
            //send them on their trajectories
            for (int i = 0; i < lights.size(); i++) {
                lights[i].update();
            }
            //apply gravity
            for (int i = 0; i < lights.size(); i++) {
                for (int j = i+1; j < lights.size(); j++) {
                    lights[i].gravitate(lights[j]);
                }
            }
        }
};
void write_ppm(fluid f, std::string id) {
    std::ofstream image; 
    std::string s = "light_fluid_images/fluid" + id + ".ppm";
    image.open(s);
    if (image.is_open()) {
        image << "P3" << std::endl;
        image << RESOLUTION_X << " " << RESOLUTION_Y << std::endl;
        image << "255" << std::endl;
        for (int i = 0; i < RESOLUTION_X; i++) {
            for (int j = 0; j < RESOLUTION_Y; j++) {
                color pixel = f.get_pixel(i,j);
                image << pixel.r << " " << pixel.g << " " << pixel.b << std::endl;
            }
        }
    }
    image.close();
}
int main() {
    fluid fluid1 = fluid(20,20,20,30);
    light l1 = light(500,500,1,1,250,0,0,1,50);
    light l2 = light(500,1000,-1,3,0,250,0,1,50);
    light l3 = light(200,1500,-6,4,0,0,250,1,50);
    fluid1.add_light(l1);
    fluid1.add_light(l2);
    fluid1.add_light(l3);
    for (int i = 0; i < FRAMES; i++) {
        fluid1.update();
        write_ppm(fluid1,std::to_string(i));
        std::cout << "frame " << (i+1) << "/" << FRAMES << " complete" << std::endl;
    }
    return 0;
}
