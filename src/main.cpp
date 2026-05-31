#include <iostream>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <sstream>
#include <string>
#include <InSDL.hpp>

#define DEFINE_FUNC(expr) \
    auto function = [](double x) { return expr; }; \
    string func_name = "y = " #expr;

using namespace std;

int main() {
    app myapp;

    int window_width = 768;
    int window_height = 768;

    myapp.init(window_width, window_height, "Math Graph");
    texture icon(myapp.Render, "icon.ico");
    myapp.setIcon(icon);

    // FUNCTION ⬇⬇⬇
    DEFINE_FUNC(pow(x * 0.5, 2));

    const double x_scale = 3.0;
    const double y_scale = 3.0;
    const double tick_math_step = 10.0;
    const int tick_size = 12;
    const int axis_thickness = 3;
    const int curve_thickness = 4;
    const int label_char_width = 10;
    const int label_height = 18;
    const int label_gap = 6;
    const int title_char_width = 12;
    const int title_height = 28;
    const int tooltip_char_width = 10;
    const int tooltip_height = 28;
    const int tooltip_padding_x = 10;
    const int tooltip_padding_y = 5;
    const int samples_per_pixel = 16;

    auto format_axis_value = [](double value) {
        ostringstream ss;
        if (fabs(value - round(value)) < 0.001) {
            ss << static_cast<int>(round(value));
        } else {
            ss << fixed << setprecision(1) << value;
        }
        return ss.str();
    };

    auto clamp_to_window = [](int value, int low, int high) {
        return min(max(value, low), high);
    };

    auto draw_filled_rect = [&](int x, int y, int w, int h) {
        SDL_FRect area = {
            static_cast<float>(x),
            static_cast<float>(y),
            static_cast<float>(w),
            static_cast<float>(h)
        };
        SDL_RenderFillRect(myapp.Render, &area);
    };

    auto draw_thick_line = [&](float x1, float y1, float x2, float y2, int thickness) {
        if (fabs(y1 - y2) < 0.001f) {
            int x = static_cast<int>(floor(min(x1, x2)));
            int y = static_cast<int>(round(y1)) - thickness / 2;
            int w = static_cast<int>(ceil(fabs(x2 - x1))) + 1;
            draw_filled_rect(x, y, w, thickness);
            return;
        }

        if (fabs(x1 - x2) < 0.001f) {
            int x = static_cast<int>(round(x1)) - thickness / 2;
            int y = static_cast<int>(floor(min(y1, y2)));
            int h = static_cast<int>(ceil(fabs(y2 - y1))) + 1;
            draw_filled_rect(x, y, thickness, h);
            return;
        }

        int radius = max(0, thickness / 2);
        for (int offset = -radius; offset <= radius; ++offset) {
            SDL_RenderLine(myapp.Render, x1, y1 + static_cast<float>(offset),
                           x2, y2 + static_cast<float>(offset));
        }
    };

    int text_width = static_cast<int>(func_name.length()) * title_char_width;
    rect func(myapp, 8, 8, text_width, title_height);
    text funcText(myapp.Render, func_name.c_str(), myapp.font);

    rect labelRect(myapp, 0, 0, 0, 0);
    text labelText(myapp.Render, "0", myapp.font);

    rect tooltip(myapp, 0, 0, 0, 0);
    rect tooltipTextRect(myapp, 0, 0, 0, 0);
    text tooltipText(myapp.Render, " ", myapp.font, 0, 0, 0);

    auto draw_axis_label = [&](const string& label, int x, int y, bool vertical = false) {
        int w = max(label_char_width, static_cast<int>(label.length()) * label_char_width);
        int h = label_height;

        labelText.setText(label);

        if (!vertical) {
            x = clamp_to_window(x, 0, max(0, window_width - w));
            y = clamp_to_window(y, 0, max(0, window_height - h));
            labelRect.setRect(x, y, w, h);
            labelRect.fillText(&labelText);
            return;
        }

        int visible_x = clamp_to_window(x - h / 2, 0, max(0, window_width - h));
        int visible_y = clamp_to_window(y, 0, max(0, window_height - w));
        float center_x = static_cast<float>(visible_x) + h / 2.0f;
        float center_y = static_cast<float>(visible_y) + w / 2.0f;

        SDL_FRect labelArea = {
            center_x - w / 2.0f,
            center_y - h / 2.0f,
            static_cast<float>(w),
            static_cast<float>(h)
        };
        SDL_RenderTextureRotated(myapp.Render, labelText.get().texture, nullptr, &labelArea, 90.0, nullptr, SDL_FLIP_NONE);
    };

    auto draw_graph = [&]() {
        int center_x = window_width / 2;
        int center_y = window_height / 2;
        int x_tick_pixels = max(1, static_cast<int>(round(tick_math_step * x_scale)));
        int y_tick_pixels = max(1, static_cast<int>(round(tick_math_step * y_scale)));

        SDL_SetRenderDrawColor(myapp.Render, 255, 255, 255, 255);
        draw_thick_line(0.0f, static_cast<float>(center_y),
                        static_cast<float>(window_width), static_cast<float>(center_y),
                        axis_thickness);
        draw_thick_line(static_cast<float>(center_x), 0.0f,
                        static_cast<float>(center_x), static_cast<float>(window_height),
                        axis_thickness);

        int max_positive_x_tick = (window_width - 1 - center_x) / x_tick_pixels;
        int max_negative_x_tick = center_x / x_tick_pixels;
        for (int tick = -max_negative_x_tick; tick <= max_positive_x_tick; ++tick) {
            int x = center_x + tick * x_tick_pixels;
            draw_thick_line(static_cast<float>(x), static_cast<float>(center_y - tick_size),
                            static_cast<float>(x), static_cast<float>(center_y + tick_size),
                            axis_thickness);

            if (tick != 0) {
                double value = tick * tick_math_step;
                draw_axis_label(format_axis_value(value), x, center_y + tick_size + label_gap, true);
            }
        }

        int max_positive_y_tick = center_y / y_tick_pixels;
        int max_negative_y_tick = (window_height - 1 - center_y) / y_tick_pixels;
        for (int tick = -max_negative_y_tick; tick <= max_positive_y_tick; ++tick) {
            int y = center_y - tick * y_tick_pixels;
            draw_thick_line(static_cast<float>(center_x - tick_size), static_cast<float>(y),
                            static_cast<float>(center_x + tick_size), static_cast<float>(y),
                            axis_thickness);

            if (tick != 0) {
                double value = tick * tick_math_step;
                draw_axis_label(format_axis_value(value), center_x + tick_size + label_gap,
                                y - label_height / 2);
            }
        }

        SDL_SetRenderDrawColor(myapp.Render, 0, 255, 0, 255);
        for (int i = 0; i < window_width; ++i) {
            double min_screen_y = numeric_limits<double>::infinity();
            double max_screen_y = -numeric_limits<double>::infinity();

            for (int sample = 0; sample <= samples_per_pixel; ++sample) {
                double part = static_cast<double>(sample) / samples_per_pixel;
                double pixel_x = static_cast<double>(i - center_x) + part;
                double math_x = pixel_x / x_scale;
                double math_y = function(math_x);

                if (!isfinite(math_y)) {
                    continue;
                }

                double screen_y = center_y - math_y * y_scale;
                min_screen_y = min(min_screen_y, screen_y);
                max_screen_y = max(max_screen_y, screen_y);
            }

            if (!isfinite(min_screen_y) || !isfinite(max_screen_y)) {
                continue;
            }

            if (max_screen_y < 0.0 || min_screen_y > window_height - 1) {
                continue;
            }

            int x = clamp_to_window(i - curve_thickness / 2, 0, window_width - 1);
            int y1 = clamp_to_window(static_cast<int>(floor(min_screen_y)) - curve_thickness / 2,
                                     0, window_height - 1);
            int y2 = clamp_to_window(static_cast<int>(ceil(max_screen_y)) + curve_thickness / 2,
                                     0, window_height - 1);
            int w = min(curve_thickness, window_width - x);
            int h = max(curve_thickness, y2 - y1 + 1);
            draw_filled_rect(x, y1, w, h);
        }
    };

    while (!myapp.quit) {
        handleEvent(myapp);
        SDL_GetWindowSize(myapp.Window, &window_width, &window_height);

        myapp.fill(0, 0, 0);

        draw_graph();
        func.fillText(&funcText);

        float mouseX, mouseY;
        SDL_GetMouseState(&mouseX, &mouseY);
        int pixel_x = static_cast<int>(round(mouseX));
        int screen_y = static_cast<int>(round(mouseY));
        int center_x = window_width / 2;
        int center_y = window_height / 2;

        bool mouse_inside = pixel_x >= 0 && pixel_x < window_width &&
                            screen_y >= 0 && screen_y < window_height;
        bool show_tooltip = false;
        double math_x = 0.0;
        double math_y = 0.0;

        if (mouse_inside) {
            math_x = static_cast<double>(pixel_x - center_x) / x_scale;
            math_y = function(math_x);

            if (isfinite(math_y)) {
                double curve_screen_y = center_y - math_y * y_scale;
                show_tooltip = fabs(static_cast<double>(screen_y) - curve_screen_y) <= 8.0;
            }
        }

        if (show_tooltip) {
            ostringstream ss;
            ss << fixed << setprecision(2) << "x: " << math_x << " y: " << math_y;
            string coords = ss.str();

            int tooltip_width = static_cast<int>(coords.length()) * tooltip_char_width + tooltip_padding_x * 2;
            int tooltip_x = min(max(pixel_x + 12, 0), max(0, window_width - tooltip_width));
            int tooltip_y = max(screen_y - tooltip_height - 12, 0);

            tooltip.setRect(tooltip_x, tooltip_y, tooltip_width, tooltip_height);
            tooltip.fill(255, 255, 255);

            SDL_FRect border = {
                static_cast<float>(tooltip_x),
                static_cast<float>(tooltip_y),
                static_cast<float>(tooltip_width),
                static_cast<float>(tooltip_height)
            };
            SDL_SetRenderDrawColor(myapp.Render, 0, 0, 0, 255);
            SDL_RenderRect(myapp.Render, &border);

            tooltipText.setText(coords);
            tooltipTextRect.setRect(tooltip_x + tooltip_padding_x, tooltip_y + tooltip_padding_y,
                                    tooltip_width - tooltip_padding_x * 2,
                                    tooltip_height - tooltip_padding_y * 2);
            tooltipTextRect.fillText(&tooltipText);
        }

        myapp.update();
    }

    myapp.exit();
    return 0;
}
