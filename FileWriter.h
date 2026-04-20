#pragma once
#include "Writer.h"
#include "FileException.h"
#include <fstream>
class FileWriter : public Writer {
private:
    std::ofstream file;

public:
    FileWriter(const std::string& filename, bool append = false) {
        if (append)
            file.open(filename, std::ios::out | std::ios::app);
        else
            file.open(filename, std::ios::out | std::ios::trunc);

        if (!file.is_open()) {
            throw FileException(filename, "cannot open file for writing");
        }
    }

    void write(const std::string& text) override {
        file << text;
    }

    ~FileWriter() override {
        if (file.is_open()) file.close();
    }
};