#include "ast_printer.hpp"
#include "ast.hpp"

#include <iostream>
#include <string>
#include <type_traits>
#include <variant>

namespace cns {

void ast_printer::print_indent() const {

    for (int i = 0; i < indent_level; i++) {
        std::cout << " ";
    }

}

void ast_printer::print(const translation_unit &unit) {
    //entry point for the printer i think (i hope)

    std::cout << "Translation Unit here: \n";

    indent_level++;
    for (const auto &declaration : unit.declarations) {
        print_declaration(*declaration);
    }

    indent_level--;

}

void ast_printer::print_declaration(const declaration &decl) {

    print_indent();

    std::visit([this](const auto &node) {
        using T = std::decay_t<decltype(node)>;

        //compile time if else :0
        if constexpr (std::is_same_v<T, namespace_declr>) {

            std::cout << "Namespace declaration: " << node.name << '\n';

            indent_level++;
            for (const auto &declaration : node.declarations) {
                print_declaration(*declaration);
            }
            indent_level--;
        }
        else if constexpr (std::is_same_v<T, function_declr>) {
            std::cout << "Function declaration: " << node.return_type << " " << node.name << '\n';

            indent_level++;
            print_indent();
            std::cout << "Parameters:\n";

            indent_level++;
            for (const auto &param : node.parameters) {
                print_indent();
                std::cout << param.type << " " << param.name << '\n';
            }
            indent_level--;

            if (node.body) {
                print_statement(*node.body);
            } else {
                print_indent();
                std::cout << "Prototype\n";
            }

            indent_level--;
        }
        else if constexpr (std::is_same_v<T, variable_declr>) {

            std::cout << "Variable declaration: " << node.type << " " << node.name << '\n';

            if (node.initializer) {
                indent_level++;
                print_expression(*node.initializer);
                indent_level--;
            }
        }

    }, decl.node);

}


void ast_printer::print_statement(const stmt &statement) {

    print_indent();

    std::visit([this](const auto &node) {
        
            using T = std::decay_t<decltype(node)>;
            
            if constexpr (std::is_same_v<T, return_stmt>) {

                std::cout << "return stmt\n";

                if (node.value) {
                    indent_level++;
                    print_expression(*node.value);
                    indent_level--;
                }

            }

            else if constexpr (std::is_same_v<T, expr_stmt>) {

                std::cout << "Expression statement\n";

                indent_level++;
                print_expression(*node.expression);
                indent_level--;
            }

            else if constexpr (std::is_same_v<T, var_declr_stmt>) {

                std::cout << "Variable declaration statement: " << node.type << " " << node.name << '\n';

                if (node.initializer) {
                    indent_level++;
                    print_expression(*node.initializer);
                    indent_level--;
                }
            }

            else if constexpr (std::is_same_v<T, compound_stmt>) {

                std::cout << "compound_stmt\n";

                indent_level++;
                for (const auto &statement : node.statements) {
                    print_statement(*statement);
                }

                indent_level--;
           
            }

    }, statement.node);

}

void ast_printer::print_expression(const expr &expression) {
    
    print_indent();

    std::visit([this](const auto& node) {
        using T = std::decay_t<decltype(node)>;

        if constexpr (std::is_same_v<T, num_expr>) {

            std::cout << "Number expression: " << node.value << '\n';

        }

        else if constexpr (std::is_same_v<T, str_expr>) {

            std::cout << "String expression: " << node.value << '\n';

        }
        
        else if constexpr (std::is_same_v<T, name_expr>) {

            std::cout << "Name expression: ";

            for (size_t i = 0; i < node.parts.size(); i++) {
                if (i > 0)
                    std::cout << "::";

                std::cout << node.parts[i];
            }

            std::cout << '\n';

        }

        else if constexpr (std::is_same_v<T, unary_expr>) {

            std::cout << "Unary expression: " << node.op << '\n';

            indent_level++;
            print_expression(*node.operand);
            indent_level--;

        }
        else if constexpr (std::is_same_v<T, binary_expr>) {

            std::cout << "Binary expression: " << node.op << '\n';

            indent_level++;

            print_expression(*node.left);
            print_expression(*node.right);

            indent_level--;

        }
        else if constexpr (std::is_same_v<T, call_expr>) {

            std::cout << "Call expression\n";

            indent_level++;

            print_indent();
            std::cout << "Callee:\n";

            indent_level++;
            print_expression(*node.callee);
            indent_level--;

            print_indent();
            std::cout << "Arguments:\n";

            indent_level++;

            for (const auto& argument : node.args) {
                print_expression(*argument);
            }

            indent_level -= 2;
        }

    }, expression.node);
}

} // namespace cns

