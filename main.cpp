#include "Token.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <iterator>
#include <string>


int main()
{
    std::ifstream in_file("./pokemon.JSON");
    std::string json
    {
        std::istreambuf_iterator<char>(in_file), 
        std::istreambuf_iterator<char>()
    };

    std::vector<Token> tokens;


    for(int i = 0; i < json.size(); i++)
    {
        switch(json[i])
        {
            case '{':
                tokens.emplace_back(Token::TokenType::LEFT_BRACE, std::string(1, json[i]));
                break;

            case '}':
                tokens.emplace_back(Token::TokenType::RIGHT_BRACE, std::string(1, json[i]));
                break;

            case '[':
                tokens.emplace_back(Token::TokenType::LEFT_BRACKET, std::string(1, json[i]));
                break;

            case ']':
                tokens.emplace_back(Token::TokenType::RIGHT_BRACKET, std::string(1, json[i]));
                break;

            case ':':
                tokens.emplace_back(Token::TokenType::COLON, std::string(1, json[i]));
                break;
                
            case ',':
                tokens.emplace_back(Token::TokenType::COMMA, std::string(1, json[i]));
                break;

            case ' ':
                tokens.emplace_back(Token::TokenType::SPACE, std::string(1, json[i]));
                break;

            case '"':
            {
                int start = ++i;
                while(i < json.size() && json[i] != '"')
                {
                    i++;
                }
                tokens.emplace_back(Token::TokenType::STRING, json.substr(start, i - start));
                break;
            }
                default:
                    //checks for numerical values in the JSON
                    if(std::isdigit(json[i]))
                    {
                        int start = i;//equal to the starting position since i == first digit
                        while( i < json.size() && std::isdigit(json[i]))
                        {
                            i++;
                        }

                        if(i < json.size() && json[i] == '.')
                        {
                            i++; //iterate over '.' char to get rest of numbers
                            while( i < json.size() && std::isdigit(json[i]))
                            {
                                i++;
                            }   
                        }
                        tokens.emplace_back(Token::TokenType::NUMBER, json.substr(start, i - start));
                    }
                    //checks for plain text JSON representation of bool
                    if(std::isalpha(json[i]))
                    {
                        int start = i;
                        while(i < json.size() && std::isalpha(json[i]))
                        {
                            i++;
                        }

                        std::string keyword = json.substr(start, i - start);
                        if(keyword == "true")
                        {
                            tokens.emplace_back(Token::TokenType::TRUE_TOKEN, keyword);
                        }
                        else if(keyword == "false")
                        {
                            tokens.emplace_back(Token::TokenType::FALSE_TOKEN, keyword);
                        }
                        else
                        {
                            tokens.emplace_back(Token::TokenType::NULL_TOKEN, keyword);
                        }
                    }
                    //checks for EOF character
                    if(json[i] == EOF)
                    {
                        tokens.emplace_back(Token::TokenType::END_OF_FILE, std::string(1, json[i]));
                    }

        }
    }

    for(Token t: tokens)
    {
        std::cout << t.get_type() << '(' << t.get_value() << ')' << std::endl;
    }
}