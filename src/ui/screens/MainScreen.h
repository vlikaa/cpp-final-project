#ifndef FINANCE_TRACKER_MAINSCREEN_H
#define FINANCE_TRACKER_MAINSCREEN_H


#include "../tabs/TransactionTab.h"
#include "../tabs/SettingsTab.h"
#include "ftxui/component/component.hpp"
#include "ftxui/dom/table.hpp"

struct MainScreenState {
  int selectedTab = 0;
  std::vector<std::string> tabTitles = {
    "Transactions",
    "Settings"
  };
};

inline ftxui::Component CreateMainScreen(TransactionService &transactionService, CategoryService &categoryService,
                                         const CurrencyService &currencyService, AuthService &authService,
                                         const std::function<void()> &onSettingsLogout,
                                         const std::function<void()> &onSettingsQuit) {
  using namespace ftxui;

  auto state = std::make_shared<MainScreenState>();

  MenuOption menuOption = MenuOption::Horizontal();
  menuOption.elements_infix = [] { return text(" │ ") | dim; };
  Component tabMenu = Menu(&state->tabTitles, &state->selectedTab, menuOption);

  Component transactionTab = CreateTransactionsTab(transactionService, categoryService, currencyService, authService);
  Component settingsTab = CreateSettingsTab(categoryService, [onSettingsLogout, &authService] {
    authService.logoutUser();
    onSettingsLogout();
  }, onSettingsQuit);

  auto tabContent = Container::Tab({
                                     transactionTab,
                                     settingsTab
                                   }, &state->selectedTab);

  const auto container = Container::Vertical({
    tabMenu,
    tabContent
  });

  return Renderer(container, [state, tabMenu, tabContent] {
    return vbox({
      tabMenu->Render(),
      tabContent->Render()
    });
  });
}


#endif
