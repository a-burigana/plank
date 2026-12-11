// MIT License
//
// Copyright (c) 2022 Alessandro Burigana and Francesco Fabiano
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#ifndef PLANK_STRING_GROUNDER_H
#define PLANK_STRING_GROUNDER_H

#include <string>
#include <del/language/formulas.h>
#include <epddl/grounder/grounder_info.h>
#include <epddl/grounder/formulas/formulas_and_lists_grounder.h>
#include <epddl/grounder/initial_state/explicit_initial_state_grounder.h>
#include <epddl/parser/common/formulas_parser.h>
#include <epddl/parser/problems/init/explicit_initial_state_parser.h>
#include <epddl/type-checker/common/formulas_and_lists_type_checker.h>
#include <epddl/type-checker/problems/initial_states_type_checker.h>

namespace plank::epddl::grounder {
    class string_grounder {
    public:
        static del::formula_id ground_formula(
            const std::string &f_str,
            grounder_info &info
        ) {
            auto error_manager = std::make_shared<epddl::error_manager>(true);
            parser::parser_helper helper(f_str, error_manager, false);

            const ast::formula_ptr f = parser::formulas_parser::parse_formula(helper, parser::formula_type::cli_user_formula);
            type_checker::formulas_and_lists_type_checker::check_formula(f, info.context, error_manager);
            return grounder::formulas_and_lists_grounder::build_formula(f, info);
        }

        static del::state_ptr ground_state(
            const std::string &s_str,
            grounder_info &info
        ) {
            auto error_manager = std::make_shared<epddl::error_manager>(true);
            parser::parser_helper helper(s_str, error_manager, false);

            const ast::explicit_initial_state_ptr s = parser::explicit_initial_state_parser::parse(helper);
            type_checker::initial_states_type_checker::check_state(s, info.context, error_manager);

            return grounder::explicit_initial_state_grounder::build_initial_state(s, info);
        }
    };
}

#endif //PLANK_STRING_GROUNDER_H
