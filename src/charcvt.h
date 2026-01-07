#pragma once

#ifndef __cplusplus
#error This header is only for C++.
#endif

#ifdef WIN32
#include <Windows.h>
#include <optional>
#endif

#include <array>
#include <ranges>
#include <string>

namespace charcvt
{

namespace detail
{
    template <typename T>
    struct SVTypeStruct
    {
    };

    template <typename T>
        requires std::convertible_to<T, std::string_view>
    struct SVTypeStruct<T>
    {
        using type = std::string_view;
    };

    template <typename T>
        requires std::convertible_to<T, std::wstring_view>
    struct SVTypeStruct<T>
    {
        using type = std::wstring_view;
    };

    template <typename T>
    using SVType = SVTypeStruct<T>::type;

    constexpr std::array<std::size_t, 256> u8_length_table = []() consteval
    {
        std::array<std::size_t, 256> ret;
        ret.fill(1);
        for (std::size_t i = 0b11000000; i <= 0b11011111; ++i)
        {
            ret[i] = 2;
        }
        for (std::size_t i = 0b11100000; i <= 0b11101111; ++i)
        {
            ret[i] = 3;
        }
        for (std::size_t i = 0b11110000; i <= 0b11111111; ++i)
        {
            ret[i] = 4;
        }
        return ret;
    }();
} // namespace detail

#ifdef WIN32

template <typename To, typename From>
    requires((std::is_same_v<To, std::string> && std::convertible_to<From, std::wstring_view>)
             || (std::is_same_v<To, std::wstring> && std::convertible_to<From, std::string_view>))
inline auto str_cvt(From&& sstr) -> std::optional<To>
{
    detail::SVType<From> sv{ std::begin(sstr), std::end(sstr) };

    if (sv.empty())
    {
        return To{};
    }

    int buf_size = -1;
    if constexpr (std::is_same_v<To, std::string>)
    {
        buf_size =
            WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, sv.data(), sv.length(), nullptr, 0, nullptr, nullptr);
    }
    else
    {
        buf_size = MultiByteToWideChar(CP_UTF8, WC_ERR_INVALID_CHARS, sv.data(), sv.length(), nullptr, 0);
    }

    if (buf_size == 0)
    {
        return std::nullopt;
    }

    To ret;
    ret.resize(buf_size);
    if constexpr (std::is_same_v<To, std::string>)
    {
        WideCharToMultiByte(CP_UTF8, 0, sv.data(), sv.length(), ret.data(), buf_size, nullptr, nullptr);
    }
    else
    {
        MultiByteToWideChar(CP_UTF8, WC_ERR_INVALID_CHARS, sv.data(), sv.length(), ret.data(), buf_size);
    }

    return ret;
}

#endif

inline std::size_t u8_length(std::string_view str)
{
    if (str.empty())
    {
        return 0;
    }

    std::size_t idx = 0;
    std::size_t current_length = 0;
    while (idx <= str.size() - 1)
    {
        idx += detail::u8_length_table[std::bit_cast<unsigned char>(str[idx])];
        ++current_length;
    }

    return current_length;
}

inline std::string_view u8_substr(std::string_view str, std::size_t bg, std::size_t ed)
{
    if (bg >= ed || str.empty())
    {
        return "";
    }

    std::size_t cidx = 0;
    std::size_t range_bg = 0;
    std::size_t range_ed = 0;
    for (std::size_t idx = 0; idx < str.size();)
    {
        if (cidx == bg)
        {
            range_bg = idx;
        }
        else if (cidx == ed)
        {
            range_ed = idx;
        }

        idx += detail::u8_length_table[std::bit_cast<unsigned char>(str[idx])];
        ++cidx;
    }

    if (range_ed == 0)
    {
        return "";
    }

    return std::string_view{ &str[range_bg], range_ed - range_bg };
}

inline auto u8_split_chars(std::string_view str)
{
    return str
           | std::views::chunk_by([](const char& c1, const char& c2)
                                  { return !((((~c1) & 0b01000000) && (c2 & 0b01000000)) || ((~c1) & 0b10000000)); });
}

} // namespace charcvt
