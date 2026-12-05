#pragma once

#include "ast.hpp"
#include <iostream>

namespace cns {

class ast_printer {
    public:
        void print(const translation_unit &unit);

    private:
        int indent_level = 0;

        void print_declaration(const declaration &decl);
        void print_statement(const stmt &statement);
        void print_expression(const expr &expression);

        void print_indent() const;
};



}
