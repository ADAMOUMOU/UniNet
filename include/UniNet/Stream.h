#ifndef STREAM_H
#define STREAM_H

#include <cstddef>
#include <vector>

namespace uninet {

class Buffer {
public:
    std::vector<char> buf;
    size_t pos = 0; // curseur de lecture

    template <typename T> Buffer &operator<<(const T &c) {
        const char *ptr = reinterpret_cast<const char *>(&c);

        for (size_t i = 0; i < sizeof(T); i++) {
            buf.push_back(ptr[i]);
        }

        return *this;
    }

    template <typename T> Buffer &operator>>(T &c) {
        size_t tsize = sizeof(T);
        if (pos + tsize > buf.size())
            return *this;

        char *ptr = reinterpret_cast<char *>(&c);

        for (size_t i = 0; i < tsize; i++) {
            ptr[i] = buf[pos + i];
        }

        pos += tsize;
        return *this;
    }
};

} // namespace uninet

#endif // STREAM_H