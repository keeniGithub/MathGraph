#include <iostream>
#include <fstream>
#include <cstdlib>

int main() {
    std::ofstream fout("./texture/string.ppm");
    srand(time(NULL));
    
    const int IMAGE_WIDTH = 256, IMAGE_HEIGHT = 256;

    fout<<"P3\n"<<IMAGE_WIDTH<<' '<<IMAGE_HEIGHT<<"\n255\n";

    bool invert = true;
    int counter = 0;

    for(int j = IMAGE_HEIGHT-1; j >= 0; --j){
        for(int i = 0; i < IMAGE_WIDTH; i++){
            int ir = static_cast<int>(invert ? 255 : 50);
            int ig = static_cast<int>(invert ? 255 : 50);
            int ib = static_cast<int>(invert ? 255 : 50);

            fout<<ir<<' '<<ig<<' '<<ib<<"\n";
        }
        counter += 1;
        if (counter % 10 == 0) {
            invert = !invert;
        }
        
    }

    fout.close();
}