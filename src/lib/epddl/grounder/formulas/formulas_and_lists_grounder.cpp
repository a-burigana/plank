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

#include "epddl/grounder/formulas/formulas_and_lists_grounder.h"
#include "epddl/grounder/language_grounder.h"
#include <algorithm>
#include <memory>
#include <variant>

using namespace plank;
using namespace plank::epddl;
using namespace plank::epddl::grounder;

del::formula_id formulas_and_lists_grounder::build_goal(const planning_specification &spec, grounder_info &info) {
    const auto &[problem, domain, libraries] = spec;
    del::formula_id_deque fs_ids;

    for (const ast::problem_item &item : problem->get_items())
        if (std::holds_alternative<ast::goal_decl_ptr>(item))
            fs_ids.emplace_back(formulas_and_lists_grounder::build_formula(
                    std::get<ast::goal_decl_ptr>(item)->get_goal(), info));

    return fs_ids.size() == 1
        ? fs_ids.front()
        : info.formula_storage->emplace(del::and_formula(std::move(fs_ids), info.formula_storage));
}

del::formula_id formulas_and_lists_grounder::build_formula(const ast::formula_ptr &f, grounder_info &info) {
    return std::visit([&](auto &&arg) {
        return formulas_and_lists_grounder::build_formula(arg, info);
    }, f);
}

del::formula_id formulas_and_lists_grounder::build_formula(const ast::true_formula_ptr &f, grounder_info &info) {
    return info.formula_storage->emplace(del::true_formula());
}

del::formula_id formulas_and_lists_grounder::build_formula(const ast::false_formula_ptr &f, grounder_info &info) {
    return info.formula_storage->emplace(del::false_formula());
}

del::formula_id formulas_and_lists_grounder::build_formula(const ast::predicate_formula_ptr &f, grounder_info &info) {
    return info.formula_storage->emplace(del::atom_formula(language_grounder::get_predicate_id(f->get_predicate(), info)));
}

del::formula_id formulas_and_lists_grounder::build_formula(const ast::eq_formula_ptr &f, grounder_info &info) {
    if (language_grounder::get_term_id(f->get_first_term(), info) ==
        language_grounder::get_term_id(f->get_second_term(), info))
        return info.formula_storage->emplace(del::true_formula());
    else
        return info.formula_storage->emplace(del::false_formula());
}

del::formula_id formulas_and_lists_grounder::build_formula(const ast::neq_formula_ptr &f, grounder_info &info) {
    if (language_grounder::get_term_id(f->get_first_term(), info) !=
        language_grounder::get_term_id(f->get_second_term(), info))
        return info.formula_storage->emplace(del::true_formula());
    else
        return info.formula_storage->emplace(del::false_formula());
}

del::formula_id formulas_and_lists_grounder::build_formula(const ast::not_formula_ptr &f, grounder_info &info) {
    return info.formula_storage->emplace(del::not_formula(
            formulas_and_lists_grounder::build_formula(f->get_formula(), info), info.formula_storage));
}

del::formula_id formulas_and_lists_grounder::build_formula(const ast::and_formula_ptr &f, grounder_info &info) {
    del::formula_id_deque fs_ids;

    for (const ast::formula_ptr &f_ : f->get_formulas())
        fs_ids.emplace_back(formulas_and_lists_grounder::build_formula(f_, info));

    std::sort(fs_ids.begin(), fs_ids.end());

    return info.formula_storage->emplace(del::and_formula(std::move(fs_ids), info.formula_storage));
}

del::formula_id formulas_and_lists_grounder::build_formula(const ast::or_formula_ptr &f, grounder_info &info) {
    del::formula_id_deque fs_ids;

    for (const ast::formula_ptr &f_ : f->get_formulas())
        fs_ids.emplace_back(formulas_and_lists_grounder::build_formula(f_, info));

    std::sort(fs_ids.begin(), fs_ids.end());

    return info.formula_storage->emplace(del::or_formula(std::move(fs_ids), info.formula_storage));
}

del::formula_id formulas_and_lists_grounder::build_formula(const ast::imply_formula_ptr &f, grounder_info &info) {
    return info.formula_storage->emplace(del::imply_formula(
            formulas_and_lists_grounder::build_formula(f->get_first_formula(), info),
            formulas_and_lists_grounder::build_formula(f->get_second_formula(), info),
            info.formula_storage));
}

del::formula_id formulas_and_lists_grounder::build_formula(const ast::forall_formula_ptr &f, grounder_info &info) {
    del::formula_id_deque fs_ids = formulas_and_lists_grounder::build_formula_list(
            f->get_list_compr(), f->get_formula(), info);

    return info.formula_storage->emplace(del::and_formula(std::move(fs_ids), info.formula_storage));
}

del::formula_id formulas_and_lists_grounder::build_formula(const ast::exists_formula_ptr &f, grounder_info &info) {
    del::formula_id_deque fs_ids = formulas_and_lists_grounder::build_formula_list(
            f->get_list_compr(), f->get_formula(), info);

    return info.formula_storage->emplace(del::or_formula(std::move(fs_ids), info.formula_storage));
}

del::formula_id formulas_and_lists_grounder::build_formula(const ast::box_formula_ptr &f, grounder_info &info) {
    del::agent_set group = build_agent_group(f->get_modality()->get_modality_index(), info);
    const del::formula_id f_id = build_formula(f->get_formula(), info);

    if (not f->get_modality()->get_modality_name().has_value())
        return info.formula_storage->emplace(del::box_formula(
            std::move(group), f_id, info.formula_storage));

    if ((*f->get_modality()->get_modality_name())->get_token().get_lexeme() == modality_token::kw::lexeme) {
        const del::formula_id not_f_id = info.formula_storage->emplace(
            del::not_formula(
                f_id,
                info.formula_storage));

        const del::formula_id box_f_id = info.formula_storage->emplace(
            del::box_formula(
                group,
                f_id,
                info.formula_storage));

        const del::formula_id box_not_f_id = info.formula_storage->emplace(
            del::box_formula(
                group,
                not_f_id,
                info.formula_storage));

        return info.formula_storage->emplace(
            del::or_formula(
                del::formula_id_deque{box_f_id, box_not_f_id},
                info.formula_storage));

        // return info.formula_storage->emplace(del::kw_box_formula(
        //     std::move(group), f_id, info.formula_storage));
    }


    if ((*f->get_modality()->get_modality_name())->get_token().get_lexeme() == modality_token::ck::lexeme)
        return info.formula_storage->emplace(del::c_box_formula(
            std::move(group), f_id, info.formula_storage));

    return info.formula_storage->emplace(del::false_formula());
}

del::formula_id formulas_and_lists_grounder::build_formula(const ast::diamond_formula_ptr &f, grounder_info &info) {
    del::agent_set group = formulas_and_lists_grounder::build_agent_group(
            f->get_modality()->get_modality_index(), info);
    const del::formula_id f_id = formulas_and_lists_grounder::build_formula(f->get_formula(), info);

    if (not f->get_modality()->get_modality_name().has_value())
        return info.formula_storage->emplace(del::diamond_formula(
            std::move(group), f_id, info.formula_storage));

    if ((*f->get_modality()->get_modality_name())->get_token().get_lexeme() == modality_token::kw::lexeme) {
        const del::formula_id not_f_id = info.formula_storage->emplace(
            del::not_formula(
                f_id,
                info.formula_storage));

        const del::formula_id dia_f_id = info.formula_storage->emplace(
            del::diamond_formula(
                group,
                f_id,
                info.formula_storage));

        const del::formula_id dia_not_f_id = info.formula_storage->emplace(
            del::diamond_formula(
                group,
                not_f_id,
                info.formula_storage));

        return info.formula_storage->emplace(
            del::and_formula(
                del::formula_id_deque{dia_f_id, dia_not_f_id},
                info.formula_storage));

        // return info.formula_storage->emplace(del::kw_diamond_formula(
        //     std::move(group), f_id, info.formula_storage));
    }

    if ((*f->get_modality()->get_modality_name())->get_token().get_lexeme() == modality_token::ck::lexeme)

        return info.formula_storage->emplace(del::c_diamond_formula(
            std::move(group), f_id, info.formula_storage));

    return info.formula_storage->emplace(del::false_formula());
}

del::formula_id_deque formulas_and_lists_grounder::build_formula_list(const ast::list_comprehension_ptr &list_compr,
                                                                      const ast::formula_ptr &f, grounder_info &info) {
    del::formula_id_deque fs_ids;
    const type_ptr &object = info.context.types.get_type("object"), &entity = info.context.types.get_type("entity");

    info.context.entities.push();
    info.context.entities.add_decl_list(info.context.types, info.err_managers.domain_err_manager,
                                        list_compr->get_formal_params(), object, entity);
    info.context.entities.update_typed_entities_sets(info.context.types);

    combinations_handler handler{list_compr->get_formal_params(), info.context,
                                 type_checker::either_type{info.context.types.get_type_id("entity")}};

    for (const combination &combination :
            list_comprehensions_handler::all(list_compr->get_condition(), handler, info)) {
        info.assignment.push(handler.get_typed_vars(), combination);
        fs_ids.emplace_back(formulas_and_lists_grounder::build_formula(f, info));
        info.assignment.pop();
    }
    info.context.entities.pop();
    return fs_ids;
}

del::formula_id formulas_and_lists_grounder::build_condition(const std::optional<formula_ptr> &f, grounder_info &info) {
    return f.has_value()
        ? formulas_and_lists_grounder::build_formula(*f, info)
        : info.formula_storage->emplace(del::true_formula());
}

del::agent_set formulas_and_lists_grounder::build_agent_group(const ast::modality_index_ptr &m, grounder_info &info) {
    return std::visit([&](auto &&arg) -> del::agent_set {
        return formulas_and_lists_grounder::build_agent_group(arg, info);
    }, m);
}

del::agent_set formulas_and_lists_grounder::build_agent_group(const ast::term &m, grounder_info &info) {
    del::agent_set group{info.language->get_agents_number()};
    group.push_back(language_grounder::get_agent_id(m, info));

    return group;
}

del::agent_set formulas_and_lists_grounder::build_agent_group(const ast::list<ast::simple_agent_group_ptr> &m,
                                                              grounder_info &info) {
    del::agent_set agent_group(info.language->get_agents_number());

    auto ground_elem = formulas_and_lists_grounder::grounding_function_t<ast::simple_agent_group_ptr, bool>(
        [&](const ast::simple_agent_group_ptr &simple_group, grounder_info &info, const type_ptr &default_type) {
            for (const ast::term &t : simple_group->get_terms())
                agent_group.push_back(language_grounder::get_agent_id(t, info));

            return true;
        });

    formulas_and_lists_grounder::build_list<ast::simple_agent_group_ptr, bool>(
            m, ground_elem, info, info.context.types.get_type("object"));

    return agent_group;
}

del::agent_set formulas_and_lists_grounder::build_agent_group(const ast::all_group_modality_ptr &m, grounder_info &info) {
    return info.language->get_agent_set();
}
