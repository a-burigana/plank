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

#ifndef PLANK_FILE_GROUNDER_H
#define PLANK_FILE_GROUNDER_H

#include "grounder_helper.h"
#include <epddl/parser/file_parser.h>
#include <epddl/type-checker/type_checker.h>

namespace plank::epddl::grounder {
    class file_grounder {
    public:
        [[nodiscard]] static std::pair<del::planning_task_ptr, grounder_info_ptr>
        ground_planning_specification(
            const parser::specification_paths &spec_paths,
            const bool silence_warnings = false
        ) {
            try {
                auto [spec, err_managers] = parser::file_parser::parse_planning_specification(spec_paths, silence_warnings);
                auto context = type_checker::do_semantic_check(spec, err_managers);
                auto [task, info] = grounder_helper::ground(spec, context, err_managers);

                return {
                    std::make_shared<del::planning_task>(std::move(task)),
                    std::make_shared<grounder_info>(std::move(info))
                };
            } catch (EPDDLException &e) {
                std::cout << std::endl << e.what();
            } catch (...) {
                std::cout << std::endl << "Unexpected error. Please contact the developers.";
            }
            return {};
        }
    };
}

#endif //PLANK_FILE_GROUNDER_H
