#include "types.h"

#include "parser/expressions.h"
#include "parser/parser.h"
#include "parser/token_stream.h"

#include "utility/strings.h"

NO_WARNINGS_PUSH
#include <magic_enum/magic_enum.hpp>
NO_WARNINGS_POP

TypeModifier::TypeModifier(const Token& p_start, const ModifierType p_type) : start(p_start), type(p_type)
{
}

std::ostream& TypeModifier::Print(std::ostream& os, ParserDepthT depth) const
{
    PrintAtDepth(os, depth++, magic_enum::enum_name(type));
    PrintAtDepth(os << '\n', depth, "Start: ") << start;
    return os;
}

FixedArrayModifier::FixedArrayModifier(const Token& p_start, std::unique_ptr<Expression>&& p_size) : TypeModifier(p_start, ModifierType::FixedArray), size(std::move(p_size))
{
}

std::ostream& FixedArrayModifier::Print(std::ostream& os, ParserDepthT depth) const
{
    TypeModifier::Print(os, depth++) << '\n';
    return size->Print(os, depth);
}

std::ostream& Type::Print(std::ostream& os, const ParserDepthT depth) const
{
    PrintAtDepth(os, depth, "Base: ") << base.value << '\n';

    PrintAtDepth(os, depth, "Modifiers:");
    if (modifiers.empty())
        return os << " None";

    for (const auto& modifier : modifiers)
        modifier->Print(os << '\n', depth + 1);

    return os;
}

CLANG_IGNORE_WARNING_PUSH("-Wlifetime-safety-invalidation")
static bool ParseModifier(TokenStream& stream, std::unique_ptr<TypeModifier>& out)
{
    out.reset();

    Token token;
    if (stream.ConsumeIf(TokenType::OP_STAR, token))
    {
        out = std::make_unique<TypeModifier>(token, ModifierType::Pointer);
    }
    else if (stream.ConsumeIf(TokenType::OP_BITWISE_AND, token))
    {
        out = std::make_unique<TypeModifier>(token, ModifierType::Reference);
    }
    else if (stream.Is(TokenType::LBRACKET))
    {
        const Token start = stream.Consume();

        token = stream.Peek();
        if (token.type == TokenType::RBRACKET)
        {
            stream.Consume();
            out = std::make_unique<TypeModifier>(start, ModifierType::DynamicArray);
        }
        else if (token.type == TokenType::COLON)
        {
            stream.Consume();

            if (!stream.Expect(TokenType::RBRACKET, token))
                return false;

            out = std::make_unique<TypeModifier>(start, ModifierType::Slice);
        }
        else
        {
            std::unique_ptr<Expression> arrSize;

            if (!RequireExpression(stream, arrSize)  || !stream.Expect(TokenType::RBRACKET, token))
                return false;

            out = std::make_unique<FixedArrayModifier>(start, std::move(arrSize));
        }
    }

    return out != nullptr;
}
CLANG_IGNORE_WARNING_POP

bool ParseType(TokenStream& stream, Type& out)
{
    Type type;

    const auto checkFunc = [](const TokenType t) { return t == TokenType::IDENTIFIER || IsBuiltInType(t); };
    if (!stream.Expect(checkFunc, type.base, "Expected built-in type or identifier"))
        return false;

    std::unique_ptr<TypeModifier> modifier;
    while (ParseModifier(stream, modifier))
        type.modifiers.emplace_back(std::move(modifier));

    if (type.base)
        out = std::move(type);

    return true;
}

bool IsArrayModifier(const ModifierType type)
{
    return type == ModifierType::DynamicArray || type == ModifierType::FixedArray;
}
