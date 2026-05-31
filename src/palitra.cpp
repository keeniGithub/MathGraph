#include <iostream>
#include <fstream>

int main() {
    std::ofstream fout("./texture/palitra.ppm");
    
    const int IMAGE_WIDTH = 256, IMAGE_HEIGHT = 256;

    fout<<"P3\n"<<IMAGE_WIDTH<<' '<<IMAGE_HEIGHT<<"\n255\n";

    for(int j = IMAGE_HEIGHT-1; j >= 0; --j){
        for(int i = 0; i < IMAGE_WIDTH; i++){
            auto r = double(i) / (IMAGE_WIDTH-1);
            auto g = double(j) / (IMAGE_HEIGHT-1);
            auto b = 0;

            int ir = static_cast<int>(255.999*r);
            int ig = static_cast<int>(255.999*g);
            int ib = static_cast<int>(255.999*b);

            fout<<ir<<' '<<ig<<' '<<ib<<"\n";
        }
    }

    fout.close();
}