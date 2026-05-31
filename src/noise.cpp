#include <iostream>
#include <fstream>
#include <cstdlib>

int main() {
    std::ofstream fout("./texture/noise.ppm");
    srand(time(NULL));
    
    const int IMAGE_WIDTH = 256, IMAGE_HEIGHT = 256;

    fout<<"P3\n"<<IMAGE_WIDTH<<' '<<IMAGE_HEIGHT<<"\n255\n";

    for(int j = IMAGE_HEIGHT-1; j >= 0; --j){
        for(int i = 0; i < IMAGE_WIDTH; i++){
            int r = rand() % 255;
            int g = rand() % 255;
            int b = rand() % 255;

            int ir = static_cast<int>(r);
            int ig = static_cast<int>(g);
            int ib = static_cast<int>(b);

            fout<<ir<<' '<<ig<<' '<<ib<<"\n";
        }
    }

    fout.close();
}