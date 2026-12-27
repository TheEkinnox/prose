#include "postfix.h"

#include "parser/expressions.h"
#include "parser/parser.h"
#include "parser/token_stream.h"

#include "utility/strings.h"

NO_WARNINGS_PUSH
#include <magic_enum/magic_enum.hpp>
NO_WARNINGS_POP

Postfix::Postfix(const Token& p_start, const PostfixType p_type) : start(p_start), type(p_type)
{
}

std::ostream& Postfix::Print(std::ostream& os, ParserDepthT depth) const
{
    PrintAtDepth(os, depth++, magic_enum::enum_name(type));
    PrintAtDepth(os << '\n', depth, "Start: ") << start;
    return os;
}

CallPostfix::CallPostfix(const Token& p_start) : Postfix(p_start, PostfixType::Call)
{
}

std::ostream& CallPostfix::Print(std::ostream& os, ParserDepthT depth) const
{
    Postfix::Print(os, depth++) << '\n';
    PrintAtDepth(os, depth, "Arguments:");

    if (arguments.empty())
        return os << " None";

    for (const auto& argument : arguments)
        argument->Print(os << '\n', depth + 1);

    return os;
}

IndexPostfix::IndexPostfix(const Token& p_start, std::unique_ptr<Expression>&& p_index) : Postfix(p_start, PostfixType::Index), index(std::move(p_index))
{
}

std::ostream& IndexPostfix::Print(std::ostream& os, ParserDepthT depth) const
{
    Postfix::Print(os, depth++) << '\n';
    return index->Print(os, depth);
}

SlicePostfix::SlicePostfix(const Token& p_start, std::unique_ptr<Expression>&& p_begin, std::unique_ptr<Expression>&& p_end)
    : Postfix(p_start, PostfixType::Slice), first(std::move(p_begin)), last(std::move(p_end))
{
}

std::ostream& SlicePostfix::Print(std::ostream& os, ParserDepthT depth) const
{
    Postfix::Print(os, depth++) << '\n';
    PrintAtDepth(os, depth, "First:");
    if (first)
        first->Print(os << '\n', depth + 1);
    else
        os << " None";

    PrintAtDepth(os << '\n', depth, "Last:");
    if (last)
        last->Print(os << '\n', depth + 1);
    else
        os << " None";

    return os;
}

MemberAccessPostfix::MemberAccessPostfix(const Token& p_start, const Token& p_member) : Postfix(p_start, PostfixType::MemberAccess), member(p_member)
{
}

std::ostream& MemberAccessPostfix::Print(std::ostream& os, ParserDepthT depth) const
{
    Postfix::Print(os, depth++) << '\n';
    PrintAtDepth(os, depth, "Member: '") << member.value << '\'';
    return os;
}

bool ParseCallPostfix(TokenStream& stream, std::unique_ptr<Postfix>& out)
{
    out = nullptr;

    Token token;
    if (!stream.Expect(TokenType::LPAREN, token))
        return false;

    CallPostfix call(token);
    token = stream.Peek();

    bool isFirst = true;
    while (token.type != TokenType::RPAREN)
    {
        if (!isFirst && !stream.Expect(TokenType::COMMA, token))
            return false;

        std::unique_ptr<Expression> argument;
        if (!RequireExpression(stream, argument))
            return false;

        call.arguments.emplace_back(std::move(argument));
        token = stream.Peek();
        isFirst = false;
    }

    out = std::make_unique<CallPostfix>(std::move(call));
    return stream.Expect(TokenType::RPAREN, token);
}

static bool ParseIndexOrSlicePostfix(TokenStream& stream, std::unique_ptr<Postfix>& out)
{
    out = nullptr;
    Token token;
    if (!stream.Expect(TokenType::LBRACKET, token))
        return false;

    Token startToken = token;
    token = stream.Peek();

    std::unique_ptr<Expression> indexOrFirst;
    if (token.type != TokenType::COLON && !RequireExpression(stream, indexOrFirst))
        return false;

    if (stream.ConsumeIf(TokenType::COLON, token))
    {
        token = stream.Peek();

        std::unique_ptr<Expression> last;
        if (token.type != TokenType::RBRACKET && !RequireExpression(stream, last))
            return false;

        out = std::make_unique<SlicePostfix>(startToken, std::move(indexOrFirst), std::move(last));
    }
    else
    {
        out = std::make_unique<IndexPostfix>(startToken, std::move(indexOrFirst));
    }

    return stream.Expect(TokenType::RBRACKET, token);
}

static bool ParseMemberAccessPostfix(TokenStream& stream, std::unique_ptr<Postfix>& out)
{
    out = nullptr;
    Token token;

    if (!stream.Expect(TokenType::DOT, token))
        return false;
    Token startToken = token;

    if (!stream.Expect(TokenType::IDENTIFIER, token))
        return false;

    out = std::make_unique<MemberAccessPostfix>(startToken, token);
    return true;
}

bool ParsePostfix(TokenStream& stream, std::unique_ptr<Postfix>& out)
{
    out = nullptr;
    switch (stream.Peek().type)
    {
    case TokenType::LPAREN:
        if (!ParseCallPostfix(stream, out))
            return false;
        break;
    case TokenType::LBRACKET:
        if (!ParseIndexOrSlicePostfix(stream, out))
            return false;
        break;
    case TokenType::DOT:
        if (!ParseMemberAccessPostfix(stream, out))
            return false;
        break;
    case TokenType::OP_INC:
        out = std::make_unique<Postfix>(stream.Consume(), PostfixType::Increment);
        break;
    case TokenType::OP_DEC:
        out = std::make_unique<Postfix>(stream.Consume(), PostfixType::Decrement);
        break;
    default:
        break;
    }

    return out != nullptr;
}
