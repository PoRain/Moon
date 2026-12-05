#ifndef MOON_SRC_LOGGER_BUFFER_H
#define MOON_SRC_LOGGER_BUFFER_H

#include <array>
#include <charconv>
#include <cstddef>
#include <cstring>
#include <streambuf>
#include <string_view>
#include <vector>

#include <moon/macros.h>
namespace moon::detail {

template<std::size_t INLINE_CAPACITY>
class InlineBuffer {
public:
    void append(const char* data, std::size_t size) {
        if (size == 0) {
            return;
        }
        if (m_overflow.empty() && m_size + size <= INLINE_CAPACITY) {
            std::memcpy(m_inline.data() + m_size, data, size);
            m_size += size;
            return;
        }
        if (m_overflow.empty()) {
            const std::size_t required_capacity = m_size + size;
            m_overflow.reserve(std::max(INLINE_CAPACITY * 2, required_capacity));
            m_overflow.insert(m_overflow.end(), m_inline.data(), m_inline.data() + m_size);
        }
        m_overflow.insert(m_overflow.end(), data, data + size);
        m_size = m_overflow.size();
    }

    void append(std::string_view data) {
        append(data.data(), data.size());
    }

    void append(char data) {
        append(&data, 1);
    }

    template<std::integral Integer>
    void append(Integer value) {
        std::array<char, 24> buffer;
        const auto result = std::to_chars(buffer.data(), buffer.data() + buffer.size(), value);
        ASSERT_RETNONE2(result.ec == std::errc(), "trans " << value << " to chars failed.");
        append(buffer.data(), static_cast<std::size_t>(result.ptr - buffer.data()));
    }

    [[nodiscard]] const char* data() const noexcept {
        return m_overflow.empty() ? m_inline.data() : m_overflow.data();
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return m_size;
    }

    [[nodiscard]] std::string_view view() const noexcept {
        return {data(), size()};
    }

private:
    std::array<char, INLINE_CAPACITY> m_inline{};
    std::vector<char> m_overflow;
    std::size_t m_size = 0;
};

template<std::size_t INLINE_CAPACITY>
class SmallStreamBuffer final : public std::streambuf {
public:
    explicit SmallStreamBuffer(InlineBuffer<INLINE_CAPACITY>& buffer) noexcept
        : m_buffer(buffer) {}
protected:
    std::streamsize xsputn(const char* data, std::streamsize size) override {
        if (size <= 0) {
            return 0;
        }
        m_buffer.append(data, static_cast<std::size_t>(size));
        return size;
    }

    int_type overflow(int_type character) override {
        if (traits_type::eq_int_type(character, traits_type::eof())) {
            return traits_type::not_eof(character);
        }
        m_buffer.append(traits_type::to_char_type(character));
        return character;

    }
private:
    InlineBuffer<INLINE_CAPACITY>& m_buffer;
};

}

#endif
