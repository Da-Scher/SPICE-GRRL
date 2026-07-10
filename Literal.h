//
// Created by Dakota Schaeffer on 7/9/26.
//

#ifndef SPICE_GRRL_LITERAL_H
#define SPICE_GRRL_LITERAL_H

#include <string>

namespace SpiceGrrlLiteral {
    enum class LiteralKind {
        Null,
        Number,
        String
    };

    struct Literal {
        LiteralKind kind;
        double number;
        std::string string;

        static Literal null() {
            return {LiteralKind::Null, 0, "NULL"};
        }
        static Literal integer(double number) {
            return {LiteralKind::Number, number, std::to_string(number)};
        }
        static Literal str(std::string string) {
            return {LiteralKind::String, 0, std::move(string)};
        }
    };
}
#endif //SPICE_GRRL_LITERAL_H
