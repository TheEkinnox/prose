#pragma once
#include "token_type.h"

#include "utility/macros.h"

#include <string_view>
#include <vector>

struct Token
{
    TokenType type;
    std::string_view value;
    size_t line;
    size_t column;

    Token() = default;
    Token(TokenType p_type, std::string_view p_value LIFETIME_BOUND, size_t p_line, size_t p_column);

    operator bool() const;

    [[nodiscard]] std::string GetValueString() const;
    std::ostream& Print(std::ostream& os LIFETIME_BOUND) const;
};

bool Tokenize(std::string_view source, std::vector<Token>& tokensOut);
