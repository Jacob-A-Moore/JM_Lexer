#include "Token.h"
#include <string>

//constructor for string values
Token::Token(Token::TokenType type, const std::string& value): type(type), token_value(value)
{
};

std::string Token::get_type() const
{
    std::string type_string;
    switch(type)
    {
        case TokenType::LEFT_BRACE:
            type_string = "LEFT_BRACE";
            break;
        case TokenType::RIGHT_BRACE:
            type_string = "RIGHT_BRACE";
            break;
        case TokenType::LEFT_BRACKET:
            type_string = "LEFT_BRACKET";
            break;
        case TokenType::RIGHT_BRACKET:
            type_string = "RIGHT_BRACKET";
            break;
        case TokenType::COLON:
            type_string = "COLON";
            break;
        case TokenType::COMMA:
            type_string = "COMMA";
            break;
        case TokenType::SPACE:
            type_string = "SPACE";
            break;
        case TokenType::NUMBER:
            type_string = "NUMBER";
            break;
        case TokenType::TRUE_TOKEN:
            type_string = "TRUE_TOKEN";
            break;
        case TokenType::FALSE_TOKEN:
            type_string = "FALSE_TOKEN";
            break;
        case TokenType::NULL_TOKEN:
            type_string = "NULL_TOKEN";
            break;
        case TokenType::END_OF_FILE:
            type_string = "END_OF_FILE";
            break;
    }
    return type_string;
}

//accessor for string values
std::string Token::get_value() const
{
    return token_value;
}