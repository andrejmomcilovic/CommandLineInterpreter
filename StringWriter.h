#pragma once
#include "Writer.h"
#include <string>

class StringWriter : public Writer {
private:
    std::string buffer;

public:
    StringWriter() = default;

    void write(const std::string& text) override {
        buffer += text;
    }

    std::string getBuffer() const {
        return buffer;
    }

    void clear() {
        buffer.clear();
    }
};