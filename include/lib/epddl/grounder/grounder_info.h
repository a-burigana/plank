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

#ifndef PLANK_GROUNDER_INFO_H
#define PLANK_GROUNDER_INFO_H

#include "../type-checker/context/context.h"
#include "variables_assignment.h"
#include "utils/label_storage.h"
#include "../../del/language/formulas.h"

namespace plank::epddl::grounder {
    struct grounder_info {
        type_checker::context context;
        variables_assignment assignment;
        del::atom_set facts;
        const del::language_ptr language;
        spec_error_managers err_managers;
        utils::label_storage_ptr label_storage;
        del::formula_storage_ptr formula_storage;
    };

    using grounder_info_ptr = std::shared_ptr<grounder_info>;
}

#endif //PLANK_GROUNDER_INFO_H
