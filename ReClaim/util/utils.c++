#include <cctype>
#include "./util/utils.h"

/**
 * @brief It transform a string to uppercase
 * @param text the string that needs to be uppercased
 * @return It return uppercased string
 */
std::string toUpper(std::string text)
{

    for (char &c : text)
    {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }

    return text;
}