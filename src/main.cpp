#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <expression_parser.hpp>
#include <InSDL.hpp>

using namespace std;

static string trim_copy(const string& value) {
    size_t start = 0;
    while (start < value.size() && isspace(static_cast<unsigned char>(value[start]))) {
        ++start;
    }

    size_t end = value.size();
    while (end > start && isspace(static_cast<unsigned char>(value[end - 1]))) {
        --end;
    }

    return value.substr(start, end - start);
}

int main() {
    app myapp;

    int window_width = 768;
    int window_height = 768;

    myapp.init(window_width, window_height, "Math Graph");
    texture icon(myapp.Render, "icon.ico");
    myapp.setIcon(icon);

    string accepted_expression = "sin(x * 0.1) * 20.0";
    string input_buffer = accepted_expression;
    auto function_root = ExpressionParser(accepted_expression).parse();
    bool input_active = false;
    bool input_error = false;
    const string error_message = "Invalid input";

    const double x_scale = 3.0;
    const double y_scale = 3.0;
    const double tick_math_step = 10.0;
    const int tick_size = 12;
    const int axis_thickness = 3;
    const int curve_thickness = 4;
    const int label_char_width = 10;
    const int label_height = 18;
    const int label_gap = 6;
    const int input_char_width = 10;
    const int input_height = 34;
    const int input_padding_x = 10;
    const int input_padding_y = 7;
    const int button_width = 58;
    const int button_height = 34;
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

    auto eval_function = [&](double x) {
        return function_root->eval(x);
    };

    rect drawRect(myapp, 0, 0, 0, 0);
    auto draw_filled_rect = [&](int x, int y, int w, int h, int r, int g, int b) {
        drawRect.setRect(x, y, w, h);
        drawRect.fill(r, g, b);
    };

    auto draw_rect_outline = [&](int x, int y, int w, int h, int r, int g, int b) {
        draw_filled_rect(x, y, w, 1, r, g, b);
        draw_filled_rect(x, y + h - 1, w, 1, r, g, b);
        draw_filled_rect(x, y, 1, h, r, g, b);
        draw_filled_rect(x + w - 1, y, 1, h, r, g, b);
    };

    auto draw_thick_line = [&](float x1, float y1, float x2, float y2, int thickness, int r, int g, int b) {
        if (fabs(y1 - y2) < 0.001f) {
            int x = static_cast<int>(floor(min(x1, x2)));
            int y = static_cast<int>(round(y1)) - thickness / 2;
            int w = static_cast<int>(ceil(fabs(x2 - x1))) + 1;
            draw_filled_rect(x, y, w, thickness, r, g, b);
            return;
        }

        if (fabs(x1 - x2) < 0.001f) {
            int x = static_cast<int>(round(x1)) - thickness / 2;
            int y = static_cast<int>(floor(min(y1, y2)));
            int h = static_cast<int>(ceil(fabs(y2 - y1))) + 1;
            draw_filled_rect(x, y, thickness, h, r, g, b);
            return;
        }

        SDL_SetRenderDrawColor(myapp.Render, r, g, b, 255);
        int radius = max(0, thickness / 2);
        for (int offset = -radius; offset <= radius; ++offset) {
            SDL_RenderLine(myapp.Render, x1, y1 + static_cast<float>(offset),
                           x2, y2 + static_cast<float>(offset));
        }
    };

    auto apply_function = [&]() {
        string expression = trim_copy(input_buffer);
        if (expression.empty()) {
            input_error = true;
            return;
        }

        try {
            auto parsed = ExpressionParser(expression).parse();
            parsed->eval(0.0);
            function_root = parsed;
            accepted_expression = expression;
            input_buffer = expression;
            input_error = false;
            input_active = false;
            SDL_StopTextInput(myapp.Window);
        } catch (...) {
            input_error = true;
        }
    };

    rect inputBox(myapp, 8, 8, 0, input_height);
    rect inputTextRect(myapp, 0, 0, 0, 0);
    rect redrawButton(myapp, 0, 8, button_width, button_height);
    rect buttonTextRect(myapp, 0, 0, 0, 0);
    rect errorTextRect(myapp, 8, 46, 0, 20);
    text inputText(myapp.Render, " ", myapp.font);
    text buttonText(myapp.Render, "OK", myapp.font, 0, 0, 0);
    text errorText(myapp.Render, error_message, myapp.font, 255, 70, 70);

    rect labelRect(myapp, 0, 0, 0, 0);
    text labelText(myapp.Render, "0", myapp.font);

    rect tooltip(myapp, 0, 0, 0, 0);
    rect tooltipTextRect(myapp, 0, 0, 0, 0);
    text tooltipText(myapp.Render, " ", myapp.font, 0, 0, 0);

    myapp.bindMouseButton(SDL_BUTTON_LEFT, [&]() {
        if (inputBox.onHover()) {
            input_active = true;
            input_error = false;
            input_buffer.clear();
            SDL_StartTextInput(myapp.Window);
        } else if (redrawButton.onHover()) {
            apply_function();
        }
    });

    myapp.bindTextInput([&](string entered) {
        if (input_active) {
            input_buffer += entered;
            input_error = false;
        }
    });

    myapp.bindKey(SDL_SCANCODE_RETURN, [&]() {
        if (input_active) {
            apply_function();
        }
    });
    myapp.bindKey(SDL_SCANCODE_KP_ENTER, [&]() {
        if (input_active) {
            apply_function();
        }
    });
    myapp.bindKey(SDL_SCANCODE_BACKSPACE, [&]() {
        if (input_active && !input_buffer.empty()) {
            input_buffer.pop_back();
            input_error = false;
        }
    });
    myapp.bindKey(SDL_SCANCODE_ESCAPE, [&]() {
        input_active = false;
        input_error = false;
        input_buffer = accepted_expression;
        SDL_StopTextInput(myapp.Window);
    });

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

        for (int i = 0; i < window_width; ++i) {
            double min_screen_y = numeric_limits<double>::infinity();
            double max_screen_y = -numeric_limits<double>::infinity();

            for (int sample = 0; sample <= samples_per_pixel; ++sample) {
                double part = static_cast<double>(sample) / samples_per_pixel;
                double pixel_x = static_cast<double>(i - center_x) + part;
                double math_x = pixel_x / x_scale;
                double math_y = eval_function(math_x);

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
            draw_filled_rect(x, y1, w, h, 0, 255, 0);
        }

        draw_thick_line(0.0f, static_cast<float>(center_y),
                        static_cast<float>(window_width), static_cast<float>(center_y),
                        axis_thickness, 255, 255, 255);
        draw_thick_line(static_cast<float>(center_x), 0.0f,
                        static_cast<float>(center_x), static_cast<float>(window_height),
                        axis_thickness, 255, 255, 255);

        int max_positive_x_tick = (window_width - 1 - center_x) / x_tick_pixels;
        int max_negative_x_tick = center_x / x_tick_pixels;
        for (int tick = -max_negative_x_tick; tick <= max_positive_x_tick; ++tick) {
            int x = center_x + tick * x_tick_pixels;
            draw_thick_line(static_cast<float>(x), static_cast<float>(center_y - tick_size),
                            static_cast<float>(x), static_cast<float>(center_y + tick_size),
                            axis_thickness, 255, 255, 255);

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
                            axis_thickness, 255, 255, 255);

            if (tick != 0) {
                double value = tick * tick_math_step;
                draw_axis_label(format_axis_value(value), center_x + tick_size + label_gap,
                                y - label_height / 2);
            }
        }
    };

    auto draw_input = [&]() {
        const int preferred_input_width = 260;
        int available_input_width = max(120, window_width - button_width - 30);
        int input_width = min(preferred_input_width, available_input_width);
        int button_x = 8 + input_width + 8;

        inputBox.setRect(8, 8, input_width, input_height);
        redrawButton.setRect(button_x, 8, button_width, button_height);

        inputBox.fill(input_active ? 36 : 18, input_active ? 46 : 26, input_active ? 58 : 34);
        draw_rect_outline(8, 8, input_width, input_height,
                          input_error ? 255 : 130,
                          input_error ? 70 : 160,
                          input_error ? 70 : 190);

        redrawButton.fill(235, 235, 235);
        draw_rect_outline(button_x, 8, button_width, button_height, 35, 35, 35);

        string visible_input = "y = " + (input_active ? input_buffer : accepted_expression);
        if (input_active) {
            visible_input += "_";
        }

        int max_chars = max(1, (input_width - input_padding_x * 2) / input_char_width);
        if (static_cast<int>(visible_input.size()) > max_chars) {
            visible_input = visible_input.substr(visible_input.size() - max_chars + 2);
            visible_input = ".." + visible_input;
        }

        inputText.setText(visible_input.empty() ? " " : visible_input);
        int visible_text_width = max(input_char_width, static_cast<int>(visible_input.size()) * input_char_width);
        inputTextRect.setRect(8 + input_padding_x, 8 + input_padding_y,
                              min(visible_text_width, input_width - input_padding_x * 2),
                              input_height - input_padding_y * 2);
        inputTextRect.fillText(&inputText);

        buttonTextRect.setRect(button_x + 14, 8 + 7, button_width - 28, button_height - 14);
        buttonTextRect.fillText(&buttonText);

        if (input_error) {
            int error_width = static_cast<int>(error_message.length()) * input_char_width;
            errorTextRect.setRect(8, 48, error_width, 20);
            errorTextRect.fillText(&errorText);
        }
    };

    while (!myapp.quit) {
        handleEvent(myapp);
        SDL_GetWindowSize(myapp.Window, &window_width, &window_height);

        myapp.fill(0, 0, 0);

        draw_graph();
        draw_input();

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
            math_y = eval_function(math_x);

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
            draw_rect_outline(tooltip_x, tooltip_y, tooltip_width, tooltip_height, 0, 0, 0);

            tooltipText.setText(coords);
            tooltipTextRect.setRect(tooltip_x + tooltip_padding_x, tooltip_y + tooltip_padding_y,
                                    tooltip_width - tooltip_padding_x * 2,
                                    tooltip_height - tooltip_padding_y * 2);
            tooltipTextRect.fillText(&tooltipText);
        }

        myapp.update();
    }

    SDL_StopTextInput(myapp.Window);
    myapp.exit();
    return 0;
}
