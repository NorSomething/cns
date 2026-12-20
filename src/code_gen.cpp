#include "code_gen.hpp"
#include "ast.hpp"
#include "lexer.hpp"

#include <ratio>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

namespace cns {

std::string code_generator::generate(const translation_unit &unit) {

    //reset generator
    output.str("");
    output.clear();

    namespace_stack.clear();
    indent_level = 0;

    for (const auto &declaration : unit.declarations) {

        emit_declaration(*declaration);
        output << "\n";

    }

    return output.str();

}

void code_generator::emit_indent() {

    for (int i = 0; i < indent_level; i++) {
        output << "    ";
    }

}

std::string code_generator::mangle(const std::vector<std::string> &parts) const {

    std::string result = "cns_";

    for (int i = 0; i < parts.size(); i++) {
        if (i > 0)
            result += "__";

        result += parts[i];
    }

    return result;

}

std::string code_generator::current_qualified_name(const std::string &name) const {

    //put current namespace stack into parts vecotr
    std::vector<std::string> parts = namespace_stack;
    parts.push_back(name);

    return mangle(parts);

}

//for delcarations
void code_generator::emit_declaration(const declaration &declaration) {

    std::visit([this](const auto &node) {

        using T = std::decay_t<decltype(node)>;

        if constexpr (std::is_same_v<T, namespace_declr>) {

            //go inside namespace
            namespace_stack.push_back(node.name);

            for (const auto &declaration : node.declarations) {
                emit_declaration(*declaration);
            }

            //come outside namepsace
            namespace_stack.pop_back();

        }

        else if constexpr (std::is_same_v<T, function_declr>) {
            emit_function(node);
        }

        else if constexpr (std::is_same_v<T, variable_declr>) {
            emit_variable(node);
        }

    }, declaration.node);

}

//funcs
void code_generator::emit_function(const function_declr &function) {

    emit_indent();

    output << function.return_type << " ";

    //func name acc to namespace
    if (namespace_stack.empty())
        output << function.name;
    else
        output << current_qualified_name(function.name);


    output << "(";

    //now function parameters
    for (int i = 0; i < function.parameters.size(); i++) {

        if (i > 0)
            output << ", ";

        output << function.parameters[i].type << " " << function.parameters[i].name;

    }

    if (function.parameters.empty()) {
        output << "void";
    }

    output << ")";

    //func body
    if (function.body) {
        output << " ";
        emit_statement(*function.body);
    }
    else {
       output << ";\n";
    }

}

//global vars
void code_generator::emit_variable(const variable_declr &variable) {

    emit_indent();

    output << variable.type << " ";

    if (namespace_stack.empty())
        output << variable.name;
    else
        output << current_qualified_name(variable.name);

    if (variable.initializer) {
        output << " = ";
        emit_expression(*variable.initializer);
    }

    output << ";\n";


}

//statements
void code_generator::emit_statement(const stmt &statement) {

    std::visit([this](const auto &node) {

        using T = std::decay_t<decltype(node)>;

        if constexpr (std::is_same_v<T, return_stmt>) {

            emit_indent();
            output << "return";

            if (node.value) {
                output << " ";
                emit_expression(*node.value);
            }

            output << ";\n";

        }

        else if constexpr (std::is_same_v<T, expr_stmt>) {

           emit_indent();
           emit_expression(*node.expression);
           output << ";\n";

        }

        else if constexpr (std::is_same_v<T, var_declr_stmt>) {

            emit_indent();

            output << node.type << " " << node.name;

            if (node.initializer) {
                output << " = ";
                emit_expression(*node.initializer);
            }

            output << ";\n";

        }

        else if constexpr (std::is_same_v<T, compound_stmt>) {

            emit_indent();
            output << "{\n";

            indent_level++;

            for (const auto &child : node.statements) {
                emit_statement(*child);
            }

            indent_level--;

            emit_indent();
            output << "}\n";

        }

    }, statement.node);

}


//exprs
void code_generator::emit_expression(const expr &expression) {

    std::visit([this](const auto &node) {

        using T = std::decay_t<decltype(node)>;

        if constexpr (std::is_same_v<T, num_expr>) {
            output << node.value;
        }

        else if constexpr (std::is_same_v<T, str_expr>) {
            output << node.value;
        }

        else if constexpr (std::is_same_v<T, name_expr>) {

            if (node.parts.size() > 1) {
                //alr as a name thingy then add onto that
                output << mangle(node.parts);
            }
            else if (!node.parts.empty()) {
                output << node.parts[0];
            }


        }

        else if constexpr (std::is_same_v<T, unary_expr>) {

        output << "(" << node.op;
        emit_expression(*node.operand);
        output << ")";

        }

        else if constexpr ((std::is_same_v<T, binary_expr>)) {

            output << "(";
            emit_expression(*node.left);
            output << " " << node.op << " ";
            emit_expression(*node.right);
            output << ")";

        }

        else if constexpr (std::is_same_v<T, call_expr>) {

            emit_expression(*node.callee);

            output << "(";

            for (std::size_t i = 0; i < node.args.size(); i++) {

                if (i > 0) {
                    output << ", ";
                }

                emit_expression(*node.args[i]);

            }

            output << ")";

        }

    }, expression.node);

}

}
