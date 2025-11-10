#include <chrono>
#include <deque>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>
#include <termios.h>
#include <unistd.h>

namespace terminal {
class RawModeGuard {
public:
    RawModeGuard() {
        if (tcgetattr(STDIN_FILENO, &original_) == -1) {
            throw std::runtime_error("Unable to read terminal attributes");
        }
        termios raw = original_;
        raw.c_lflag &= ~(ICANON | ECHO);
        raw.c_cc[VMIN] = 0;
        raw.c_cc[VTIME] = 0;
        if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) {
            throw std::runtime_error("Unable to set terminal to raw mode");
        }
    }

    RawModeGuard(const RawModeGuard &) = delete;
    RawModeGuard &operator=(const RawModeGuard &) = delete;

    ~RawModeGuard() { tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_); }

private:
    termios original_{};
};

inline bool readKey(char &out) {
    unsigned char c = 0;
    const ssize_t nread = ::read(STDIN_FILENO, &c, 1);
    if (nread == 1) {
        out = static_cast<char>(c);
        return true;
    }
    return false;
}
} // namespace terminal

struct Position {
    int x{};
    int y{};

    bool operator==(const Position &other) const { return x == other.x && y == other.y; }
};

enum class Direction { Up, Down, Left, Right };

class SnakeGame {
public:
    SnakeGame(int width, int height)
        : width_(width), height_(height), rng_(std::random_device{}()), distX_(1, width - 2),
          distY_(1, height - 2) {
        if (width_ < 10 || height_ < 10) {
            throw std::invalid_argument("Snake board must be at least 10x10");
        }
        reset();
    }

    void run() {
        using namespace std::chrono_literals;
        terminal::RawModeGuard guard;
        const auto frameDuration = 120ms;
        auto lastTick = std::chrono::steady_clock::now();
        while (!gameOver_) {
            processInput();
            const auto now = std::chrono::steady_clock::now();
            if (now - lastTick >= frameDuration) {
                update();
                render();
                lastTick = now;
            }
            std::this_thread::sleep_for(5ms);
        }
        renderGameOver();
    }

private:
    void reset() {
        snake_.clear();
        const int startX = width_ / 2;
        const int startY = height_ / 2;
        for (int i = 0; i < 3; ++i) {
            snake_.push_back({startX - i, startY});
        }
        direction_ = Direction::Right;
        pendingDirection_ = direction_;
        score_ = 0;
        gameOver_ = false;
        placeFruit();
        render();
    }

    void processInput() {
        char key = 0;
        while (terminal::readKey(key)) {
            switch (key) {
            case 'w':
            case 'W':
                if (direction_ != Direction::Down)
                    pendingDirection_ = Direction::Up;
                break;
            case 's':
            case 'S':
                if (direction_ != Direction::Up)
                    pendingDirection_ = Direction::Down;
                break;
            case 'a':
            case 'A':
                if (direction_ != Direction::Right)
                    pendingDirection_ = Direction::Left;
                break;
            case 'd':
            case 'D':
                if (direction_ != Direction::Left)
                    pendingDirection_ = Direction::Right;
                break;
            case 'q':
            case 'Q':
                gameOver_ = true;
                return;
            default:
                break;
            }
        }
    }

    void update() {
        direction_ = pendingDirection_;
        Position head = snake_.front();
        switch (direction_) {
        case Direction::Up:
            --head.y;
            break;
        case Direction::Down:
            ++head.y;
            break;
        case Direction::Left:
            --head.x;
            break;
        case Direction::Right:
            ++head.x;
            break;
        }

        if (head.x <= 0 || head.x >= width_ - 1 || head.y <= 0 || head.y >= height_ - 1 ||
            collidesWithSnake(head)) {
            gameOver_ = true;
            return;
        }

        snake_.push_front(head);
        if (head == fruit_) {
            ++score_;
            placeFruit();
        } else {
            snake_.pop_back();
        }
    }

    void placeFruit() {
        Position pos;
        do {
            pos = {distX_(rng_), distY_(rng_)};
        } while (collidesWithSnake(pos));
        fruit_ = pos;
    }

    bool collidesWithSnake(const Position &pos) const {
        for (const auto &segment : snake_) {
            if (segment == pos) {
                return true;
            }
        }
        return false;
    }

    void render() const {
        std::vector<std::string> board(height_, std::string(width_, ' '));

        for (int x = 0; x < width_; ++x) {
            board[0][x] = '#';
            board[height_ - 1][x] = '#';
        }
        for (int y = 0; y < height_; ++y) {
            board[y][0] = '#';
            board[y][width_ - 1] = '#';
        }

        for (size_t i = 0; i < snake_.size(); ++i) {
            const auto &segment = snake_[i];
            board[segment.y][segment.x] = (i == 0) ? '@' : 'o';
        }
        board[fruit_.y][fruit_.x] = '*';

        std::cout << "\x1b[2J\x1b[H";
        for (const auto &row : board) {
            std::cout << row << '\n';
        }
        std::cout << "Score : " << score_ << "\n";
        std::cout << "Contrôles : W/A/S/D pour bouger, Q pour quitter." << std::flush;
    }

    void renderGameOver() const {
        std::cout << "\n\nJeu terminé ! Score final : " << score_ << "\n";
    }

    int width_;
    int height_;
    std::deque<Position> snake_{};
    Position fruit_{};
    Direction direction_{Direction::Right};
    Direction pendingDirection_{Direction::Right};
    int score_{};
    bool gameOver_{false};
    std::mt19937 rng_;
    std::uniform_int_distribution<int> distX_;
    std::uniform_int_distribution<int> distY_;
};

int main() {
    try {
        SnakeGame game(40, 20);
        game.run();
    } catch (const std::exception &ex) {
        std::cerr << "Erreur : " << ex.what() << "\n";
        return 1;
    }
    return 0;
}
