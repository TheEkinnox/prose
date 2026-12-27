#include "token_stream.h"

#include "lexer/lexer.h"
#include "parser/parser.h"

#include <cassert>

NO_WARNINGS_PUSH
#include <magic_enum/magic_enum.hpp>
NO_WARNINGS_POP

TokenStream::TokenStream(const std::vector<Token>& tokens) : m_tokens{ tokens }, m_index{ 0 }
{
    assert(!tokens.empty());
    assert(tokens.back().type == TokenType::TOKEN_EOF);
}

static const Token& Peek_Impl(const std::vector<Token>& tokens LIFETIME_BOUND, const size_t index, const uint32_t offset)
{
    return tokens[std::min(index + offset, tokens.size() - 1)];
}

const Token& TokenStream::Peek() const
{
    return Peek_Impl(m_tokens, m_index, 0);
}

const Token& TokenStream::PeekNext() const
{
    return Peek_Impl(m_tokens, m_index, 1);
}

bool TokenStream::Is(const TokenType type) const
{
    return Peek().type == type;
}

bool TokenStream::Match(const ConditionFunc& func) const
{
    return func(Peek().type);
}

const Token& TokenStream::Consume()
{
    const Token& token = Peek();

    if (token.type != TokenType::TOKEN_EOF)
        ++m_index;

    return token;
}

bool TokenStream::ConsumeIf(const TokenType type, Token& out)
{
    if (Is(type))
    {
        out = Consume();
        return true;
    }

    return false;
}

bool TokenStream::ConsumeIf(const ConditionFunc& func, Token& out)
{
    if (Match(func))
    {
        out = Consume();
        return true;
    }

    return false;
}

bool TokenStream::Expect(const TokenType type, Token& out)
{
    if (ConsumeIf(type, out))
    {
        return true;
    }

    LogError(Peek(), "Expected " + std::string(magic_enum::enum_name(type)));
    return false;
}

bool TokenStream::Expect(const ConditionFunc& func, Token& out, const std::string_view message)
{
    if (ConsumeIf(func, out))
    {
        return true;
    }

    LogError(Peek(), message);
    return false;
}

bool TokenStream::ExpectSeparator(Token& out)
{
    return Expect(IsSeparator, out, "Expected separator");
}

bool TokenStream::ExpectTerminatorOrEOF(Token& out)
{
    return Expect(IsTerminatorOrEOF, out, "Expected terminator or EOF");
}
