#include <iostream>

#include <fluxring/fluxring.hpp>

int main()
{
    flux::RingBuffer<int, 5> buf;
    std::cout << "Hello!" << std::endl;
    return 0;
}
