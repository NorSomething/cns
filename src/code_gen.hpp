#pragma once

#include "ast.hpp"

#include <sstream>
#include <string>
#include <vector>

namespace cns {


class code_generator {
    public:
        std::string generate(const translation_unit &unit);

    private:
        std::ostringstream output;
        std::vector<std::string> namespace_stack; //stack of t he name of the namespaces <name> = {} stuff
        int indent_level = 0;

        void emit_indent();
        void emit_declaration(const declaration &declaration);
        void emit_function(const function_declr &function);
        void emit_variable(const variable_declr &variable);

        void emit_statement(const stmt &staement);
        void emit_expression(const expr &expression);

        std::string mangle(const std::vector<std::string> &parts) const;
        std::string current_qualified_name(const std::string &name) const;

};


}
