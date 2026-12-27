#include "declarations.h"

#include "parser/parser.h"
#include "parser/expressions.h"
#include "parser/token_stream.h"
#include "parser/types.h"

#include "utility/strings.h"

std::ostream& Declaration::PrintName(std::ostream& os, const ParserDepthT depth) const
{
    PrintAtDepth(os, depth, "Name: '") << name.value << '\'';
    return os;
}

std::ostream& VariableDeclaration::Print(std::ostream& os, ParserDepthT depth) const
{
    PrintType(os,  depth++) << '\n';
    PrintStart(os, depth) << '\n';
    PrintAtDepth(os, depth, "IsConst: ") << (isConst ? "true" : "false") << '\n';
    PrintName(os, depth) << '\n';

    PrintAtDepth(os, depth, "Type:");
    if (type.has_value())
        type->Print(os << '\n', depth + 1);
    else
        os << " None";

    PrintAtDepth(os << '\n', depth, "Initializer:");
    if (initializer)
        initializer->Print(os << '\n', depth + 1);
    else
        os << " None";

    return os;
}

std::ostream& FunctionDeclaration::Print(std::ostream& os, ParserDepthT depth) const
{
    PrintType(os, depth++) << '\n';
    PrintStart(os, depth) << '\n';
    PrintName(os, depth) << '\n';

    PrintAtDepth(os, depth, "Type:");
    if (type.has_value())
        type->Print(os << '\n', depth + 1);
    else
        os << " None";

    PrintAtDepth(os << '\n', depth, "Parameters:");
    if (!parameters.empty())
    {
        for (const auto& parameter : parameters)
            parameter.Print(os << '\n', depth + 1);
    }
    else
    {
        os << " None";
    }

    PrintAtDepth(os << '\n', depth, "Body:\n");
    return body.Print(os, depth + 1);
}

std::ostream& TypeDeclaration::Print(std::ostream& os, ParserDepthT depth) const
{
    PrintType(os,  depth++) << '\n';
    PrintStart(os, depth) << '\n';
    PrintName(os, depth) << '\n';
    PrintAtDepth(os, depth, "Members:");
    if (!members.empty())
    {
        for (const auto& member : members)
            member.Print(os << '\n', depth + 1);
    }
    else
    {
        os << " None";
    }

    return os;
}

std::ostream& EnumElement::Print(std::ostream& os, const ParserDepthT depth) const
{
    PrintAtDepth(os, depth, "Name: ") << name.value << '\n';
    PrintAtDepth(os, depth, "Initializer:");
    if (initializer)
        return initializer->Print(os << '\n', depth + 1);

    os << " None";
    return os;
}

std::ostream& EnumDeclaration::Print(std::ostream& os, ParserDepthT depth) const
{
    PrintType(os,  depth++) << '\n';
    PrintStart(os, depth) << '\n';
    PrintName(os, depth) << '\n';
    PrintAtDepth(os, depth, "Type: ");
    if (type)
        os << type.GetValueString();
    else
        os << "None";

    for (size_t i = 0; i < elements.size(); ++i)
    {
        PrintAtDepth(os << '\n', depth, "Element ") << i << '\n';
        elements[i].Print(os, depth + 1);
    }

    return os;
}

std::ostream& AliasDeclaration::Print(std::ostream& os, ParserDepthT depth) const
{
    PrintType(os,  depth++) << '\n';
    PrintStart(os, depth) << '\n';
    PrintName(os, depth) << '\n';
    PrintAtDepth(os, depth, "Type:\n");
    return type.Print(os, depth + 1);
}

static ParseResult ParseVariableDeclaration(TokenStream& stream, std::unique_ptr<Declaration>& out)
{
    VariableDeclaration variable{};
    if (stream.ConsumeIf(TokenType::KW_CONST, variable.start))
        variable.isConst = true;

    if (!variable.isConst && stream.Is(TokenType::IDENTIFIER))
    {
        // Check ahead and potentially early out to handle ambiguity
        // with other statements that start with an identifier
        const Token next = stream.PeekNext();
        if (next.type != TokenType::OP_ASSIGN && next.type != TokenType::COLON)
            return ParseResult::None;
    }

    Token token;
    if (!stream.Expect(TokenType::IDENTIFIER, token))
        return ParseResult::Failure;

    if (!variable.isConst)
        variable.start = token;

    variable.name = token;

    if (stream.ConsumeIf(TokenType::COLON, token))
    {
        Type type;
        if (!ParseType(stream, type))
            return ParseResult::Failure;

        variable.type = std::move(type);
    }
    else
    {
        variable.type = std::nullopt;
    }

    if (!variable.type.has_value())
    {
        if (!stream.Expect(TokenType::OP_ASSIGN, token) || !RequireExpression(stream, variable.initializer) )
            return ParseResult::Failure;
    }
    else if (stream.ConsumeIf(TokenType::OP_ASSIGN, token) && !RequireExpression(stream, variable.initializer) )
    {
        return ParseResult::Failure;
    }

    out = std::make_unique<VariableDeclaration>(std::move(variable));
    return ParseResult::Success;
}

static bool RequireVariableDeclaration(TokenStream& stream, std::unique_ptr<Declaration>& out)
{
    const ParseResult result = ParseVariableDeclaration(stream, out);
    if (result == ParseResult::Success)
        return true;

    if (result == ParseResult::None)
        LogError(stream.Peek(), "Expected variable declaration");

    return false;
}

static ParseResult ParseFunctionDeclaration(TokenStream& stream, std::unique_ptr<Declaration>& out)
{
    FunctionDeclaration function{};
    if (!stream.Expect(TokenType::KW_FN, function.start))
        return ParseResult::Failure;

    if (!stream.Expect(TokenType::IDENTIFIER, function.name))
        return ParseResult::Failure;

    Token token;
    if (stream.ConsumeIf(TokenType::LPAREN, token))
    {
        bool isFirst = true;
        bool hasDefault = false;
        while (!stream.Is(TokenType::RPAREN))
        {
            if (!isFirst && !stream.Expect(TokenType::COMMA, token))
                return ParseResult::Failure;

            std::unique_ptr<Declaration> parameter;
            if (!RequireVariableDeclaration(stream, parameter))
                return ParseResult::Failure;

            auto& parameterDecl = static_cast<VariableDeclaration&>(*parameter);
            if (parameterDecl.initializer)
            {
                hasDefault = true;
            }
            else if (hasDefault)
            {
                LogError(parameterDecl.name, "Defaulted parameters must be last");
                return ParseResult::Failure;
            }

            function.parameters.emplace_back(std::move(parameterDecl));
            isFirst = false;
        }

        if (!stream.Expect(TokenType::RPAREN, token))
            return ParseResult::Failure;
    }

    if (stream.ConsumeIf(TokenType::COLON, token))
    {
        Type returnType;
        if (!ParseType(stream, returnType))
            return ParseResult::Failure;

        function.type = std::move(returnType);
    }
    else
    {
        function.type = std::nullopt;
    }

    if (!stream.ExpectSeparator(token))
        return ParseResult::Failure;

    if (token.type != TokenType::KW_END)
    {
        if (!ParseBlock(stream, function.body, function.start))
            return ParseResult::Failure;
    }

    out = std::make_unique<FunctionDeclaration>(std::move(function));
    return ParseResult::Success;
}

static ParseResult ParseTypeDeclaration(TokenStream& stream, std::unique_ptr<Declaration>& out)
{
    TypeDeclaration type{};
    if (!stream.Expect(TokenType::KW_TYPE, type.start))
        return ParseResult::Failure;

    Token token;
    if (!stream.Expect(TokenType::IDENTIFIER, type.name) || !stream.ExpectSeparator(token))
        return ParseResult::Failure;

    if (token.type == TokenType::TOKEN_EOF)
    {
        LogError(token, "Expected type member or end");
        return ParseResult::Failure;
    }

    while (token.type != TokenType::KW_END && !stream.ConsumeIf(TokenType::KW_END, token))
    {
        std::unique_ptr<Declaration> member;
        if (!RequireVariableDeclaration(stream, member))
            return ParseResult::Failure;

        if (!stream.ExpectSeparator(token))
            return ParseResult::Failure;

        type.members.emplace_back(std::move(static_cast<VariableDeclaration&>(*member)));
    }

    out = std::make_unique<TypeDeclaration>(std::move(type));
    return ParseResult::Success;
}

static ParseResult ParseEnumDeclaration(TokenStream& stream, std::unique_ptr<Declaration>& out)
{
    EnumDeclaration declaration{};
    if (!stream.Expect(TokenType::KW_ENUM, declaration.start))
        return ParseResult::Failure;

    if (!stream.Expect(TokenType::IDENTIFIER, declaration.name))
        return ParseResult::Failure;

    Token token;
    if (stream.ConsumeIf(TokenType::COLON, token))
    {
        Token type;
        const auto checkFunc = [](const TokenType t) { return t == TokenType::IDENTIFIER || IsNumericType(t); };
        if (!stream.Expect(checkFunc, type, "Expected identifier or built-in numeric type"))
            return ParseResult::Failure;

        declaration.type = type;
    }

    if (!stream.Expect(TokenType::TERMINATOR, token))
        return ParseResult::Failure;

    while (!stream.ConsumeIf(TokenType::KW_END, token))
    {
        EnumElement element;
        if (!stream.Expect(TokenType::IDENTIFIER, element.name))
            return ParseResult::Failure;

        if (stream.ConsumeIf(TokenType::OP_ASSIGN, token))
        {
            if (!RequireExpression(stream, element.initializer))
                return ParseResult::Failure;
        }
        else if (!IsSeparator(stream.Peek().type))
        {
            LogError(stream.Peek(), "Expected assignment or separator");
            return ParseResult::Failure;
        }

        if (!stream.Expect(TokenType::TERMINATOR, token))
            return ParseResult::Failure;

        declaration.elements.emplace_back(std::move(element));
    }

    if (declaration.elements.empty())
    {
        LogError(token, "Enum declaration must not be empty");
        return ParseResult::Failure;
    }

    out = std::make_unique<EnumDeclaration>(std::move(declaration));
    return ParseResult::Success;
}

static ParseResult ParseAliasDeclaration(TokenStream& stream, std::unique_ptr<Declaration>& out)
{
    AliasDeclaration alias{};
    if (!stream.Expect(TokenType::KW_ALIAS, alias.start))
        return ParseResult::Failure;

    if (!stream.Expect(TokenType::IDENTIFIER, alias.name))
        return ParseResult::Failure;

    Token token;
    if (!stream.Expect(TokenType::OP_ASSIGN, token))
        return ParseResult::Failure;

    if (!ParseType(stream, alias.type))
        return ParseResult::Failure;

    out = std::make_unique<AliasDeclaration>(std::move(alias));
    return ParseResult::Success;
}

ParseResult ParseDeclaration(TokenStream& stream, std::unique_ptr<Declaration>& out)
{
    switch (stream.Peek().type)
    {
    case TokenType::KW_CONST:
    case TokenType::IDENTIFIER:
        return ParseVariableDeclaration(stream, out);
    case TokenType::KW_FN:
        return ParseFunctionDeclaration(stream, out);
    case TokenType::KW_TYPE:
        return ParseTypeDeclaration(stream, out);
    case TokenType::KW_ENUM:
        return ParseEnumDeclaration(stream, out);
    case TokenType::KW_ALIAS:
        return ParseAliasDeclaration(stream, out);
    default:
        return ParseResult::None;
    }
}

bool RequireDeclaration(TokenStream& stream, std::unique_ptr<Declaration>& out)
{
    const ParseResult result = ParseDeclaration(stream, out);

    if (result == ParseResult::Success)
        return true;

    if (result == ParseResult::None)
        LogError(stream.Peek(), "Expected declaration");

    return false;
}
