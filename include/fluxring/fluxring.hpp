#pragma once

#ifndef fluxring_hpp_
#define fluxring_hpp_

namespace flux
{

template<typename T, size_t N>
class RingBuffer
{
public:
    RingBuffer() = default;

    RingBuffer(const RingBuffer&) = delete;
    RingBuffer(RingBuffer&&);

};

}


#endif // fluxring_hpp_