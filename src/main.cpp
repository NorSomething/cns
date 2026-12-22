//ai generated file i just wanted it to print tokens to test stuff

#include "lexer.hpp"
#include "parser.hpp"
#include "ast_printer.hpp"
#include "code_gen.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <filesystem>

const char* tokenName(cns::token_type type) {
    using T = cns::token_type;

    switch (type) {
        case T::END_OF_FILE: return "EOF";
        case T::IDENTIFIER: return "IDENTIFIER";
        case T::NUMBER: return "NUMBER";
        case T::STRING_LITERAL: return "STRING";
        case T::CHAR_LITERAL: return "CHAR";

        case T::NAMESPACE: return "NAMESPACE";
        case T::USING: return "USING";

        case T::INT: return "INT";
        case T::CHAR: return "CHAR_TYPE";
        case T::FLOAT: return "FLOAT";
        case T::DOUBLE: return "DOUBLE";
        case T::VOID: return "VOID";
        case T::RETURN: return "RETURN";

        case T::SCOPE_RESOLUTION: return "SCOPE_RESOLUTION";

        case T::LEFT_BRACE: return "LEFT_BRACE";
        case T::RIGHT_BRACE: return "RIGHT_BRACE";
        case T::LEFT_PAREN: return "LEFT_PAREN";
        case T::RIGHT_PAREN: return "RIGHT_PAREN";

        case T::PLUS: return "PLUS";
        case T::MINUS: return "MINUS";
        case T::STAR: return "STAR";
        case T::SLASH: return "SLASH";

        case T::EQUAL: return "EQUAL";
        case T::EQUAL_EQUAL: return "EQUAL_EQUAL";

        case T::SEMICOLON: return "SEMICOLON";
        case T::COMMA: return "COMMA";

        default: return "OTHER";
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: cns <source.cns>\n";
        return 1;
    }

    std::ifstream file(argv[1]);

    if (!file) {
        std::cerr << "Could not open file: " << argv[1] << '\n';
        return 1;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    std::string source = buffer.str();

    try {
        cns::Lexer lexer(source);

        auto tokens = lexer.tokenize();

        for (const auto &token : tokens) {
            std::cout
                << token.line << ":"
                << token.column << " "
                << tokenName(token.type) << " "
                << "'" << token.lexeme << "'\n";
        }

        cns::parser parser(tokens);

        auto ast = parser.parse();

        std::cout << "\nParsing successful!\n";
        std::cout << "Top-level declarations: "
                  << ast.declarations.size() << '\n';

        cns::ast_printer printer;
        printer.print(ast);

        cns::code_generator generator;
        std::string generatedC = generator.generate(ast);

        std::filesystem::path outputPath = argv[1];
        outputPath.replace_extension(".C");

        std::ofstream outputFile(outputPath);
        if (!outputFile) {
            std::cerr << "Could not write output file: " << outputPath << '\n';
            return 1;
        }

        outputFile << generatedC;
        if (!outputFile) {
            std::cerr << "Failed while writing output file: " << outputPath << '\n';
            return 1;
        }

        std::cout << "Generated C code written to " << outputPath << '\n';

    } catch (const cns::LexError &error) {
        std::cerr
            << argv[1] << ":"
            << error.line << ":"
            << error.column << ": error: "
            << error.what() << '\n';

        return 1;
    } catch (const cns::parse_error &error) {
        std::cerr
            << argv[1] << ":"
            << error.line << ":"
            << error.column << ": error: "
            << error.what() << '\n';

        return 1;
    }

    return 0;
}
