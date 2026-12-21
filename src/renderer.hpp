#pragma once

#include <string>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
#include <curses.h>
#include "state.hpp"


// Renderer for the tree. Used in Dashboard and Forest
class ASCIIRenderer {
    private:
        // Terminal cells are about twice as tall as they are wide.
        static constexpr float CELL_ASPECT = 2.0f;

        int width;
        int height;

        std::vector<std::string> buffer;

        void plot(int x, int y, char c) {
            if (x < 0 || x >= width || y < 0 || y >= height)
                return;

            char& pixel = buffer[y][x];

            if (pixel == ' ')
                pixel = c;
            else if (pixel != c)
                pixel = '+';
        }

        void drawLine(int x0, int y0, int x1, int y1) {
            int dx = std::abs(x1 - x0);
            int dy = std::abs(y1 - y0);

            int steps = std::max(dx, dy);

            if (steps == 0) {
                plot(x0, y0, '|');
                return;
            }

            char c;

            if (dx == 0)
                c = '|';
            else if (dy == 0)
                c = '-';
            else
                c = ((x1 - x0) * (y1 - y0) < 0) ? '/' : '\\';

            for (int i = 0; i <= steps; ++i) {
                float t = static_cast<float>(i) / steps;

                int x = std::round(x0 + t * (x1 - x0));
                int y = std::round(y0 + t * (y1 - y0));

                plot(x, y, c);
            }
        }

    public:
        ASCIIRenderer(int width, int height)
            : width(width), height(height),
              buffer(height, std::string(width, ' ')) {}

        void clear() {
            for (auto& row : buffer)
                std::fill(row.begin(), row.end(), ' ');
        }

        void render(const std::vector<Branch>& branches) {
            render(branches, branches);
        }

        // Scales to the size of the full tree, so that a growing one stays put.
        void render(const std::vector<Branch>& branches,
                    const std::vector<Branch>& full) {
            clear();

            // Find coordinate bounds.
            float minX = 0, maxX = 0;
            float minY = 0, maxY = 0;

            for (const auto& b : full) {
                minX = std::min({minX, b.start.x, b.end.x});
                maxX = std::max({maxX, b.start.x, b.end.x});
                minY = std::min({minY, b.start.y, b.end.y});
                maxY = std::max({maxY, b.start.y, b.end.y});
            }

            float rangeX = std::max(maxX - minX, 1.0f);
            float rangeY = std::max(maxY - minY, 1.0f);

            // Reserve a small margin.
            float scaleX = (width - 2.0f) / (rangeX * CELL_ASPECT);
            float scaleY = (height - 2.0f) / rangeY;

            float scale = std::min(scaleX, scaleY);
            float stretch = scale * CELL_ASPECT;

            // Center horizontally.
            float offsetX = (width - 1 - rangeX * stretch) / 2.0f;

            for (const auto& b : branches) {
                int x0 = std::round(offsetX + (b.start.x - minX) * stretch);
                int y0 = height - 1 - std::round((maxY - b.start.y) * scale);

                int x1 = std::round(offsetX + (b.end.x - minX) * stretch);
                int y1 = height - 1 - std::round((maxY - b.end.y) * scale);

                drawLine(x0, y0, x1, y1);
            }
        }

        // Draws at the given position, clipped to the window. Blanks are skipped,
        // so whatever is behind the tree shows through.
        void display(WINDOW* window, int top, int left) const {
            for (int y = 0; y < height; ++y)
                for (int x = 0; x < width; ++x)
                    if (buffer[y][x] != ' ')
                        mvwaddch(window, top + y, left + x, buffer[y][x]);
        }
};
