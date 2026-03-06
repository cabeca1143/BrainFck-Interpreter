#pragma once

#include <cstdint>
#include <fstream>
#include <map>

struct BFInstance
{
    explicit BFInstance(const std::string& path);
    void Run();

private:
    uint8_t Memory[10000]{};
    int32_t MemoryPtr = 0;
    std::streamsize MemoryLength = 0;
    std::string Instructions;
    int32_t InstructionPtr = 0;
    std::map<int, int> loopMap;

    void ProcessChar(char c);
    void LoadLoopMap();
};