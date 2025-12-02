#include "ModelWindow.h"
#include <iostream>
#include <sstream>
#include <limits> // Для std::numeric_limits

namespace WindowSystem {

    // --- Реалізація приватних методів ---

    // Перевіряє, чи вписується вікно в екран 1920x1080
    bool ModelWindow::isValidPosition(int x, int y, int w, int h) const noexcept {
        // Розміри мають бути позитивними
        if (w <= 0 || h <= 0) return false;
        // Координати не від'ємні
        if (x < 0 || y < 0) return false;
        // Перевірка правої та нижньої межі
        if (x + w > SCREEN_WIDTH || y + h > SCREEN_HEIGHT) return false;

        return true;
    }

    // --- Реалізація конструкторів ---

    ModelWindow::ModelWindow()
        : m_title("Untitled"), m_x(0), m_y(0), m_width(800), m_height(600),
        m_color("Gray"), m_isVisible(true), m_hasBorder(true)
    {
        // Тіло порожнє, ініціалізація відбулася в списку ініціалізації
    }

    ModelWindow::ModelWindow(const std::string& title, int x, int y, int w, int h,
        const std::string& color, bool visible, bool border)
    {
        // Використовуємо Init для уникнення дублювання коду перевірок
        if (!Init(title, x, y, w, h, color, visible, border)) {
            // Fallback (безпечний стан) у разі помилки
            m_title = "INVALID_WINDOW";
            m_x = 0; m_y = 0;
            m_width = 100; m_height = 100;
            m_color = "Red";
            m_isVisible = true;
            m_hasBorder = true;
            std::cerr << "[Warning] Constructor received invalid params. Created default error window.\n";
        }
    }

    ModelWindow::ModelWindow(const ModelWindow& other)
        : m_title(other.m_title), m_x(other.m_x), m_y(other.m_y),
        m_width(other.m_width), m_height(other.m_height),
        m_color(other.m_color), m_isVisible(other.m_isVisible), m_hasBorder(other.m_hasBorder)
    {
        // Стандартний копіювальний конструктор
    }

    // --- Реалізація публічних методів ---

    bool ModelWindow::Init(const std::string& title, int x, int y, int w, int h,
        const std::string& color, bool visible, bool border)
    {
        if (!isValidPosition(x, y, w, h)) {
            return false;
        }

        m_title = title;
        m_x = x;
        m_y = y;
        m_width = w;
        m_height = h;
        m_color = color;
        m_isVisible = visible;
        m_hasBorder = border;

        return true;
    }

    void ModelWindow::Read() {
        std::cout << "--- Enter Window Data ---\n";

        std::cout << "Title: ";
        // getline потрібен для зчитування назв з пробілами
        std::getline(std::cin >> std::ws, m_title);

        // Ввід з перевіркою типів
        while (true) {
            std::cout << "Coordinates (x y): ";
            if (std::cin >> m_x >> m_y) break;
            std::cin.clear(); // скидання помилки
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очищення буфера
            std::cout << "Invalid input. Please enter integers.\n";
        }

        while (true) {
            std::cout << "Size (width height): ";
            if (std::cin >> m_width >> m_height) {
                if (m_width > 0 && m_height > 0) break;
                std::cout << "Size must be positive.\n";
            }
            else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input.\n";
            }
        }

        std::cout << "Color: ";
        std::cin >> m_color;

        std::cout << "Visible (0/1): ";
        std::cin >> m_isVisible;

        std::cout << "Border (0/1): ";
        std::cin >> m_hasBorder;

        // Фінальна валідація після вводу
        if (!CheckBounds()) {
            std::cout << "[Warning] The entered coordinates are out of bounds! Resetting to (0,0).\n";
            m_x = 0; m_y = 0;
            if (m_width > SCREEN_WIDTH) m_width = SCREEN_WIDTH;
            if (m_height > SCREEN_HEIGHT) m_height = SCREEN_HEIGHT;
        }
    }

    void ModelWindow::Display() const {
        std::cout << "--------------------------------\n";
        std::cout << "Window: [" << m_title << "]\n";
        std::cout << "Position: (" << m_x << ", " << m_y << ")\n";
        std::cout << "Size: " << m_width << "x" << m_height << "\n";
        std::cout << "Color: " << m_color << "\n";
        std::cout << "Status: " << (m_isVisible ? "Visible" : "Hidden")
            << ", " << (m_hasBorder ? "Bordered" : "No Border") << "\n";

        if (!CheckBounds()) {
            std::cout << "(!) WARNING: Object is out of screen bounds!\n";
        }
        std::cout << "--------------------------------\n";
    }

    std::string ModelWindow::toString() const {
        std::stringstream ss;
        ss << "ModelWindow{'" << m_title << "', pos:(" << m_x << "," << m_y
            << "), size:(" << m_width << "x" << m_height << ")}";
        return ss.str();
    }

    void ModelWindow::MoveHorizontal(int dx) {
        int newX = m_x + dx;
        // Перевірка валідності нової позиції
        if (isValidPosition(newX, m_y, m_width, m_height)) {
            m_x = newX;
        }
        else {
            std::cerr << "[Error] MoveHorizontal failed: Window would go out of bounds.\n";
        }
    }

    void ModelWindow::MoveVertical(int dy) {
        int newY = m_y + dy;
        if (isValidPosition(m_x, newY, m_width, m_height)) {
            m_y = newY;
        }
        else {
            std::cerr << "[Error] MoveVertical failed: Window would go out of bounds.\n";
        }
    }

    void ModelWindow::Resize(int newW, int newH) {
        if (isValidPosition(m_x, m_y, newW, newH)) {
            m_width = newW;
            m_height = newH;
        }
        else {
            std::cerr << "[Error] Resize failed: Invalid size or bounds violation.\n";
        }
    }

    void ModelWindow::ChangeColor(const std::string& newColor) {
        if (!newColor.empty()) {
            m_color = newColor;
        }
    }

    void ModelWindow::ToggleVisible() noexcept {
        m_isVisible = !m_isVisible;
    }

    void ModelWindow::ToggleBorder() noexcept {
        m_hasBorder = !m_hasBorder;
    }

    bool ModelWindow::CheckBounds() const noexcept {
        return isValidPosition(m_x, m_y, m_width, m_height);
    }
}