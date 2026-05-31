#include <iostream>
#include <fstream>

int main() {
    std::ofstream fout("./texture/palitra.ppm");
    
    const int IMAGE_WIDTH = 256, IMAGE_HEIGHT = 256;

    fout<<"P3\n"<<IMAGE_WIDTH<<' '<<IMAGE_HEIGHT<<"\n255\n";

    for(int j = IMAGE_HEIGHT-1; j >= 0; --j){
        for(int i = 0; i < IMAGE_WIDTH; i++){
            auto r = 0;
            auto g = 0.53;
            auto b = 0.6;

            int ir = static_cast<int>(255*r);
            int ig = static_cast<int>(255*g);
            int ib = static_cast<int>(255*b);

            fout<<ir<<' '<<ig<<' '<<ib<<"\n";
        }
    }

    fout.close();
}