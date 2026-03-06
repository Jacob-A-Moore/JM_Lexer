#ifndef TOKEN_H
#define TOKEN_H

//imports
#include <string>
class Token
{
    public:
        enum class TokenType
        {
            LEFT_BRACE,
            RIGHT_BRACE,
            LEFT_BRACKET,
            RIGHT_BRACKET,
            COLON,
            COMMA,
            SPACE,
            STRING,
            NUMBER,
            TRUE_TOKEN,
            FALSE_TOKEN,
            NULL_TOKEN,
            END_OF_FILE
        };

        Token(TokenType t, const std::string& value);
        //accessors
        std::string get_type() const;
        std::string get_value() const;
    private:
        TokenType type;
        std::string token_value;
        
};
#endif
    