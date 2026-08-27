#include <iostream>
#include <string>

#include <fluxring/fluxring.hpp>

int main()
{
    flux::RingBuffer<int, 5> buf;
    flux::RingBuffer<std::string, 10> page;
    std::cout << "Hello!" << std::endl;
    //flux::RingBuffer<int, 0> buf2;
    return 0;
}
