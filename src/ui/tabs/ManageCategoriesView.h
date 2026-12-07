#ifndef FINANCE_TRACKER_MANAGECATEGORIESVIEW_H
#define FINANCE_TRACKER_MANAGECATEGORIESVIEW_H

#include "ftxui/component/component.hpp"
#include "../screens/ButtonStyle.h"
#include "../../services/CategoryService.h"

struct ManageCategoriesState {
  std::vector<std::string> names;
  int selected = 0;
  std::string newName;
  std::string status;
};

inline ftxui::Component CreateManageCategoriesView(CategoryService &service,
                                                   const std::function<void()> &onBack) {
  using namespace ftxui;

  auto state = std::make_shared<ManageCategoriesState>();
  state->names = service.getCategoriesName();

  Component list = Menu(&state->names, &state->selected);
  Component input = Input(&state->newName, "New category name");

  Component addButton = Button("Add", [state, &service] {
    try {
      service.addCategory(state->newName);
      state->newName.clear();
      state->status.clear();
    } catch (const std::exception &e) {
      state->status = e.what();
    }
  }, CenteredButtonOption());

  Component deleteButton = Button("Delete selected", [state, &service] {
    if (state->names.empty()) {
      state->status = "Nothing to delete";
      return;
    }
    try {
      service.removeCategory(state->names[state->selected]);
      state->status.clear();
    } catch (const std::exception &e) {
      state->status = e.what();
    }
  }, CenteredButtonOption());

  Component backButton = Button("Back", [state, onBack] {
    state->status.clear();
    onBack();
  }, CenteredButtonOption());

  const auto container = Container::Vertical({
    input, addButton, list, deleteButton, backButton,
  });

  return Renderer(container, [state, &service, input, addButton, list, deleteButton, backButton] {
    state->names = service.getCategoriesName();
    state->selected = std::clamp(state->selected, 0, std::max(0, static_cast<int>(state->names.size()) - 1));

    constexpr int width = 50;
    return vbox({
             text("Manage categories") | bold | color(Color::Cyan) | hcenter,
             separator(),
             input->Render() | border,
             addButton->Render(),
             text(""),
             list->Render() | vscroll_indicator | yframe | size(HEIGHT, LESS_THAN, 10) | border,
             deleteButton->Render(),
             backButton->Render(),
             text(state->status) | color(Color::Red) | hcenter,
           }) | size(WIDTH, EQUAL, width) | center | flex;
  });
}

#endif
