#include <cctype>
#include "./util/utils.h"

std::string toUpper(std::string text)
{

    for (char &c : text)
    {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }

    return text;
}