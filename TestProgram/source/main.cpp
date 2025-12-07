#include <iostream>
#include <string>
#include <unistd.h> 


int main(int argc, char* argv[]) 
{
    std::cout << "Program name: " << argv[0] << std::endl;
    
    if (argc > 1) 
    {
        std::cout << "The other arguments are:" << std::endl;
        
        for (int i = 1; i < argc; ++i) 
        {
            std::cout << "  Argument " << i << ": " << argv[i] << std::endl;
        }
    } 
    else 
    {
        std::cout << "No additional arguments provided." << std::endl;
    }

    int size = 256;
    int index = 0;
    while (true)
    {
        index++;
        index = index % size;
        usleep(3000000); // Sleep for 3 seconds
    
        std::cout << "Program is running..." << std::endl;
    }

    return 0;
}