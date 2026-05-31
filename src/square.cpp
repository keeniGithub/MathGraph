#include <iostream>
#include <fstream>

int main() {
    std::ofstream fout("./texture/square.ppm");
    
    const int IMAGE_WIDTH = 256, IMAGE_HEIGHT = 256;

    fout<<"P3\n"<<IMAGE_WIDTH<<' '<<IMAGE_HEIGHT<<"\n255\n";

    int size = 200;
    int posStart = (IMAGE_WIDTH - size) / 2;
    int posEnd = posStart + size;

    for(int j = IMAGE_HEIGHT-1; j >= 0; --j){
        for(int i = 0; i < IMAGE_WIDTH; i++){
            bool inSquare = (i >= posStart && i < posEnd) && (j >= posStart && j < posEnd);
            
            int ir = inSquare ? 255 : 0;
            int ig = inSquare ? 255 : 0;
            int ib = inSquare ? 255 : 0;

            if(i > 0) fout << " ";
            fout<<ir<<" "<<ig<<" "<<ib;
        }
        fout<<"\n";
    }

    fout.close();
}