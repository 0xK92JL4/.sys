/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Text.cpp                                               ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/21 13:32:59 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/23 21:56:37 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "ui/Text.h"

#include <utf8proc.h>

std::size_t Text::width(const std::string &utf8)
{
    std::size_t columns = 0;
    std::size_t index = 0;

    while (index < utf8.size())
    {
        utf8proc_int32_t codePoint;
        utf8proc_ssize_t length = utf8proc_iterate(
            reinterpret_cast<const utf8proc_uint8_t *>(utf8.data() + index),
            static_cast<utf8proc_ssize_t>(utf8.size() - index),
            &codePoint
        );

        if (length < 0)
        {
            // Invalid UTF-8: consume one byte and count a replacement character.
            columns += static_cast<std::size_t>(utf8proc_charwidth(0xFFFD));
            ++index;
            continue;
        }

        int width = utf8proc_charwidth(codePoint);

        if (width > 0)
            columns += static_cast<std::size_t>(width);

        index += static_cast<std::size_t>(length);
    }

    return columns;
}
