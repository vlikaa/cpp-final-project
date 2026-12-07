#ifndef FINANCE_TRACKER_SETTINGSTAB_H
#define FINANCE_TRACKER_SETTINGSTAB_H


#include "ManageCategoriesView.h"
#include "ftxui/component/component.hpp"

inline ftxui::Component CreateSettingsTab(CategoryService &categoryService, const std::function<void()> &onLogout,
                                          const std::function<void()> &onQuit) {
  using namespace ftxui;

  auto mode = std::make_shared<int>(0);

  Component categoryButton = Button("Manage categories", [mode] { *mode = 1; }, CenteredButtonOption());
  Component logoutButton = Button("Log out", onLogout, CenteredButtonOption());
  Component quitButton = Button("Quit", onQuit, CenteredButtonOption());

  const auto container = Container::Vertical({
    categoryButton,
    logoutButton,
    quitButton
  });

  auto settingsView = Renderer(container, [=] {
    return vbox({
             categoryButton->Render() | size(WIDTH, GREATER_THAN, 50),
             logoutButton->Render() | size(WIDTH, GREATER_THAN, 50),
             quitButton->Render() | size(WIDTH, GREATER_THAN, 50),
           }) | center;
  });

  auto categoriesView = CreateManageCategoriesView(categoryService, [mode] { *mode = 0; });

  auto tabs = Container::Tab({settingsView, categoriesView}, mode.get());

  return Renderer(tabs, [mode, tabs] { return tabs->Render(); }) | flex;
}


#endif
