#pragma once

#include "BFInstance.hpp"
#include <stack>

BFInstance::BFInstance(const std::string& path)
{
    //Add proper checks is file is valid later

    //Get file size
    std::ifstream stream(path, std::ios::in);
    stream.seekg(0, std::ios::end);
    MemoryLength = stream.tellg();
    stream.seekg(0, std::ios::beg);

    //Allocate and read data
    Instructions.resize(MemoryLength);
    stream.read(&Instructions[0], MemoryLength);

    LoadLoopMap();
}

void BFInstance::Run()
{
    for (InstructionPtr = 0; InstructionPtr < MemoryLength; InstructionPtr++)
    {
        ProcessChar(Instructions[InstructionPtr]);
    }
}

//Creates a map/dictionary with the loop indexes to come back to and reference during code execution
void BFInstance::LoadLoopMap()
{
    std::stack<int> stack;
    for (int i = 0; i < MemoryLength; i++)
    {
        switch (Instructions[i])
        {
            case '[':
                stack.push(i);
                break;
            case ']':
                loopMap[i] = stack.top();
                loopMap[loopMap[i]] = i;
                stack.pop();
                break;
            default:
                break;
        }
    }
}

void BFInstance::ProcessChar(const char c)
{
    switch (c)
    {
        case '>':
            MemoryPtr++;
            break;
        case '<':
            MemoryPtr--;
            break;
        case '+':
            Memory[MemoryPtr]++;
            break;
        case '-':
            Memory[MemoryPtr]--;
            break;
        case '.':
            putchar(Memory[MemoryPtr]);
            fflush(stdout);
            break;
        case ',':
            Memory[MemoryPtr] = getchar();
            break;
        case '[':
            //If Condition for loop is already met, jump to the end of the loop
            if (!Memory[MemoryPtr])
                InstructionPtr = loopMap[InstructionPtr];
            break;
        case ']':
            //If condition for loop is not met, go back to it's beginning
            if (Memory[MemoryPtr])
                InstructionPtr = loopMap[InstructionPtr];
            break;
        default:
            break;
    }
}