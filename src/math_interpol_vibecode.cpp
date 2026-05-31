#include <iostream>
#include <fstream>
#include <cmath>
#include <limits>

int main() {
    std::ofstream fout("./texture/math_graphic.ppm");
    
    const int IMAGE_WIDTH = 256, IMAGE_HEIGHT = 256;

    fout<<"P3\n"<<IMAGE_WIDTH<<' '<<IMAGE_HEIGHT<<"\n255\n";

    const int size = 4;
    const int graphX = (IMAGE_WIDTH - size) / 2;
    const int graphY = (IMAGE_HEIGHT - size) / 2;

    // === Завайбкожено ===
    const int grid_step = 20;
    const int tick_size = 5;
    const int center_x = IMAGE_WIDTH / 2;
    const int center_y = IMAGE_HEIGHT / 2;
    // ==================

    // Меняй только это выражение: здесь задается функция y = f(x).
    auto function = [](double x) { return x * x; };

    // Масштаб осей: подстрой, если график слишком маленький/большой.
    const double xWorldPerPixel = 0.08;
    const double yPixelsPerWorld = 32.0;
    const double lineThickness = 0.9;
    const int samplesPerPixel = 8;

    for(int j = IMAGE_HEIGHT-1; j >= 0; --j){ // j - y
        for(int i = 0; i < IMAGE_WIDTH; i++){ // i - x
            bool inX = (i >= graphX && i < graphX + size);
            bool inY = (j >= graphY && j < graphY + size);

            int x = i - center_x;
            int y = j - center_y;

            bool inFunc = false;
            const double screenX0 = static_cast<double>(x - 1);
            const double screenX1 = static_cast<double>(x);
            const double worldX0 = screenX0 * xWorldPerPixel;
            const double worldX1 = screenX1 * xWorldPerPixel;

            double minCurveY = std::numeric_limits<double>::infinity();
            double maxCurveY = -std::numeric_limits<double>::infinity();
            bool hasSample = false;

            for (int s = 0; s <= samplesPerPixel; ++s) {
                const double t = static_cast<double>(s) / samplesPerPixel;
                const double worldX = worldX0 + (worldX1 - worldX0) * t;
                const double worldY = function(worldX);

                if (std::isfinite(worldY)) {
                    const double curveY = worldY * yPixelsPerWorld;
                    minCurveY = std::fmin(minCurveY, curveY);
                    maxCurveY = std::fmax(maxCurveY, curveY);
                    hasSample = true;
                }
            }

            if (hasSample) {
                inFunc = (static_cast<double>(y) >= minCurveY - lineThickness) &&
                         (static_cast<double>(y) <= maxCurveY + lineThickness);
            }
            
            // === Завайбкожено ===
            bool on_x_axis = (j == center_y);
            bool on_y_axis = (i == center_x);
            
            bool x_axis_tick = (i % grid_step == 0) && 
                              (j >= center_y - tick_size && j <= center_y + tick_size);
            bool y_axis_tick = (j % grid_step == 0) && 
                              (i >= center_x - tick_size && i <= center_x + tick_size);
            // ==================

            int ir = (inY || inX || on_x_axis || on_y_axis || x_axis_tick || y_axis_tick) ? 255 : 0;
            int ig = (inY || inX || on_x_axis || on_y_axis || x_axis_tick || y_axis_tick || inFunc) ? 255 : 0;
            int ib = (inY || inX || on_x_axis || on_y_axis || x_axis_tick || y_axis_tick) ? 255 : 0;

            fout<<ir<<' '<<ig<<' '<<ib<<"\n";
        }  
    }

    fout.close();
}