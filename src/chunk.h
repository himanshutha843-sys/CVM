#pragma once
#include "common.h"
#include "value.h"
#include <fstream>
#include <stdexcept>
#include <iostream>

class Chunk {
public:
    std::vector<uint8_t> code;
    std::vector<Value> constants;
    std::vector<int> lines;
    
    void writeChunk(uint8_t byte, int line) {
        code.push_back(byte);
        lines.push_back(line);
    }
    
    int addConstant(Value value) {
        constants.push_back(value);
        return constants.size() - 1;
    }

    void saveToFile(const std::string& path) const {
        std::ofstream file(path, std::ios::binary);
        if (!file) throw std::runtime_error("Could not open file for writing.");
        
        // Write magic number
        file.write("CVM\0", 4);
        
        // Write constants
        size_t constantsCount = constants.size();
        file.write(reinterpret_cast<const char*>(&constantsCount), sizeof(constantsCount));
        for (const auto& constant : constants) {
            if (std::holds_alternative<int>(constant)) {
                uint8_t type = 0;
                file.write(reinterpret_cast<const char*>(&type), 1);
                int val = std::get<int>(constant);
                file.write(reinterpret_cast<const char*>(&val), sizeof(val));
            } else if (std::holds_alternative<bool>(constant)) {
                uint8_t type = 1;
                file.write(reinterpret_cast<const char*>(&type), 1);
                bool val = std::get<bool>(constant);
                file.write(reinterpret_cast<const char*>(&val), sizeof(val));
            } else if (std::holds_alternative<std::string>(constant)) {
                uint8_t type = 2;
                file.write(reinterpret_cast<const char*>(&type), 1);
                std::string val = std::get<std::string>(constant);
                size_t len = val.length();
                file.write(reinterpret_cast<const char*>(&len), sizeof(len));
                file.write(val.data(), len);
            }
        }
        
        // Write code
        size_t codeSize = code.size();
        file.write(reinterpret_cast<const char*>(&codeSize), sizeof(codeSize));
        if (codeSize > 0) file.write(reinterpret_cast<const char*>(code.data()), codeSize);
        
        // Write lines
        size_t linesSize = lines.size();
        file.write(reinterpret_cast<const char*>(&linesSize), sizeof(linesSize));
        if (linesSize > 0) file.write(reinterpret_cast<const char*>(lines.data()), linesSize * sizeof(int));
    }

    static std::unique_ptr<Chunk> loadFromFile(const std::string& path) {
        std::ifstream file(path, std::ios::binary);
        if (!file) throw std::runtime_error("Could not open file for reading.");
        
        char magic[4];
        file.read(magic, 4);
        if (std::string(magic, 4) != std::string("CVM\0", 4)) {
            throw std::runtime_error("Invalid CVM bytecode file format.");
        }
        
        auto chunk = std::make_unique<Chunk>();
        
        // Read constants
        size_t constantsCount = 0;
        file.read(reinterpret_cast<char*>(&constantsCount), sizeof(constantsCount));
        for (size_t i = 0; i < constantsCount; ++i) {
            uint8_t type = 0;
            file.read(reinterpret_cast<char*>(&type), 1);
            if (type == 0) {
                int val;
                file.read(reinterpret_cast<char*>(&val), sizeof(val));
                chunk->constants.push_back(val);
            } else if (type == 1) {
                bool val;
                file.read(reinterpret_cast<char*>(&val), sizeof(val));
                chunk->constants.push_back(val);
            } else if (type == 2) {
                size_t len = 0;
                file.read(reinterpret_cast<char*>(&len), sizeof(len));
                std::string val(len, '\0');
                if (len > 0) file.read(val.data(), len);
                chunk->constants.push_back(val);
            }
        }
        
        // Read code
        size_t codeSize = 0;
        file.read(reinterpret_cast<char*>(&codeSize), sizeof(codeSize));
        if (codeSize > 0) {
            chunk->code.resize(codeSize);
            file.read(reinterpret_cast<char*>(chunk->code.data()), codeSize);
        }
        
        // Read lines
        size_t linesSize = 0;
        file.read(reinterpret_cast<char*>(&linesSize), sizeof(linesSize));
        if (linesSize > 0) {
            chunk->lines.resize(linesSize);
            file.read(reinterpret_cast<char*>(chunk->lines.data()), linesSize * sizeof(int));
        }
        
        return chunk;
    }
};
