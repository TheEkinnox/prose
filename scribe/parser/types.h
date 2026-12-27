#pragma once
#include "lexer/lexer.h"

#include "parser/fwd.h"

#include "utility/macros.h"

#include <cstdint>
#include <memory>
#include <vector>

enum class ModifierType : uint8_t
{
    Pointer,
    Reference,
    FixedArray,
    DynamicArray,
    Slice
};

struct TypeModifier
{
    Token start;
    ModifierType type;

    explicit TypeModifier(const Token& p_start, ModifierType p_type);
    TypeModifier(const TypeModifier&) = default;
    TypeModifier& operator=(const TypeModifier&) = default;
    virtual ~TypeModifier() = default;

    virtual std::ostream& Print(std::ostream& os LIFETIME_BOUND, ParserDepthT depth) const;
};

struct FixedArrayModifier : TypeModifier
{
    std::unique_ptr<Expression> size;

    explicit FixedArrayModifier(const Token& p_start, std::unique_ptr<Expression>&& p_size);

    std::ostream& Print(std::ostream& os LIFETIME_BOUND, ParserDepthT depth) const override;
};

struct Type
{
    using ModifierList = std::vector<std::unique_ptr<TypeModifier>>;

    Token base;
    ModifierList modifiers;

    std::ostream& Print(std::ostream& os LIFETIME_BOUND, ParserDepthT depth) const;
};

bool ParseType(TokenStream& stream, Type& out);
bool IsArrayModifier(ModifierType type);
