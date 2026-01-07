#include <print>
#include <string>

#include "charcvt.h"

int main()
{
    std::wstring_view wstr = L"A这B是C一D个E字符F串G宽H字I符J的K";

    auto cvt_result = charcvt::str_cvt<std::string>(wstr);
    if (!cvt_result)
    {
        std::println("转换失败");
        return 0;
    }

    auto& str = cvt_result.value();
    std::println("转换后字节大小: {}", str.length());
    std::println("转换后字符数量: {}", charcvt::u8_length(str));

    std::println("字符串全文: {}", str);

    std::size_t sub_bg = 2;
    std::size_t sub_ed = 7;
    auto substr = charcvt::u8_substr(str, 2, 7);

    std::println("子字符串区间[{}, {}): {}", sub_bg, sub_ed, substr);

    std::println("分割后字符:");
    for (auto&& single_char : charcvt::u8_split_chars(str))
    {
        std::string_view sc{ single_char };
        std::println("{}", sc);
    }
}