#pragma once
#include "lexer/lexer.h"
#include "parser/fwd.h"
#include "utility/macros.h"

#include <memory>
#include <vector>

enum class PostfixType : uint8_t
{
    Call,
    Index,
    Slice,
    MemberAccess,
    Increment,
    Decrement
};

struct Postfix
{
    Token start;
    PostfixType type;

    Postfix(const Token& p_start, PostfixType p_type);
    Postfix(const Postfix&) = default;
    Postfix& operator=(const Postfix&) = default;
    virtual ~Postfix() = default;

    virtual std::ostream& Print(std::ostream& os LIFETIME_BOUND, ParserDepthT depth) const;
};

struct CallPostfix : Postfix
{
    using ArgumentList = std::vector<std::unique_ptr<Expression>>;

    ArgumentList arguments;

    explicit CallPostfix(const Token& p_start);

    std::ostream& Print(std::ostream& os LIFETIME_BOUND, ParserDepthT depth) const override;
};

struct IndexPostfix : Postfix
{
    std::unique_ptr<Expression> index;

    explicit IndexPostfix(const Token& p_start, std::unique_ptr<Expression>&& p_index);

    std::ostream& Print(std::ostream& os LIFETIME_BOUND, ParserDepthT depth) const override;
};

struct SlicePostfix : Postfix
{
    std::unique_ptr<Expression> first, last;

    explicit SlicePostfix(const Token& p_start, std::unique_ptr<Expression>&& p_begin, std::unique_ptr<Expression>&& p_end);

    std::ostream& Print(std::ostream& os LIFETIME_BOUND, ParserDepthT depth) const override;
};

struct MemberAccessPostfix : Postfix
{
    Token member;

    explicit MemberAccessPostfix(const Token& p_start, const Token& p_member);

    std::ostream& Print(std::ostream& os LIFETIME_BOUND, ParserDepthT depth) const override;
};

bool ParsePostfix(TokenStream& stream, std::unique_ptr<Postfix>& out);
bool ParseCallPostfix(TokenStream& stream, std::unique_ptr<Postfix>& out);
