#pragma once

#include <cstdint>
#include <fcntl.h>
#include <unistd.h>
#include <sys/select.h>
#include <termios.h>

class Input {
public:
    enum class Key {
        None,
        ArrowUp,
        ArrowDown,
        ArrowLeft,
        ArrowRight,
        CharW,
        CharA,
        CharS,
        CharD,
        CharP,
        CharR,
        CharQ
    };

    Input();
    ~Input();
    void enterRawMode();
    void exitRawMode();
    Key readKey();

private:
    bool rawModeEnabled_;
    struct termios originalTermios_;
    bool isInputAvailable() const;
    Key parseKeySequence(char first);
};

inline Input::Input()
    : rawModeEnabled_(false) {
}

inline Input::~Input() {
    if (rawModeEnabled_) {
        exitRawMode();
    }
}

inline void Input::enterRawMode() {
    if (rawModeEnabled_) {
        return;
    }

    if (tcgetattr(STDIN_FILENO, &originalTermios_) == -1) {
        return;
    }

    struct termios raw = originalTermios_;
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1;

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    rawModeEnabled_ = true;
}

inline void Input::exitRawMode() {
    if (!rawModeEnabled_) {
        return;
    }
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &originalTermios_);
    rawModeEnabled_ = false;
}

inline bool Input::isInputAvailable() const {
    fd_set set;
    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);
    struct timeval timeout{0, 0};
    return select(STDIN_FILENO + 1, &set, nullptr, nullptr, &timeout) > 0;
}

inline Input::Key Input::parseKeySequence(char first) {
    if (first == '\x1B' && isInputAvailable()) {
        char second;
        if (read(STDIN_FILENO, &second, 1) != 1) {
            return Key::None;
        }
        if (second == '[' && isInputAvailable()) {
            char third;
            if (read(STDIN_FILENO, &third, 1) != 1) {
                return Key::None;
            }
            switch (third) {
                case 'A': return Key::ArrowUp;
                case 'B': return Key::ArrowDown;
                case 'C': return Key::ArrowRight;
                case 'D': return Key::ArrowLeft;
            }
        }
        return Key::None;
    }

    switch (first) {
        case 'w': case 'W': return Key::CharW;
        case 'a': case 'A': return Key::CharA;
        case 's': case 'S': return Key::CharS;
        case 'd': case 'D': return Key::CharD;
        case 'p': case 'P': return Key::CharP;
        case 'r': case 'R': return Key::CharR;
        case 'q': case 'Q': return Key::CharQ;
        default: return Key::None;
    }
}

inline Input::Key Input::readKey() {
    if (!isInputAvailable()) {
        return Key::None;
    }

    char ch;
    if (read(STDIN_FILENO, &ch, 1) != 1) {
        return Key::None;
    }
    return parseKeySequence(ch);
}
