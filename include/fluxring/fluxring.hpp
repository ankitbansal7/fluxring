#pragma once

#ifndef fluxring_hpp_
#define fluxring_hpp_

#include <cstddef>

namespace flux
{
template <typename T, std::size_t N> class RingBuffer
{
    static_assert(N > 0, "RingBuffer capacity must be greater than 0.");

public:
    RingBuffer() = default;

    RingBuffer(const RingBuffer&) = delete;
    RingBuffer(RingBuffer&&) noexcept;

    ~RingBuffer() = default;

    RingBuffer& operator=(const RingBuffer&) = delete;
    RingBuffer& operator=(RingBuffer&&) noexcept;

    std::size_t capacity() const noexcept
    {
        return N;
    }

    std::size_t size() const noexcept
    {
        return size_;
    }

    bool empty() const noexcept
    {
        return size_ == 0;
    }

    bool full() const noexcept
    {
        return size_ == N;
    }

private:
    T arr_[N]{};
    std::size_t head_{0};
    std::size_t tail_{0};
    std::size_t size_{0};
};

template <typename T, std::size_t N> RingBuffer<T, N>::RingBuffer(RingBuffer&& other) noexcept {}

template <typename T, std::size_t N> RingBuffer<T, N>& RingBuffer<T, N>::operator=(RingBuffer&& other) noexcept {}

} // namespace flux

#endif // fluxring_hpp_