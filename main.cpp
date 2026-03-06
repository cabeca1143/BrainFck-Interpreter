#include <iostream>
#include <fstream>

#include "BFInstance.hpp"

int main(const int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cout << "No input file detected! Please drag and drop a BrainF*ck file into the executable!" << std::endl;
        getchar();
        return 1;
    }

	BFInstance brainFck(argv[1]);
    brainFck.Run();

    std::cin.ignore();

    getchar();
    return 0;
}





