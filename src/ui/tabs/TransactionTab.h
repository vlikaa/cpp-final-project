#ifndef FINANCE_TRACKER_TRANSACTIONTAB_H
#define FINANCE_TRACKER_TRANSACTIONTAB_H

#include <algorithm>
#include <format>

#include "../../services/CategoryService.h"
#include "../../services/CurrencyService.h"
#include "ftxui/component/component.hpp"
#include "ftxui/component/loop.hpp"
#include "../screens/ButtonStyle.h"
#include "ftxui/dom/table.hpp"

struct TransactionTabState {
  int activeScreen = 0;
  std::vector<std::string> categoryNames, currencyNames;
  int selectedCategory = 0, selectedCurrency = 0;
  std::string amount;
  std::string statusMessage;
  int typeIndex = 0;
  const std::vector<std::string> entries = {"Select type...", "Income", "Expense"};

  int selectedRow = 0;
  int rowCount = 0;

  std::vector<std::string> sortFields{"-", "Category", "Currency", "Amount", "Type"};
  std::vector<std::string> sortDirections{"Ascending", "Descending"};
  int sortField = 0;
  int sortDirection = 0;
};

inline ftxui::Component CreateTransactionsTab(TransactionService &transactionService,
                                              const CategoryService &categoryService,
                                              const CurrencyService &currencyService, const AuthService &authService) {
  using namespace ftxui;

  auto state = std::make_shared<TransactionTabState>();

  state->categoryNames = categoryService.getCategoriesName();
  state->currencyNames = currencyService.getCurrenciesName();

  state->categoryNames.insert(state->categoryNames.begin(), "Select category...");
  state->currencyNames.insert(state->currencyNames.begin(), "Select currency...");

  Component newTransactionButton = Button("New Transaction", [=, &categoryService] {
    state->activeScreen = 1;
    state->categoryNames = categoryService.getCategoriesName();
    state->categoryNames.insert(state->categoryNames.begin(), "Select category...");
    state->selectedCategory = 0;
  }, CenteredButtonOption());

  Component sortFieldDropdown = Dropdown(&state->sortFields, &state->sortField);
  Component sortDirectionDropdown = Dropdown(&state->sortDirections, &state->sortDirection);

  auto sortRow = Container::Horizontal({sortFieldDropdown, sortDirectionDropdown});

  auto tableContainer = Container::Vertical({
    sortRow,
    newTransactionButton
  });

  const auto tableView = Renderer(tableContainer,
                                  [state, newTransactionButton, &transactionService, &authService, sortFieldDropdown,
                                    sortDirectionDropdown] {
                                    std::vector<std::vector<std::string> > tableData;
                                    const auto userId = authService.getCurrentUserId();

                                    auto transactions = [&] {
                                      switch (state->sortField) {
                                        case 1: return transactionService.getSortedByCategory(userId);
                                        case 2: return transactionService.getSortedByCurrency(userId);
                                        case 3: return transactionService.getSortedByAmount(userId);
                                        case 4: return transactionService.getSortedByType(userId);
                                        default: return transactionService.getTransactionsById(userId);
                                      }
                                    }();

                                    if (state->sortField != 0 && state->sortDirection == 1) {
                                      std::ranges::reverse(transactions);
                                    }

                                    const std::vector<std::string> header{"Category", "Currency", "AZN", "USD", "RUB"};
                                    std::vector<std::vector<std::string> > bodyData;

                                    for (const auto &t: transactions) {
                                      const std::string sign = t.type == TransactionType::Income ? "+" : "-";
                                      bodyData.push_back({
                                        t.categoryName,
                                        t.currencyCode,
                                        sign + std::format("{:.2f}", t.amountAZN),
                                        sign + std::format("{:.2f}", t.amountUSD),
                                        sign + std::format("{:.2f}", t.amountRUB),
                                      });
                                    }

                                    state->rowCount = static_cast<int>(transactions.size());
                                    state->selectedRow = std::clamp(state->selectedRow, 0,
                                                                    std::max(0, state->rowCount - 1));

                                    std::vector<int> widths;
                                    for (size_t c = 0; c < header.size(); ++c) {
                                      int w = string_width(header[c]);
                                      for (const auto &row: bodyData) {
                                        w = std::max(w, string_width(row[c]));
                                      }
                                      widths.push_back(w + 2);
                                    }

                                    auto styleColumns = [&](Table &t) {
                                      for (size_t c = 0; c < widths.size(); ++c) {
                                        t.SelectColumn(c).DecorateCells(size(WIDTH, GREATER_THAN, widths[c]) | xflex);
                                      }
                                      t.SelectColumns(2, 4).DecorateCells(align_right);
                                    };

                                    Table headerTable({header});
                                    styleColumns(headerTable);
                                    headerTable.SelectAll().Decorate(bold | color(Color::Cyan));

                                    Element body;
                                    if (bodyData.empty()) {
                                      body = text("No transactions yet") | center | flex;
                                    } else {
                                      Table table(bodyData);
                                      styleColumns(table);

                                      for (size_t i = 0; i < transactions.size(); ++i) {
                                        const bool isIncome = transactions[i].type == TransactionType::Income;
                                        const auto amountColor = isIncome ? color(Color::Green) : color(Color::Red);
                                        table.SelectRectangle(2, 4, i, i).Decorate(amountColor | bold);
                                      }

                                      table.SelectRow(state->selectedRow).Decorate(focus);
                                      table.SelectAll().SeparatorHorizontal(EMPTY);

                                      body = table.Render() | vscroll_indicator | yframe | flex;
                                    }

                                    return vbox({
                                             vbox({
                                               hbox({
                                                 filler(),
                                                 text("Sort by: "),
                                                 sortFieldDropdown->Render(),
                                                 text(" "),
                                                 sortDirectionDropdown->Render(),
                                               }),
                                               headerTable.Render(),
                                               separator(),
                                               body,
                                             }) | border | flex,
                                             newTransactionButton->Render()
                                           }) | flex;
                                  });

  const auto tableViewScrollable = CatchEvent(tableView, [state](Event e) {
    const int last = std::max(0, state->rowCount - 1);

    if (e == Event::ArrowDown || (e.is_mouse() && e.mouse().button == Mouse::WheelDown)) {
      state->selectedRow = std::min(state->selectedRow + 1, last);
      return true;
    }
    if (e == Event::ArrowUp || (e.is_mouse() && e.mouse().button == Mouse::WheelUp)) {
      state->selectedRow = std::max(state->selectedRow - 1, 0);
      return true;
    }
    if (e == Event::PageDown) {
      state->selectedRow = std::min(state->selectedRow + 10, last);
      return true;
    }
    if (e == Event::PageUp) {
      state->selectedRow = std::max(state->selectedRow - 10, 0);
      return true;
    }
    return false;
  });

  // ------------- NEW TRANSACTION -------------
  Component backButton = Button("Back", [=] { state->activeScreen = 0; }, CenteredButtonOption());
  Component typeDropDown = Dropdown(&state->entries, &state->typeIndex);
  Component categoryDropDown = Dropdown(&state->categoryNames, &state->selectedCategory);
  Component currencyDropDown = Dropdown(&state->currencyNames, &state->selectedCurrency);
  Component amountInput = Input(&state->amount, "69.99");

  Component saveButton = Button("Add", [state, &transactionService] {
    if (state->typeIndex == 0 || state->selectedCategory == 0 || state->selectedCurrency == 0 || state->amount.
        empty()) {
      state->statusMessage = "All fields are required";
      return;
    }

    double amount;
    try {
      amount = std::stod(state->amount);
      if (amount <= 0) {
        state->statusMessage = "Amount must be greater than 0";
        return;
      }
    } catch (const std::exception &) {
      state->statusMessage = "Invalid amount input";
      return;
    }

    const auto categoryName = state->categoryNames[state->selectedCategory];
    const auto currencyName = state->currencyNames[state->selectedCurrency];
    const auto type = static_cast<TransactionType>(state->typeIndex - 1);

    try {
      transactionService.AddTransaction(TransactionDTO(categoryName, currencyName, amount, type));
    } catch (const std::exception &e) {
      state->statusMessage = e.what();
      return;
    }

    state->typeIndex = 0;
    state->selectedCategory = 0;
    state->selectedCurrency = 0;
    state->amount.clear();
    state->statusMessage.clear();

    state->activeScreen = 0;
  }, CenteredButtonOption());

  const auto newTransactionContainer = Container::Vertical({
    typeDropDown,
    categoryDropDown,
    currencyDropDown,
    amountInput,
    saveButton,
    backButton,
  });

  const auto newTransactionView = Renderer(newTransactionContainer, [=] {
    constexpr int labelWidth = 12;
    constexpr int fieldWidth = 36;

    auto row = [&](const std::string &label, Element field) {
      return hbox({
        text(label) | size(WIDTH, EQUAL, labelWidth),
        std::move(field) | size(WIDTH, EQUAL, fieldWidth),
      });
    };

    return vbox({
             text("New transaction") | bold | color(Color::Cyan) | hcenter,
             separator(),
             text(""),
             row("Type", typeDropDown->Render()),
             text(""),
             row("Category", categoryDropDown->Render()),
             text(""),
             row("Currency", currencyDropDown->Render()),
             text(""),
             row("Amount", amountInput->Render() | border),
             text(""),
             saveButton->Render() | size(WIDTH, EQUAL, labelWidth + fieldWidth),
             backButton->Render() | size(WIDTH, EQUAL, labelWidth + fieldWidth),
             text(state->statusMessage) | color(Color::Red) | hcenter,
           }) | size(WIDTH, EQUAL, labelWidth + fieldWidth) | center | flex;
  });

  const auto container = Container::Tab({
                                          tableViewScrollable,
                                          newTransactionView,
                                        }, &state->activeScreen);

  return Renderer(container, [container] {
    return container->Render();
  });
}

#endif
