#include "gui_population_window.hpp"
#include "gui_budget_window.hpp" // AlleyDOD
#include "gui_trade_window.hpp" // AlleyDOD
#include "demographics.hpp"
#include "gui_modifier_tooltips.hpp"
#include "gui_trigger_tooltips.hpp"
#include "triggers.hpp"

namespace ui {

void pop_national_focus_button::button_action(sys::state& state) noexcept {
	if(parent) {
		Cyto::Any payload = dcon::state_instance_id{};
		parent->impl_get(state, payload);

		auto pop_window = static_cast<population_window*>(state.ui_state.population_subwindow);
		pop_window->focus_state = any_cast<dcon::state_instance_id>(payload);
		pop_window->nf_win->set_visible(state, !pop_window->nf_win->is_visible());
		pop_window->nf_win->base_data.position = base_data.position;
		pop_window->move_child_to_front(pop_window->nf_win);
		pop_window->impl_on_update(state);
	}
}

} // namespace ui

namespace ui {
// AlleyDOD build: classic Victoria 2 population screen
std::unique_ptr<element_base> make_classic_population_window(sys::state& state) {
	return make_element_by_type<population_window>(state, "country_pop");
}
}

namespace ui {
// AlleyDOD build: classic Victoria 2 budget and trade screens
std::unique_ptr<element_base> make_classic_budget_window(sys::state& state) {
	return make_element_by_type<budget_window>(state, "country_budget");
}
std::unique_ptr<element_base> make_classic_trade_window(sys::state& state) {
	return make_element_by_type<trade_window>(state, "alice_country_trade");
}
}
