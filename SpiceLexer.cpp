//
// Created by Dakota Schaeffer on 7/9/26.
//

#include "SpiceLexer.hpp"

namespace SpiceLexer {
    std::vector<SpiceToken> SpiceLexer::scanTokens() {
        while (!SpiceLexer::isAtEnd()) {
            start = current;
            scanToken();
            //std::cout << source.substr(start, current) << std::endl;
        }

        tokens.emplace_back(TokenType::END, "", SpiceGrrlLiteral::Literal::null(), line, 0, current);
        return tokens;
    }
}