#include <iostream>
#include <fstream>

int main() {
    std::ofstream fout("./texture/gradient.ppm");
    
    const int IMAGE_WIDTH = 256, IMAGE_HEIGHT = 256;

    fout<<"P3\n"<<IMAGE_WIDTH<<' '<<IMAGE_HEIGHT<<"\n255\n";

    // новый канал = начальный + (конечный - начальный) * t(прогресс от-до, 0-1)
    for(int j = IMAGE_HEIGHT-1; j >= 0; --j){
        for(int i = 0; i < IMAGE_WIDTH; i++){
            auto t = double(i) / (IMAGE_WIDTH-1);

            int ir = static_cast<int>(255+(71-255)*t);
            int ig = static_cast<int>(71+(255-71)*t);
            int ib = static_cast<int>(71+(175-71)*t);

            fout<<ir<<' '<<ig<<' '<<ib<<"\n";
        }
    }

    fout.close();
}